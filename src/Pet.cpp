#include "Pet.h"
#include <QStandardPaths>
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRandomGenerator>
#include <QTime>
#include <QtMath>

QJsonObject PetStats::toJson() const {
    return {{"hunger",hunger},{"happiness",happiness},{"energy",energy},
            {"age",age},{"birthday",birthday.toString(Qt::ISODate)}};
}
void PetStats::fromJson(const QJsonObject &o){
    hunger    =o.value("hunger").toDouble(50);
    happiness =o.value("happiness").toDouble(80);
    energy    =o.value("energy").toDouble(100);
    age       =o.value("age").toInt(0);
    birthday  =QDate::fromString(o.value("birthday").toString(),Qt::ISODate);
    if(!birthday.isValid()) birthday=QDate::currentDate();
}

QString Pet::moodMessage() const {
    return m_brain->generateMessage(m_stats.hunger,m_stats.happiness,m_stats.energy,m_name);
}

bool Pet::isBirthday() const {
    QDate t=QDate::currentDate();
    return m_stats.birthday.isValid()&&
           m_stats.birthday.month()==t.month()&&
           m_stats.birthday.day()==t.day();
}

Pet::Pet(QObject *parent) : QObject(parent) {
    m_brain = new AIBrain(this);
    load();
}
Pet::~Pet(){ save(); }

void Pet::onClicked(){
    if(m_state==PetState::Sleeping||m_state==PetState::LyingDown){
        setState(PetState::Idle);
        emit showMessage("*yawn* ...morning 🌙");
        emit playSound(3);
        return;
    }
    m_stats.happiness=qMin(m_stats.happiness+6.0f,100.0f);
    m_reactTimer=0.7f;
    setState(PetState::Reacting);
    int snds[]={0,9,12,1};
    emit playSound(snds[QRandomGenerator::global()->bounded(4)]);
    emit showMessage(moodMessage());
    m_brain->recordInteraction();
    emit statsChanged();
}

void Pet::onStartDrag(){ setState(PetState::Dragged); emit playSound(12); }

void Pet::onEndDrag(QPoint pos){
    m_pos=pos;
    m_stats.happiness=qMin(m_stats.happiness+5.0f,100.0f);
    setState(PetState::Idle);
    emit playSound(9);
    emit statsChanged();
}

void Pet::onFed(float hr, float hb){
    m_stats.hunger   =qMax(m_stats.hunger   -hr,0.0f);
    m_stats.happiness=qMin(m_stats.happiness+hb,100.0f);
    setState(PetState::Happy); m_stateTimer=2.5f;
    emit playSound(2);
    emit showMessage("Nom nom! 😋");
    m_brain->recordFeed();
    emit statsChanged();
}

void Pet::onPetted(){
    m_stats.happiness=qMin(m_stats.happiness+15.0f,100.0f);
    m_reactTimer=1.0f;
    setState(PetState::Reacting);
    emit playSound(0);
    emit showMessage("*happy purring* 💕");
    m_brain->recordPet();
    emit statsChanged();
}

void Pet::onFoodDropped(const QString &fn, float hr, float hb){
    m_stats.hunger   =qMax(m_stats.hunger   -hr,0.0f);
    m_stats.happiness=qMin(m_stats.happiness+hb,100.0f);
    setState(PetState::Happy); m_stateTimer=2.0f;
    emit playSound(2);
    emit showMessage(fn+"! Delicious! 😻");
    m_brain->recordFeed();
    emit statsChanged();
}

void Pet::onYarnPlayed(){
    m_stats.happiness=qMin(m_stats.happiness+20.0f,100.0f);
    m_stats.energy   =qMax(m_stats.energy   - 8.0f,0.0f);
    setState(PetState::Happy); m_stateTimer=2.0f;
    emit playSound(6);
    emit showMessage("That was FUN! 🐾");
    m_brain->recordGamePlay();
    emit statsChanged();
}

void Pet::onLaserCaught(){
    m_stats.happiness=qMin(m_stats.happiness+18.0f,100.0f);
    m_stats.energy   =qMax(m_stats.energy   - 5.0f,0.0f);
    setState(PetState::Happy); m_stateTimer=2.0f;
    emit playSound(7); // trill
    emit showMessage("I caught it! 😻✨");
    m_brain->recordGamePlay();
    emit statsChanged();
}

