#include "StatsWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

StatsWidget::StatsWidget(Pet *pet, QWidget *parent)
    : QWidget(parent), m_pet(pet)
{
    setWindowFlags(Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint|Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedWidth(210);
    setStyleSheet(
        "QWidget{background:rgba(20,20,35,225);border-radius:14px;}"
        "QLabel{font:bold 11px 'Segoe UI';color:#ddd;padding:1px 8px;}"
        "QLabel#title{font:bold 14px 'Segoe UI Emoji';color:#ffccdd;padding:8px 8px 2px;}"
        "QLabel#status{font:11px 'Segoe UI';color:#aaa;padding:2px 8px 6px;}"
        "QLabel#age{font:10px 'Segoe UI';color:#888;padding:0px 8px 6px;}");

    auto *lay=new QVBoxLayout(this);
    lay->setContentsMargins(8,4,8,8); lay->setSpacing(4);

    m_title=new QLabel("🐱  "+m_pet->name(),this);
    m_title->setObjectName("title");
    lay->addWidget(m_title);

    auto addRow=[&](const QString &icon,const QString &label,QProgressBar *bar){
        auto *row=new QHBoxLayout();
        auto *lbl=new QLabel(icon+" "+label,this); lbl->setFixedWidth(80);
        row->addWidget(lbl); row->addWidget(bar); lay->addLayout(row);
    };

    m_hunger=makeBar("#ff7755");
    m_happy =makeBar("#ff88bb");
    m_energy=makeBar("#55aaff");
    addRow("🍽","Hunger", m_hunger);
    addRow("💖","Happy",  m_happy);
    addRow("⚡","Energy", m_energy);

    m_status=new QLabel(this); m_status->setObjectName("status"); m_status->setAlignment(Qt::AlignCenter);
    m_age   =new QLabel(this); m_age->setObjectName("age");       m_age->setAlignment(Qt::AlignCenter);
    lay->addWidget(m_status);
    lay->addWidget(m_age);

    connect(m_pet,&Pet::statsChanged, this,&StatsWidget::refresh);
    connect(m_pet,&Pet::nameChanged,  this,[this](const QString &n){
        m_title->setText("🐱  "+n);
    });
    refresh();
}

QProgressBar *StatsWidget::makeBar(const QString &color){
    auto *b=new QProgressBar(this);
    b->setRange(0,100); b->setTextVisible(false); b->setFixedHeight(10);
    b->setStyleSheet(QString(
        "QProgressBar{background:#333;border-radius:5px;}"
        "QProgressBar::chunk{background:%1;border-radius:5px;}").arg(color));
    return b;
}

void StatsWidget::refresh(){
    auto &s=m_pet->stats();
    m_hunger->setValue(100-(int)s.hunger);
    m_happy ->setValue((int)s.happiness);
    m_energy->setValue((int)s.energy);
    m_status->setText(m_pet->moodMessage());
    m_age   ->setText(QString("Age: %1 days  |  🎂 %2")
                      .arg(s.age)
                      .arg(s.birthday.toString("MMM d")));
}
