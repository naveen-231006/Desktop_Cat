#include "PawPrint.h"
#include <QPainter>
#include <QPainterPath>

PawPrint::PawPrint(QPoint pos, bool facingRight, QWidget *parent)
    : QWidget(parent), m_facingRight(facingRight)
{
    setWindowFlags(Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint
                  |Qt::Tool|Qt::WindowTransparentForInput);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setFixedSize(28,28);
    move(pos - QPoint(14,14));
    show();

    // Fade out over 3 seconds
    int steps=30;
    m_fadeTimer.setInterval(100);
    connect(&m_fadeTimer,&QTimer::timeout,this,[this,steps]() mutable {
        steps--;
        m_opacity = steps/30.0f;
        update();
        if(steps<=0){ m_fadeTimer.stop(); deleteLater(); }
    });
    m_fadeTimer.start();
}

void PawPrint::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setOpacity(m_opacity * 0.55f);

    QColor col(80,60,50,200);
    p.setBrush(col); p.setPen(Qt::NoPen);

    if (!m_facingRight) {
        p.save(); p.translate(width(),0); p.scale(-1,1);
    }
    // Main pad
    p.drawEllipse(8,14,12,10);
    // Toe pads
    p.drawEllipse(4, 8, 6, 6);
    p.drawEllipse(11,6, 6, 6);
    p.drawEllipse(18,8, 6, 6);

    if (!m_facingRight) p.restore();
}