void Pet::onBirdCaught(int count){
    m_stats.happiness=qMin(m_stats.happiness+12.0f*(float)count,100.0f);
    setState(PetState::Happy); m_stateTimer=3.0f;
    emit playSound(6); // chirp
    emit showMessage(QString("I caught %1 bird%2! 🐦😻").arg(count).arg(count>1?"s":""));
    m_brain->recordGamePlay();
    emit statsChanged();
}

void Pet::update(float dt, const QRect &screen){
    // Stats decay with time-of-day modifier
    int hour=QTime::currentTime().hour();
    float hm=(hour>=22||hour<6)?0.4f:(hour>=10&&hour<18)?1.2f:1.0f;
    m_stats.hunger   =qMin(m_stats.hunger   +HUNGER_RATE    *hm*dt,100.0f);
    m_stats.happiness=qMax(m_stats.happiness-HAPPINESS_RATE    *dt,  0.0f);
    // Apply personality mood modifier
    m_stats.happiness=qBound(0.0f,m_stats.happiness+m_brain->moodModifier()*dt*0.5f,100.0f);
    if(m_state!=PetState::Sleeping&&m_state!=PetState::LyingDown)
        m_stats.energy=qMax(m_stats.energy-ENERGY_RATE*dt,0.0f);

    // Auto-save
    m_saveTimer+=dt;
    if(m_saveTimer>=30.0f){ m_saveTimer=0; save(); }

    // Birthday
    if(isBirthday()&&!m_birthdayShown){
        m_birthdayShown=true;
        setState(PetState::Birthday); m_stateTimer=5.0f;
        emit playSound(13);
        emit showMessage("🎂 It's my birthday! I'm "+QString::number(m_stats.age)+" today!");
        emit birthdayTriggered();
    }

    // Paw prints
    if(m_state==PetState::Walking){
        m_pawTimer+=dt;
        if(m_pawTimer>=PAW_INTERVAL){ m_pawTimer=0; emit spawnPawPrint(m_pos,m_facingRight); }
    } else m_pawTimer=0;

    // Night: if user not normally active, cat sleeps more easily
    bool nightTime=(hour>=22||hour<6);
    float idleThreshold = nightTime?5.0f : (m_brain->userLikelyActive()?15.0f:10.0f);

    switch(m_state){
    case PetState::Idle:
        m_idleTimer+=dt; m_stateTimer-=dt;
        if(m_stats.energy<10.0f||m_idleTimer>=idleThreshold){
            setState(PetState::LyingDown); m_lyingTimer=0;
            emit playSound(3);
        } else if(m_stats.hunger>82.0f){
            setState(PetState::Hungry);
            emit playSound(11);
            emit showMessage("I'm so hungry! 😿");
        } else if(m_stateTimer<=0.0f){
            if(QRandomGenerator::global()->bounded(100)<45){
                pickNewWalkTarget(screen);
                setState(PetState::Walking);
            }
            m_stateTimer=2.0f+QRandomGenerator::global()->bounded(4);
            if(QRandomGenerator::global()->bounded(100)<12)
                emit playSound(QRandomGenerator::global()->bounded(3)==0?9:0);
        }
        break;

    case PetState::LyingDown:
        m_lyingTimer+=dt;
        if(m_lyingTimer>=LIE_BEFORE_SLEEP) setState(PetState::Sleeping);
        break;

    case PetState::Walking:{
        QPoint diff=m_walkTarget-m_pos;
        float  dist=qSqrt(diff.x()*diff.x()+diff.y()*diff.y());
        if(dist<4.0f){
            m_pos=m_walkTarget;
            setState(PetState::Idle);
            m_stateTimer=2.0f+QRandomGenerator::global()->bounded(3);
        } else {
            float step=WALK_SPEED*dt;
            m_facingRight=diff.x()>0;
            m_pos+=QPoint(qRound(diff.x()/dist*step),qRound(diff.y()/dist*step));
        }
        if(m_stats.hunger>88.0f){ setState(PetState::Hungry); emit showMessage("Too hungry to walk 😿"); }
        break;
    }

    case PetState::Sleeping:
        m_stats.energy=qMin(m_stats.energy+ENERGY_RESTORE*dt,100.0f);
        if(m_stats.energy>=95.0f){
            setState(PetState::Idle); m_idleTimer=0;
            emit showMessage("Good morning! ☀️"); emit playSound(1);
        }
        break;

    case PetState::Reacting:
        m_reactTimer-=dt;
        if(m_reactTimer<=0.0f) setState(PetState::Idle);
        break;

    case PetState::Happy:
        m_stateTimer-=dt;
        if(m_stateTimer<=0.0f) setState(PetState::Idle);
        break;

    case PetState::Hungry:
        m_stateTimer-=dt;
        if(m_stateTimer<=0.0f){
            emit playSound(11);
            emit showMessage("Please feed me! 😾");
            m_stateTimer=10.0f;
        }
        if(m_stats.hunger<60.0f) setState(PetState::Idle);
        break;

    case PetState::Birthday:
        m_stateTimer-=dt;
        if(m_stateTimer<=0.0f) setState(PetState::Happy);
        break;

    case PetState::Dragged: break;
    }

    emit statsChanged();
}

