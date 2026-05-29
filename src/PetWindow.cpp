#include "PetWindow.h"
#include "SaveSlotDialog.h"
#include <QPainter>
#include <QMouseEvent>
#include <QApplication>
#include <QScreen>
#include <QMenu>
#include <QAction>
#include <QColorDialog>
#include <QInputDialog>
#include <QGraphicsDropShadowEffect>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QRandomGenerator>
#include <QtMath>

PetWindow::PetWindow(QWidget *parent)
    : QWidget(parent)
    , m_pet(new Pet(this))
    , m_bubble(new QLabel(this))
    , m_nameLabel(new QLabel(this))
    , m_bubbleTimer(this)
    , m_purrTimer(this)
    , m_sound(new SoundManager(this))
    , m_stats(new StatsWidget(m_pet, nullptr))
    , m_accessories(new AccessoryOverlay(m_pet->brain(), this))
    , m_desktop(new DesktopIntegration(this))
{
    setWindowFlags(Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint
                  |Qt::Tool|Qt::NoDropShadowWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose,false);
    setFixedSize(PET_W+40, PET_H+90);
    move(m_pet->position());

    // Speech bubble
    m_bubble->setObjectName("bubble");
    m_bubble->setAlignment(Qt::AlignCenter);
    m_bubble->setWordWrap(true);
    m_bubble->setStyleSheet(
        "QLabel#bubble{background:white;border:2px solid #ffaabb;"
        "border-radius:10px;padding:4px 10px;font:bold 11px 'Segoe UI';color:#333;}");
    m_bubble->hide();
    m_bubble->setGeometry(0,0,PET_W+40,36);
    auto *sh=new QGraphicsDropShadowEffect(m_bubble);
    sh->setBlurRadius(10); sh->setOffset(0,3); sh->setColor(QColor(0,0,0,80));
    m_bubble->setGraphicsEffect(sh);

    // Name label
    m_nameLabel->setAlignment(Qt::AlignCenter);
    m_nameLabel->setStyleSheet(
        "color:white;font:bold 10px 'Segoe UI';"
        "background:rgba(0,0,0,110);border-radius:6px;padding:1px 5px;");
    m_nameLabel->setGeometry(0,PET_H+50,PET_W+40,18);
    m_nameLabel->setText(m_pet->name());

    // Accessory overlay — same size as window, transparent
    m_accessories->setGeometry(0,0,PET_W+40,PET_H+90);
    m_accessories->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_accessories->raise();

    m_bubbleTimer.setSingleShot(true);
    connect(&m_bubbleTimer, &QTimer::timeout, m_bubble, &QLabel::hide);
    connect(m_pet, &Pet::showMessage,      this, &PetWindow::showSpeechBubble);
    connect(m_pet, &Pet::stateChanged,     this, &PetWindow::onStateChanged);
    connect(m_pet, &Pet::playSound,        m_sound, &SoundManager::play);
    connect(m_pet, &Pet::tintChanged,      this, [this](QColor){ update(); });
    connect(m_pet, &Pet::nameChanged,      this, [this](const QString &n){ m_nameLabel->setText(n); updateTrayTooltip(); });
    connect(m_pet, &Pet::spawnPawPrint,    this, &PetWindow::onSpawnPawPrint);
    connect(m_pet, &Pet::birthdayTriggered,this, &PetWindow::onBirthday);
    connect(m_desktop,&DesktopIntegration::appChanged, this, &PetWindow::onAppChanged);

    // Periodic purr while sleeping
    connect(&m_purrTimer,&QTimer::timeout,this,[this]{
        if(m_pet->state()==PetState::Sleeping||m_pet->state()==PetState::LyingDown)
            m_sound->play(SoundManager::Purr);
    });
    m_purrTimer.start(9000);

    loadAnimations();
    buildTrayIcon();
    m_stats->hide();

    connect(&m_timer,&QTimer::timeout,this,&PetWindow::gameLoop);
    m_timer.start(16);
    m_clock.start();
    show();
}

