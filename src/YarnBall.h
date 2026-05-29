#pragma once
#include <QWidget>
#include <QTimer>
#include <QPoint>

// Clickable yarn ball mini-game widget
class YarnBall : public QWidget {
    Q_OBJECT
public:
    explicit YarnBall(QPoint pos, QWidget *parent=nullptr);
signals:
    void played();
    void dismissed();
protected:
    void paintEvent(QPaintEvent *)       override;
    void mousePressEvent(QMouseEvent *)  override;
    void mouseMoveEvent(QMouseEvent *)   override;
    void mouseReleaseEvent(QMouseEvent *)override;
    void enterEvent(QEnterEvent *)       override;
    void leaveEvent(QEvent *)            override;
private:
    float  m_angle   = 0.0f;
    float  m_wobble  = 0.0f;
    bool   m_hovered = false;
    bool   m_dragging= false;
    QPoint m_dragOffset;
    QTimer m_anim;
    QTimer m_lifetime;
    int    m_clickCount = 0;
    static constexpr int SIZE = 56;
};
