#include "FoodItem.h"
#include <QPainter>
#include <QMouseEvent>
#include <QtMath>

FoodItem::FoodItem(const FoodDef &def, QPoint startPos, QWidget *parent)
    : QWidget(parent), m_def(def)
{
    setWindowFlags(Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint|Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(SIZE, SIZE);
    move(startPos);
    setCursor(Qt::OpenHandCursor);
    show();
}

void FoodItem::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    // Background bubble
    p.setBrush(QColor(255,255,255,210));
    p.setPen(QPen(QColor(255,180,100),2));
    p.drawRoundedRect(2,2,SIZE-4,SIZE-4,12,12);
    // Emoji
    p.setFont(QFont("Segoe UI Emoji", 22));
    p.setPen(Qt::black);
    p.drawText(rect(), Qt::AlignCenter, m_def.emoji);
}

void FoodItem::mousePressEvent(QMouseEvent *e) {
    if(e->button()==Qt::LeftButton){
        m_dragging=true;
        m_dragOffset=e->pos();
        setCursor(Qt::ClosedHandCursor);
    } else {
        emit dismissed();
    }
}

void FoodItem::mouseMoveEvent(QMouseEvent *e) {
    if(m_dragging) move(e->globalPosition().toPoint()-m_dragOffset);
}

void FoodItem::mouseReleaseEvent(QMouseEvent *e) {
    if(e->button()==Qt::LeftButton && m_dragging){
        m_dragging=false;
        setCursor(Qt::OpenHandCursor);
        QPoint centre=frameGeometry().center();
        float dx=centre.x()-m_catPos.x(), dy=centre.y()-m_catPos.y();
        float dist=qSqrt(dx*dx+dy*dy);
        if(dist < DROP_DIST) emit droppedOnCat();
        else emit dismissed();
    }
}