void PetWindow::gameLoop(){
    float dt=qBound(0.001f,m_clock.restart()/1000.0f,0.1f);
    QRect scr=QApplication::primaryScreen()->availableGeometry();

    if(!m_dragging){
        m_pet->update(dt,scr);
        QPoint pp=m_pet->position();
        int wx=qBound(scr.left(),   pp.x()-PET_W/2, scr.right() -width());
        int wy=qBound(scr.top()+40, pp.y()-PET_H,   scr.bottom()-height());
        move(wx,wy);
    }

    // Animate frames
    if(m_currentAnim){
        m_frameTimer+=dt;
        if(m_frameTimer>=1.0f/m_currentAnim->fps){
            m_frameTimer-=1.0f/m_currentAnim->fps;
            m_frameIndex=(m_frameIndex+1)%m_currentAnim->frameCount;
        }
    }

    // Birthday overlay
    if(m_showBirthday){ m_birthdayTimer+=dt; if(m_birthdayTimer>6.0f){m_showBirthday=false;m_birthdayTimer=0;} }

    // Notifications
    m_notifyTimer-=dt;
    if(m_notifyTimer<=0.0f){
        m_notifyTimer=20.0f;
        auto &s=m_pet->stats();
        if(m_notify&&s.hunger>85)
            m_notify->notify("🐱 "+m_pet->name()+" is hungry!","She hasn't eaten in a while!",QSystemTrayIcon::Warning);
        else if(m_notify&&s.happiness<20)
            m_notify->notify("🐱 "+m_pet->name()+" is sad!","She needs some attention!",QSystemTrayIcon::Information);
    }

    // Update food cat pos
    QPoint cc=frameGeometry().center();
    for(auto *f:m_foods) f->setCatPos(cc);
    if(m_laser)  m_laser->setCatPos(cc);
    if(m_birds)  m_birds->setCatPos(cc);

    // Stats window position
    if(m_stats->isVisible()){
        int sx=qBound(0,x()+width()+4,scr.right()-m_stats->width());
        int sy=qBound(0,y(),scr.bottom()-m_stats->height());
        m_stats->move(sx,sy);
    }

    // Update accessory overlay
    m_accessories->updatePos(20,40,PET_W,PET_H,m_pet->facingRight());

    update();
}

void PetWindow::paintEvent(QPaintEvent *){
    if(!m_currentAnim) return;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);

    // Shadow under cat
    p.setBrush(QColor(0,0,0,35)); p.setPen(Qt::NoPen);
    p.drawEllipse(24, PET_H+32, PET_W-8, 10);

    QPixmap frame=tintedFrame(m_frameIndex);
    if(frame.isNull()) return;
    int dx=20, dy=40;

    if(!m_pet->facingRight()){
        p.save(); p.translate(dx+PET_W,dy); p.scale(-1,1); p.drawPixmap(0,0,frame); p.restore();
    } else {
        p.drawPixmap(dx,dy,frame);
    }

    // Sleeping ZZZ — two floating z's
    if(m_pet->state()==PetState::Sleeping){
        float t=m_clock.elapsed()/1000.0f;
        p.setFont(QFont("Segoe UI Emoji",14));
        p.setOpacity(0.5f+0.5f*qSin(t*1.5f));
        p.drawText(dx+PET_W-4,dy+2,"💤");
        p.setOpacity(0.3f+0.3f*qSin(t*1.1f+1.0f));
        p.setFont(QFont("Segoe UI Emoji",9));
        p.drawText(dx+PET_W+6,dy-10,"💤");
        p.setOpacity(1.0);
    }

    if(m_pet->state()==PetState::LyingDown){
        float t=m_clock.elapsed()/1000.0f;
        p.setFont(QFont("Segoe UI Emoji",11));
        p.setOpacity(0.5f+0.4f*qSin(t*2.0f));
        p.drawText(dx+PET_W-4,dy+2,"😪");
        p.setOpacity(1.0);
    }

    if(m_pet->state()==PetState::Hungry){
        float t=m_clock.elapsed()/1000.0f;
        p.setFont(QFont("Segoe UI Emoji",11));
        p.drawText(dx+PET_W-6,dy-4+(int)(qSin(t*3.0f)*3.0f),"🍣");
    }

    if(m_showBirthday) drawBirthdayOverlay(p);
}

