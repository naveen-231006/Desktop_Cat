#include "SettingsWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QLineEdit>
#include <QColorDialog>
#include <QTabWidget>

static QGroupBox *makeGroup(const QString &title, QWidget *parent){
    auto *g=new QGroupBox(title,parent);
    g->setStyleSheet("QGroupBox{color:#ffccdd;font:bold 12px 'Segoe UI';border:1px solid #444;"
                     "border-radius:8px;margin-top:8px;padding:8px;}"
                     "QGroupBox::title{subcontrol-origin:margin;left:10px;padding:0 4px;}");
    return g;
}

SettingsWindow::SettingsWindow(Pet *pet, AIBrain *brain, SoundManager *sound, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("⚙  Desktop Cat Settings");
    setWindowFlags(Qt::Dialog|Qt::WindowStaysOnTopHint);
    setFixedWidth(420);
    setStyleSheet(
        "QDialog{background:#12121e;}"
        "QLabel{color:#ddd;font:12px 'Segoe UI';}"
        "QPushButton{background:#2a2a3e;color:#eee;border:1px solid #ff88bb;"
        "border-radius:6px;padding:6px 14px;font:12px 'Segoe UI';}"
        "QPushButton:hover{background:#3a2a4e;}"
        "QComboBox{background:#2a2a3e;color:#eee;border:1px solid #555;"
        "border-radius:5px;padding:4px 8px;font:12px 'Segoe UI';}"
        "QComboBox QAbstractItemView{background:#2a2a3e;color:#eee;}"
        "QCheckBox{color:#ddd;font:12px 'Segoe UI';spacing:8px;}"
        "QCheckBox::indicator{width:16px;height:16px;border-radius:4px;border:1px solid #ff88bb;}"
        "QCheckBox::indicator:checked{background:#ff88bb;}"
        "QSlider::groove:horizontal{height:4px;background:#333;border-radius:2px;}"
        "QSlider::handle:horizontal{background:#ff88bb;width:14px;height:14px;"
        "margin:-5px 0;border-radius:7px;}"
        "QSlider::sub-page:horizontal{background:#ff88bb;border-radius:2px;}"
        "QTabWidget::pane{border:1px solid #333;border-radius:6px;background:#1a1a2e;}"
        "QTabBar::tab{background:#222;color:#aaa;padding:6px 16px;border-radius:4px 4px 0 0;}"
        "QTabBar::tab:selected{background:#1a1a2e;color:#ffccdd;}"
        "QLineEdit{background:#2a2a3e;color:#eee;border:1px solid #555;"
        "border-radius:5px;padding:4px 8px;font:12px 'Segoe UI';}");

    auto *root = new QVBoxLayout(this);
    root->setSpacing(10); root->setContentsMargins(14,14,14,14);

    // Title
    auto *title = new QLabel("🐱  Desktop Cat — Settings", this);
    title->setStyleSheet("font:bold 16px 'Segoe UI';color:#ffccdd;padding-bottom:4px;");
    root->addWidget(title);

    auto *tabs = new QTabWidget(this);
    root->addWidget(tabs);

    // ── TAB 1: Cat ────────────────────────────────────────────────────────
    auto *catTab  = new QWidget;
    auto *catLay  = new QVBoxLayout(catTab);
    catLay->setSpacing(10);

    auto *nameGrp = makeGroup("Identity", catTab);
    auto *nameLay = new QHBoxLayout(nameGrp);
    nameLay->addWidget(new QLabel("Name:", nameGrp));
    auto *nameEdit = new QLineEdit(pet->name(), nameGrp);
    nameLay->addWidget(nameEdit);
    auto *nameBtn  = new QPushButton("Apply", nameGrp);
    nameLay->addWidget(nameBtn);
    connect(nameBtn,&QPushButton::clicked,this,[pet,nameEdit]{
        if(!nameEdit->text().trimmed().isEmpty())
            pet->setName(nameEdit->text().trimmed());
    });
    catLay->addWidget(nameGrp);

    auto *colorGrp = makeGroup("Appearance", catTab);
    auto *colorLay = new QVBoxLayout(colorGrp);
    auto *colorBtn = new QPushButton("🎨  Choose Color Tint...", colorGrp);
    colorLay->addWidget(colorBtn);
    connect(colorBtn,&QPushButton::clicked,this,[this,pet]{
        QColor c=QColorDialog::getColor(pet->tintColor(),this,"Choose tint");
        if(c.isValid()) pet->setTintColor(c);
    });
    catLay->addWidget(colorGrp);

    // Accessories
    auto *accGrp = makeGroup("Accessories", catTab);
    auto *accLay = new QVBoxLayout(accGrp);

    struct AccDef { QString label; QStringList items; void(AIBrain::*setter)(const QString&); QString(AIBrain::*getter)()const; };
    QList<AccDef> accs={
        {"🎩 Hat",
         {"(none)","🎩","👒","🎓","👑","⛑","🪖","🎅"},
         &AIBrain::setHat, &AIBrain::equippedHat},
        {"💎 Collar",
         {"(none)","💎","🎀","⭐","❤️","🔔","🌸"},
         &AIBrain::setCollar, &AIBrain::equippedCollar},
        {"🎀 Bow",
         {"(none)","🎀","🌸","🌺","🌼","🍀","⭐"},
         &AIBrain::setBow, &AIBrain::equippedBow},
    };
    for(auto &a:accs){
        auto *row=new QHBoxLayout();
        row->addWidget(new QLabel(a.label, accGrp));
        auto *cb=new QComboBox(accGrp);
        cb->addItems(a.items);
        QString cur=(brain->*a.getter)();
        int idx=a.items.indexOf(cur.isEmpty()?"(none)":cur);
        if(idx>=0) cb->setCurrentIndex(idx);
        row->addWidget(cb);
        auto setter=a.setter;
        connect(cb,&QComboBox::currentTextChanged,this,[brain,setter](const QString &t){
            (brain->*setter)(t=="(none)"?"":t);
        });
        accLay->addLayout(row);
    }
    catLay->addWidget(accGrp);
    catLay->addStretch();
    tabs->addTab(catTab,"🐱 Cat");

    // ── TAB 2: AI / Personality ───────────────────────────────────────────
    auto *aiTab  = new QWidget;
    auto *aiLay  = new QVBoxLayout(aiTab);
    aiLay->setSpacing(10);

    auto *persGrp=makeGroup("Personality", aiTab);
    auto *persLay=new QVBoxLayout(persGrp);
    persLay->addWidget(new QLabel("Your cat's personality affects messages, moods and behaviour:", persGrp));
    auto *persCb=new QComboBox(persGrp);
    persCb->addItems({"😸 Playful","😴 Lazy","😾 Grumpy","🥰 Affectionate","🔍 Curious"});
    persCb->setCurrentIndex((int)brain->personality());
    persLay->addWidget(persCb);
    connect(persCb,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[brain](int i){
        brain->setPersonality((Personality)i);
    });
    aiLay->addWidget(persGrp);

    auto *schedGrp=makeGroup("Smart Schedule", aiTab);
    auto *schedLay=new QVBoxLayout(schedGrp);
    int fh=brain->predictedFeedHour();
    schedLay->addWidget(new QLabel(
        QString("📊 Learned feeding time: ~%1:00\n"
                "🗓 The cat tracks when you interact\n"
                "   and adjusts her messages accordingly.")
        .arg(fh), schedGrp));
    aiLay->addWidget(schedGrp);
    aiLay->addStretch();
    tabs->addTab(aiTab,"🧠 AI");

    // ── TAB 3: Sound & Notifications ─────────────────────────────────────
    auto *sndTab  = new QWidget;
    auto *sndLay  = new QVBoxLayout(sndTab);
    sndLay->setSpacing(10);

    auto *sndGrp=makeGroup("Sounds", sndTab);
    auto *sndGrpLay=new QVBoxLayout(sndGrp);
    auto *sndCb=new QCheckBox("Enable cat sounds (purrs, meows, etc.)", sndGrp);
    sndCb->setChecked(sound->isEnabled());
    sndGrpLay->addWidget(sndCb);
    connect(sndCb,&QCheckBox::toggled,this,[this,sound](bool on){
        sound->setEnabled(on);
        emit soundToggled(on);
    });
    // Test sounds
    auto *testLay=new QHBoxLayout();
    for(auto &pair:QList<QPair<QString,int>>{{"Purr",0},{"Meow",1},{"Trill",7},{"Hiss",5}}){
        auto *b=new QPushButton(pair.first, sndGrp);
        int id=pair.second;
        connect(b,&QPushButton::clicked,this,[sound,id]{ sound->play(id); });
        testLay->addWidget(b);
    }
    sndGrpLay->addLayout(testLay);
    sndLay->addWidget(sndGrp);

    auto *notifGrp=makeGroup("Notifications", sndTab);
    auto *notifLay=new QVBoxLayout(notifGrp);
    auto *notifCb=new QCheckBox("Windows tray notifications (hungry/sad alerts)", notifGrp);
    notifCb->setChecked(true);
    notifLay->addWidget(notifCb);
    connect(notifCb,&QCheckBox::toggled,this,[this](bool on){ emit notificationsToggled(on); });
    sndLay->addWidget(notifGrp);
    sndLay->addStretch();
    tabs->addTab(sndTab,"🔊 Sound");

    // ── TAB 4: About ─────────────────────────────────────────────────────
    auto *aboutTab=new QWidget;
    auto *aboutLay=new QVBoxLayout(aboutTab);
    auto *aboutLbl=new QLabel(
        "<h3 style='color:#ffccdd'>🐱 Desktop Cat</h3>"
        "<p style='color:#aaa'>A living desktop companion with AI personality,<br>"
        "mini-games, accessories, and more.</p>"
        "<p style='color:#888'><b style='color:#ccc'>Features:</b><br>"
        "• Smart AI learns your schedule<br>"
        "• 3 mini-games: Yarn, Laser, Birds<br>"
        "• Accessories: hats, collars, bows<br>"
        "• 14 synthesized cat sounds<br>"
        "• 4 save slots<br>"
        "• Weather reactions<br>"
        "• Birthday celebrations<br>"
        "• Paw print trails</p>",
        aboutTab);
    aboutLbl->setTextFormat(Qt::RichText);
    aboutLbl->setWordWrap(true);
    aboutLay->addWidget(aboutLbl);
    aboutLay->addStretch();
    tabs->addTab(aboutTab,"ℹ About");

    // Close button
    auto *closeBtn=new QPushButton("✓  Close", this);
    closeBtn->setStyleSheet("background:#ff88bb;color:#222;font:bold 13px 'Segoe UI';padding:8px;border-radius:8px;");
    connect(closeBtn,&QPushButton::clicked,this,&QDialog::accept);
    root->addWidget(closeBtn);
}
