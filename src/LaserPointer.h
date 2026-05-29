#pragma once
#include <QWidget>
#include <QTimer>
#include <QPoint>
#include <QVector>

class LaserPointer : public QWidget {
    Q_OBJECT
public:
    explicit LaserPointer(QWidget *parent = nullptr);
    void setCatPos(QPoint p) { m_catPos = p; }
signals:
    void catCaught();   // cat got close enough — triggers happiness boost
    void dismissed();
protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
private:
    QTimer  m_moveTimer;
    QTimer  m_lifetime;
    QPoint  m_dotPos;
    QPoint  m_catPos;
    QVector<QPoint> m_trail;
    float   m_angle   = 0.0f;
    float   m_radius  = 80.0f;
    int     m_seconds = 0;
    static constexpr int CATCH_DIST = 60;
};
