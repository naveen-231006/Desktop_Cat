#pragma once
#include <QWidget>
#include <QTimer>
#include <QPoint>
#include <QVector>

struct Bird {
    QPoint pos;
    QPoint vel;
    float  wobble = 0;
    bool   caught = false;
};

class BirdGame : public QWidget {
    Q_OBJECT
public:
    explicit BirdGame(QPoint catPos, QWidget *parent = nullptr);
    void setCatPos(QPoint p) { m_catPos = p; }
signals:
    void birdCaught(int count);
    void dismissed();
protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
private:
    QTimer        m_timer;
    QTimer        m_lifetime;
    QVector<Bird> m_birds;
    QPoint        m_catPos;
    int           m_caught = 0;
};