void PetWindow::drawBirthdayOverlay(QPainter &p){
    float t=m_birthdayTimer;
    auto rng=QRandomGenerator::global();
    QColor cols[]={QColor(255,80,80),QColor(80,180,255),QColor(80,255,120),QColor(255,220,60),QColor(200,80,255)};
    p.save();
    for(int i=0;i<20;i++){
        float px2=20.0f+rng->bounded(PET_W);
        float py2=40.0f+rng->bounded(PET_H)-t*30*(i%3+1);
        if(py2<0||py2>PET_H+40) continue;
        p.setBrush(cols[i%5]); p.setPen(Qt::NoPen); p.setOpacity(0.85f);
        p.drawEllipse(QPointF(px2,py2),3,3);
    }
    p.restore(); p.setOpacity(1.0f);
    p.setFont(QFont("Segoe UI Emoji",11)); p.setPen(Qt::white);
    p.drawText(0,36,PET_W+40,20,Qt::AlignCenter,"🎂 Happy Birthday! 🎂");
}

QPixmap PetWindow::tintedFrame(int index){
    QPixmap base=m_currentAnim->sheet.scaledFrame(index,PET_W,PET_H);
    QColor tint=m_pet->tintColor();
    if(tint==QColor(255,255,255)||!tint.isValid()) return base;
    QPixmap result=base;
    QPainter p(&result);
    p.setCompositionMode(QPainter::CompositionMode_Multiply);
    p.fillRect(result.rect(),tint);
    p.setCompositionMode(QPainter::CompositionMode_DestinationIn);
    p.drawPixmap(0,0,base);
    return result;
}

void PetWindow::mousePressEvent(QMouseEvent *e){
    if(e->button()==Qt::LeftButton){ m_dragging=true; m_dragOffset=e->pos(); m_pet->onStartDrag(); }
}
void PetWindow::mouseReleaseEvent(QMouseEvent *e){
    if(e->button()==Qt::LeftButton&&m_dragging){
        m_dragging=false;
        QPoint c=frameGeometry().topLeft()+QPoint(PET_W/2+20,PET_H+40);
        m_pet->onEndDrag(c);
    }
}
void PetWindow::mouseMoveEvent(QMouseEvent *e){
    if(m_dragging) move(e->globalPosition().toPoint()-m_dragOffset);
}
void PetWindow::mouseDoubleClickEvent(QMouseEvent *){ m_pet->onClicked(); }

void PetWindow::contextMenuEvent(QContextMenuEvent *e){
    QMenu menu(this);
    menu.setStyleSheet(
        "QMenu{background:#1e1e2e;border:1px solid #ff88bb;border-radius:8px;}"
        "QMenu::item{padding:7px 22px;color:#eee;font:13px 'Segoe UI';}"
        "QMenu::item:selected{background:#3a2040;}"
        "QMenu::separator{height:1px;background:#444;margin:3px 10px;}");

    static const QList<FoodDef> foods={
        {"🍣","Sushi",50,15},{"🐟","Fish",40,10},{"🥩","Steak",60,20},
        {"🍪","Cookie",25,25},{"🥛","Milk",20,12},{"🎂","Cake",30,30},
        {"🐾","Treat",15,35},{"🥚","Egg",35,8}};
    auto *fm=menu.addMenu("🍽  Feed...");
    fm->setStyleSheet(menu.styleSheet());
    for(int i=0;i<foods.size();i++){
        auto *a=fm->addAction(foods[i].emoji+"  "+foods[i].name);
        connect(a,&QAction::triggered,this,[this,i]{spawnFood(i);});
    }

    auto *gm=menu.addMenu("🎮  Mini Games");
    gm->setStyleSheet(menu.styleSheet());
    gm->addAction("🧶  Yarn Ball",    this, &PetWindow::spawnYarnBall);
    gm->addAction("🔴  Laser Pointer",this, &PetWindow::spawnLaser);
    gm->addAction("🐦  Bird Watch",   this, &PetWindow::spawnBirds);

    menu.addAction("🖐  Pet "+m_pet->name(), m_pet, &Pet::onPetted);
    menu.addSeparator();

    auto &s=m_pet->stats();
    auto mkBar=[](float v)->QString{ QString b; for(int i=0;i<10;i++) b+=(i<(int)(v/10))?"█":"░"; return b; };
    menu.addAction("🍽 "+mkBar(100-s.hunger)+" "+QString::number(100-(int)s.hunger)+"%")->setEnabled(false);
    menu.addAction("💖 "+mkBar(s.happiness)+" "+QString::number((int)s.happiness)+"%")->setEnabled(false);
    menu.addAction("⚡ "+mkBar(s.energy)   +" "+QString::number((int)s.energy)+"%")->setEnabled(false);
    menu.addAction("😸 Personality: "+m_pet->brain()->personalityName())->setEnabled(false);
    menu.addSeparator();

    auto *statsAct=menu.addAction("📊  Stats Window");
    statsAct->setCheckable(true); statsAct->setChecked(m_stats->isVisible());
    connect(statsAct,&QAction::triggered,this,&PetWindow::toggleStats);

    menu.addAction("⚙  Settings...",      this, &PetWindow::showSettings);
    menu.addAction("💾  Save / Load",      this, &PetWindow::showSaveSlots);
    menu.addAction("🌦  Weather Reaction", this, &PetWindow::showWeatherReaction);
    if(!m_secondCat)
        menu.addAction("🐱  Spawn Second Cat",this,&PetWindow::spawnSecondCat);
    menu.addSeparator();
    menu.addAction("✖  Quit", qApp, &QApplication::quit);
    menu.exec(e->globalPos());
}

