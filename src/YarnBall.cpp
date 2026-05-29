#include "YarnBall.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QEnterEvent>
#include <QtMath>

YarnBall::YarnBall(QPoint pos, QWidget *parent)
    : QWidget(parent)
{
    setWindowFlags(Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint|Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(SIZE+8, SIZE+8);
    setCursor(Qt::PointingHandCursor);
    move(pos);
    show();

    // Rolling animation
    connect(&m_anim,&QTimer::timeout,this,[this]{
        m_angle += m_hovered ? 8.0f : 2.0f;
        if(m_wobble>0) m_wobble -= 0.15f;
        update();
    });
    m_anim.start(33);

    // Auto-dismiss after 20 seconds
    m_lifetime.setSingleShot(true);
    connect(&m_lifetime,&QTimer::timeout,this,[this]{ emit dismissed(); });
    m_lifetime.start(20000);
}

void YarnBall::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    float wobble = qSin(m_wobble)*4.0f;
    int ox=4, oy=4+(int)wobble;

    // Shadow
    p.setBrush(QColor(0,0,0,40)); p.setPen(Qt::NoPen);
    p.drawEllipse(ox+4, oy+SIZE-6, SIZE-8, 10);

    // Ball body - orange/pink yarn
    QRadialGradient grad(ox+SIZE/2-6, oy+SIZE/2-6, SIZE/2);
    grad.setColorAt(0, QColor(255,180,80));
    grad.setColorAt(0.6, QColor(240,120,60));
    grad.setColorAt(1, QColor(200,80,40));
    p.setBrush(grad); p.setPen(Qt::NoPen);
    p.drawEllipse(ox, oy, SIZE, SIZE);

    // Yarn wrap lines
    p.setPen(QPen(QColor(255,220,120,180), 2.5f));
    float r=SIZE/2.0f-2;
    float cx=ox+SIZE/2.0f, cy=oy+SIZE/2.0f;
    for(int i=0;i<4;i++){
        float a=qDegreesToRadians(m_angle+i*45.0f);
        float a2=qDegreesToRadians(m_angle+i*45.0f+180.0f);
        p.drawLine(QPointF(cx+r*qCos(a), cy+r*qSin(a)),
                   QPointF(cx+r*qCos(a2),cy+r*qSin(a2)));
    }
    // Cross wrap
    p.setPen(QPen(QColor(255,240,140,150), 2.0f));
    for(int i=0;i<3;i++){
        float a=qDegreesToRadians(m_angle*0.7f+i*60.0f);
        p.drawLine(QPointF(cx+r*qCos(a), cy+r*qSin(a)),
                   QPointF(cx+r*qCos(a+M_PI),cy+r*qSin(a+M_PI)));
    }

    // Tail of yarn
    p.setPen(QPen(QColor(255,180,80,200), 3, Qt::SolidLine, Qt::RoundCap));
    float ta=qDegreesToRadians(m_angle*0.5f);
    p.drawLine(QPointF(cx+r*qCos(ta),cy+r*qSin(ta)),
               QPointF(cx+(r+12)*qCos(ta+0.5f),cy+(r+12)*qSin(ta+0.5f)));

    // Hover glow
    if(m_hovered){
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor(255,220,100,100),3));
        p.drawEllipse(ox-2,oy-2,SIZE+4,SIZE+4);
    }

    // Click counter
    if(m_clickCount>0){
        p.setFont(QFont("Segoe UI Emoji",11));
        p.setPen(Qt::white);
        p.drawText(rect(), Qt::AlignCenter, QString("x%1").arg(m_clickCount));
    }
}

void YarnBall::mousePressEvent(QMouseEvent *e) {
    if(e->button()==Qt::LeftButton){
        m_dragging=true; m_dragOffset=e->pos();
        m_wobble=2.5f; m_clickCount++;
        update();
        if(m_clickCount>=5){ emit played(); }
    } else {
        emit dismissed();
    }
}

void YarnBall::mouseMoveEvent(QMouseEvent *e){
    if(m_dragging) move(e->globalPosition().toPoint()-m_dragOffset);
}

void YarnBall::mouseReleaseEvent(QMouseEvent *e){
    if(e->button()==Qt::LeftButton) m_dragging=false;
}

void YarnBall::enterEvent(QEnterEvent *){ m_hovered=true; update(); }
void YarnBall::leaveEvent(QEvent *)     { m_hovered=false; update(); }
