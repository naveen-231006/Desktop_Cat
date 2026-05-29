#include "LaserPointer.h"
#include <QPainter>
#include <QMouseEvent>
#include <QApplication>
#include <QScreen>
#include <QtMath>
#include <QRandomGenerator>

LaserPointer::LaserPointer(QWidget *parent) : QWidget(parent) {
    setWindowFlags(Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint
                  |Qt::Tool|Qt::WindowTransparentForInput);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
    QRect scr = QApplication::primaryScreen()->geometry();
    setGeometry(scr);
    m_dotPos = scr.center();
    show();

    connect(&m_moveTimer, &QTimer::timeout, this, [this]{
        QRect scr = QApplication::primaryScreen()->availableGeometry();
        m_angle  += 0.08f + QRandomGenerator::global()->generateDouble()*0.04f;
        m_radius += (QRandomGenerator::global()->generateDouble()-0.5f)*6.0f;
        m_radius  = qBound(40.0f, m_radius, 180.0f);

        int cx = m_catPos.x() + (int)(m_radius * qCos(m_angle) * 1.8f);
        int cy = m_catPos.y() + (int)(m_radius * qSin(m_angle));
        cx = qBound(scr.left()+20, cx, scr.right()-20);
        cy = qBound(scr.top()+20,  cy, scr.bottom()-20);
        m_dotPos = QPoint(cx, cy);

        // Trail
        m_trail.prepend(m_dotPos);
        if(m_trail.size()>12) m_trail.removeLast();

        // Check if cat is close
        QPoint diff = m_dotPos - m_catPos;
        if(qSqrt(diff.x()*diff.x()+diff.y()*diff.y()) < CATCH_DIST) {
            m_seconds++;
            if(m_seconds >= 3) emit catCaught();
        }
        update();
    });
    m_moveTimer.start(50);

    m_lifetime.setSingleShot(true);
    connect(&m_lifetime, &QTimer::timeout, this, [this]{ emit dismissed(); });
    m_lifetime.start(15000);
}

void LaserPointer::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Trail
    for(int i=0; i<m_trail.size(); i++){
        float alpha = 1.0f - i/(float)m_trail.size();
        float size  = (1.0f-i/(float)m_trail.size()) * 5.0f + 1.0f;
        p.setBrush(QColor(255, 0, 0, (int)(alpha*120)));
        p.setPen(Qt::NoPen);
        p.drawEllipse(m_trail[i], (int)size, (int)size);
    }

    // Main dot — glowing red
    p.setBrush(QColor(255,80,80,60));
    p.setPen(Qt::NoPen);
    p.drawEllipse(m_dotPos, 10, 10);
    p.setBrush(QColor(255,20,20,180));
    p.drawEllipse(m_dotPos, 5, 5);
    p.setBrush(QColor(255,255,255,220));
    p.drawEllipse(m_dotPos, 2, 2);
}

void LaserPointer::mousePressEvent(QMouseEvent *) { emit dismissed(); }