void PetWindow::onStateChanged(PetState s){
    m_currentAnim=m_anims.value(s,m_anims.value(PetState::Idle));
    m_frameIndex=0; m_frameTimer=0;
}

void PetWindow::showSpeechBubble(const QString &msg){
    m_bubble->setText(msg);
    m_bubble->adjustSize();
    m_bubble->setMinimumWidth(PET_W+40);
    m_bubble->show();
    m_bubbleTimer.start(3500);
}

void PetWindow::onSpawnPawPrint(QPoint /*pos*/, bool facingRight){
    QPoint sp=frameGeometry().topLeft()+QPoint(PET_W/2+20,PET_H+40);
    new PawPrint(sp, facingRight, nullptr);
}

void PetWindow::spawnFood(int index){
    static const QList<FoodDef> foods={
        {"🍣","Sushi",50,15},{"🐟","Fish",40,10},{"🥩","Steak",60,20},
        {"🍪","Cookie",25,25},{"🥛","Milk",20,12},{"🎂","Cake",30,30},
        {"🐾","Treat",15,35},{"🥚","Egg",35,8}};
    if(index<0||index>=foods.size()) return;
    auto *food=new FoodItem(foods[index],frameGeometry().topRight()+QPoint(10,-10),nullptr);
    m_foods.append(food);
    auto *fp=food;
    connect(food,&FoodItem::droppedOnCat,this,[this,fp]{
        m_pet->onFoodDropped(fp->def().name,fp->def().hungerReduce,fp->def().happyBoost);
        m_foods.removeAll(fp); fp->deleteLater();
    });
    connect(food,&FoodItem::dismissed,this,[this,fp]{ m_foods.removeAll(fp); fp->deleteLater(); });
}

void PetWindow::spawnYarnBall(){
    if(m_yarn) return;
    m_yarn=new YarnBall(frameGeometry().topLeft()+QPoint(-80,-20),nullptr);
    connect(m_yarn,&YarnBall::played,  this,[this]{ m_pet->onYarnPlayed(); m_yarn->deleteLater(); m_yarn=nullptr; });
    connect(m_yarn,&YarnBall::dismissed,this,[this]{ m_yarn->deleteLater(); m_yarn=nullptr; });
}

void PetWindow::spawnLaser(){
    if(m_laser) return;
    m_laser=new LaserPointer(nullptr);
    m_laser->setCatPos(frameGeometry().center());
    connect(m_laser,&LaserPointer::catCaught,this,[this]{ m_pet->onLaserCaught(); m_laser->deleteLater(); m_laser=nullptr; });
    connect(m_laser,&LaserPointer::dismissed, this,[this]{ m_laser->deleteLater(); m_laser=nullptr; });
}

