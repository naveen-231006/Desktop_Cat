#include "BirdGame.h"
#include <QPainter>
#include <QApplication>
#include <QScreen>
#include <QRandomGenerator>
#include <QMouseEvent>
#include <QtMath>

BirdGame::BirdGame(QPoint catPos, QWidget *parent)
    : QWidget(parent), m_catPos(catPos)
{
    setWindowFlags(Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint|Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    QRect scr = QApplication::primaryScreen()->geometry();
    setGeometry(scr);
    show();

    auto rng = QRandomGenerator::global();
    for(int i=0;i<4;i++){
        Bird b;
        b.pos = QPoint(rng->bounded(scr.width()), rng->bounded(scr.height()/3));
        b.vel = QPoint(rng->bounded(4)-2+1, rng->bounded(2)+1);
        m_birds << b;
    }

    connect(&m_timer,&QTimer::timeout,this,[this]{
        QRect scr=QApplication::primaryScreen()->availableGeometry();
        auto rng=QRandomGenerator::global();
        for(auto &b:m_birds){
            if(b.caught) continue;
            b.wobble+=0.15f;
            b.pos+=b.vel;
            if(b.pos.x()<0||b.pos.x()>scr.width())  b.vel.setX(-b.vel.x());
            if(b.pos.y()<20||b.pos.y()>scr.height()/2) b.vel.setY(-b.vel.y());
            // Check if cat pounced (cat got close)
            QPoint d=b.pos-m_catPos;
            if(qSqrt(d.x()*d.x()+d.y()*d.y())<80){
                b.caught=true; m_caught++;
                if(m_caught>=2) emit birdCaught(m_caught);
            }
        }
        update();
    });
    m_timer.start(40);

    m_lifetime.setSingleShot(true);
    connect(&m_lifetime,&QTimer::timeout,this,[this]{emit dismissed();});
    m_lifetime.start(18000);
}

void BirdGame::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setFont(QFont("Segoe UI Emoji", 20));
    for(auto &b:m_birds){
        if(b.caught){
            p.setOpacity(0.3f);
            p.drawText(b.pos, "💨");
        } else {
            p.setOpacity(1.0f);
            float s=qSin(b.wobble)*3.0f;
            // Flip based on direction
            if(b.vel.x()<0){
                p.save(); p.translate(b.pos.x(),b.pos.y()+s);
                p.scale(-1,1); p.drawText(QPoint(0,0),"🐦"); p.restore();
            } else {
                p.drawText(b.pos+QPoint(0,(int)s),"🐦");
            }
        }
    }
    p.setOpacity(1.0f);
    // Score
    if(m_caught>0){
        p.setFont(QFont("Segoe UI",12,QFont::Bold));
        p.setPen(QColor(255,220,80));
        p.drawText(QRect(0,10,400,30),Qt::AlignHCenter,
                   QString("🐱 Caught %1 bird%2!").arg(m_caught).arg(m_caught>1?"s":""));
    }
}

void BirdGame::mousePressEvent(QMouseEvent *){ emit dismissed(); }