void Pet::setState(PetState s){
    if(m_state==s) return;
    if(s==PetState::Idle) m_idleTimer=0;
    m_state=s; emit stateChanged(s);
}

void Pet::pickNewWalkTarget(const QRect &r){
    int mg=80;
    m_walkTarget=QPoint(
        QRandomGenerator::global()->bounded(r.width() -2*mg)+mg,
        QRandomGenerator::global()->bounded(r.height()-2*mg)+mg);
}

QString Pet::saveFilePath(int slot) const {
    QString dir=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir+QString("/pet_save_%1.json").arg(slot<0?m_slot:slot);
}

void Pet::save(int slot){
    int s=(slot<0)?m_slot:slot;
    QJsonObject root=m_stats.toJson();
    root["posX"]=m_pos.x(); root["posY"]=m_pos.y();
    root["tintR"]=m_tintColor.red(); root["tintG"]=m_tintColor.green(); root["tintB"]=m_tintColor.blue();
    root["name"]=m_name; root["slot"]=s;
    QFile f(saveFilePath(s));
    if(f.open(QIODevice::WriteOnly)) f.write(QJsonDocument(root).toJson());
}

void Pet::load(int slot){
    int s=(slot<0)?m_slot:slot;
    QFile f(saveFilePath(s));
    if(!f.open(QIODevice::ReadOnly)) return;
    QJsonObject root=QJsonDocument::fromJson(f.readAll()).object();
    m_stats.fromJson(root);
    m_pos=QPoint(root.value("posX").toInt(300),root.value("posY").toInt(500));
    m_tintColor=QColor(root.value("tintR").toInt(255),root.value("tintG").toInt(255),root.value("tintB").toInt(255));
    m_name=root.value("name").toString("Mochi");
    if(!m_stats.birthday.isValid()) m_stats.birthday=QDate::currentDate();
}

void Pet::saveToSlot(int slot){ save(slot); }
void Pet::loadFromSlot(int slot){ m_slot=slot; load(slot); emit statsChanged(); emit tintChanged(m_tintColor); emit nameChanged(m_name); }

QList<SaveSlot> Pet::allSlots() const {
    QList<SaveSlot> list;
    for(int i=0;i<4;i++){
        SaveSlot ss;
        QString dir=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QFile f(dir+QString("/pet_save_%1.json").arg(i));
        if(f.open(QIODevice::ReadOnly)){
            QJsonObject o=QJsonDocument::fromJson(f.readAll()).object();
            ss.used=true; ss.name=o.value("name").toString("Unnamed");
            ss.stats.fromJson(o);
            ss.pos=QPoint(o.value("posX").toInt(300),o.value("posY").toInt(500));
            ss.tint=QColor(o.value("tintR").toInt(255),o.value("tintG").toInt(255),o.value("tintB").toInt(255));
        }
        list.append(ss);
    }
    return list;
}