void PetWindow::spawnBirds(){
    if(m_birds) return;
    m_birds=new BirdGame(frameGeometry().center(),nullptr);
    connect(m_birds,&BirdGame::birdCaught,this,[this](int n){ m_pet->onBirdCaught(n); m_birds->deleteLater(); m_birds=nullptr; });
    connect(m_birds,&BirdGame::dismissed, this,[this]{ m_birds->deleteLater(); m_birds=nullptr; });
}

void PetWindow::showSettings(){
    auto *w=new SettingsWindow(m_pet,m_pet->brain(),m_sound,this);
    connect(w,&SettingsWindow::notificationsToggled,this,[this](bool on){ if(m_notify) m_notify->setEnabled(on); });
    connect(w,&SettingsWindow::soundToggled,this,[this](bool on){ m_sound->setEnabled(on); });
    w->exec();
    m_nameLabel->setText(m_pet->name());
}

void PetWindow::showSaveSlots(){
    SaveSlotDialog dlg(m_pet,this);
    dlg.exec();
    m_nameLabel->setText(m_pet->name());
}

void PetWindow::showWeatherReaction(){
    auto *mgr=new QNetworkAccessManager(this);
    auto *reply=mgr->get(QNetworkRequest(QUrl("https://wttr.in/?format=j1")));
    connect(reply,&QNetworkReply::finished,this,[this,reply]{
        if(reply->error()==QNetworkReply::NoError){
            QJsonObject root=QJsonDocument::fromJson(reply->readAll()).object();
            QJsonArray cond=root["current_condition"].toArray();
            QJsonObject cur=cond.isEmpty()?QJsonObject():cond[0].toObject();
            QJsonArray wd=cur["weatherDesc"].toArray();
            QString desc=(wd.isEmpty()?"":wd[0].toObject()["value"].toString()).toLower();
            int temp=cur["temp_C"].toString().toInt();
            QString msg; int snd=SoundManager::Meow;
            if(desc.contains("sun")||desc.contains("clear")){msg="☀️ Sunny! I want to sunbathe!";snd=SoundManager::Purr;}
            else if(desc.contains("rain")){msg="🌧 Rainy... staying inside 💤";snd=SoundManager::Yawn;}
            else if(desc.contains("snow")){msg="❄️ SNOW?! What is this?!";snd=SoundManager::MeowHigh;}
            else if(desc.contains("thunder")){msg="⛈ SCARY! 😱";snd=SoundManager::Hiss;}
            else if(desc.contains("cloud")){msg="☁️ Cloudy... good nap weather";snd=SoundManager::Trill;}
            else msg=QString("🌈 %1 (%2°C)").arg(desc).arg(temp);
            showSpeechBubble(msg); m_sound->play(snd);
        } else showSpeechBubble("Can't check weather 🌍");
        reply->deleteLater();
    });
}

void PetWindow::onBirthday(){ m_showBirthday=true; m_birthdayTimer=0; m_pet->stats().age++; m_pet->save(); }

void PetWindow::spawnSecondCat(){
    if(m_secondCat) return;
    m_secondCat=new PetWindow(nullptr);
    m_secondCat->move(pos()+QPoint(130,40));
    m_secondCat->show();
    connect(m_secondCat,&QObject::destroyed,this,[this]{m_secondCat=nullptr;});
    showSpeechBubble("A friend! 🐱"); m_sound->play(SoundManager::Mrrp);
}

void PetWindow::toggleStats(){ m_stats->setVisible(!m_stats->isVisible()); }

void PetWindow::onAppChanged(const QString &/*app*/, const QString &reaction){
    showSpeechBubble(reaction);
    m_sound->play(SoundManager::Trill);
}

void PetWindow::updateTrayTooltip(){ if(m_tray) m_tray->setToolTip(m_pet->name()+" 🐱"); }

