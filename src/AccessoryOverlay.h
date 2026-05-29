#pragma once
#include <QWidget>
#include <QString>
class AIBrain;

// Draws accessories (hat, collar, bow) on top of the cat sprite
class AccessoryOverlay : public QWidget {
    Q_OBJECT
public:
    explicit AccessoryOverlay(AIBrain *brain, QWidget *parent = nullptr);
    void updatePos(int x, int y, int w, int h, bool facingRight);
protected:
    void paintEvent(QPaintEvent *) override;
private:
    AIBrain *m_brain;
    bool     m_facingRight = true;
    int      m_catX=0,m_catY=0,m_catW=96,m_catH=96;
};