void PetWindow::loadAnimations(){
    struct Def{PetState s;QString path;int frames,fps;void(SpriteSheet::*gen)(int);};
    QList<Def> defs={
        {PetState::Idle,    ":/sprites/cat_idle.png",    4, 5,&SpriteSheet::generateIdle},
        {PetState::Walking, ":/sprites/cat_walk.png",    6,10,&SpriteSheet::generateWalk},
        {PetState::Sleeping,":/sprites/cat_sleep.png",   4, 3,&SpriteSheet::generateSleep},
        {PetState::LyingDown,":/sprites/cat_sleep.png",  4, 4,&SpriteSheet::generateSleep},
        {PetState::Hungry,  ":/sprites/cat_hungry.png",  4, 6,&SpriteSheet::generateHungry},
        {PetState::Happy,   ":/sprites/cat_happy.png",   4, 8,&SpriteSheet::generateHappy},
        {PetState::Reacting,":/sprites/cat_react.png",   3,10,&SpriteSheet::generateReact},
        {PetState::Dragged, ":/sprites/cat_dragged.png", 3, 8,&SpriteSheet::generateDragged},
        {PetState::Birthday,":/sprites/cat_happy.png",   4,12,&SpriteSheet::generateHappy},
    };
    for(auto &d:defs){
        auto *a=new Animation();
        a->fps=d.fps; a->frameCount=d.frames;
        if(!a->sheet.load(d.path,96,96)) (a->sheet.*d.gen)(d.frames);
        m_anims[d.s]=a;
    }
    m_currentAnim=m_anims[PetState::Idle];
}

void PetWindow::buildTrayIcon(){
    if(!QSystemTrayIcon::isSystemTrayAvailable()) return;
    QPixmap px(32,32); px.fill(Qt::transparent);
    QPainter p(&px);
    p.setRenderHint(QPainter::Antialiasing);
    p.setBrush(QColor(232,160,80)); p.setPen(Qt::NoPen);
    p.drawEllipse(4,10,24,20); p.drawEllipse(8,2,16,16);
    QPolygon el,er;
    el<<QPoint(8,9)<<QPoint(4,1)<<QPoint(12,6);
    er<<QPoint(24,9)<<QPoint(28,1)<<QPoint(20,6);
    p.drawPolygon(el); p.drawPolygon(er);
    p.setBrush(QColor(60,200,80));
    p.drawEllipse(10,8,4,4); p.drawEllipse(18,8,4,4);

    m_tray=new QSystemTrayIcon(QIcon(px),this);
    auto *menu=new QMenu(this);
    menu->setStyleSheet(
        "QMenu{background:#1e1e2e;border:1px solid #ff88bb;border-radius:8px;}"
        "QMenu::item{padding:7px 22px;color:#eee;font:13px 'Segoe UI';}"
        "QMenu::item:selected{background:#3a2040;}");

    static const QList<FoodDef> foods={
        {"🍣","Sushi",50,15},{"🐟","Fish",40,10},{"🥩","Steak",60,20},{"🍪","Cookie",25,25}};
    auto *fm=menu->addMenu("🍽  Feed...");
    fm->setStyleSheet(menu->styleSheet());
    for(int i=0;i<foods.size();i++){
        auto *a=fm->addAction(foods[i].emoji+"  "+foods[i].name);
        connect(a,&QAction::triggered,this,[this,i]{spawnFood(i);});
    }
    auto *gm=menu->addMenu("🎮  Games");
    gm->setStyleSheet(menu->styleSheet());
    gm->addAction("🧶 Yarn",    this,&PetWindow::spawnYarnBall);
    gm->addAction("🔴 Laser",   this,&PetWindow::spawnLaser);
    gm->addAction("🐦 Birds",   this,&PetWindow::spawnBirds);
    menu->addAction("🖐  Pet",   m_pet,&Pet::onPetted);
    menu->addSeparator();
    menu->addAction("📊  Stats", this,&PetWindow::toggleStats);
    menu->addAction("⚙  Settings...",this,&PetWindow::showSettings);
    menu->addAction("💾  Save Slots",this,&PetWindow::showSaveSlots);
    menu->addSeparator();
    menu->addAction("Show/Hide",this,[this]{setVisible(!isVisible());});
    menu->addAction("Quit",qApp,&QApplication::quit);

    m_tray->setContextMenu(menu);
    m_tray->setToolTip(m_pet->name()+" 🐱");
    m_tray->show();
    m_notify=new NotificationManager(m_tray,this);
}
