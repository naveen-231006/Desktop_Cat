#include "AccessoryOverlay.h"
#include "AIBrain.h"
#include <QPainter>
#include <QFont>

AccessoryOverlay::AccessoryOverlay(AIBrain *brain, QWidget *parent)
    : QWidget(parent), m_brain(brain)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
}

void AccessoryOverlay::updatePos(int x, int y, int w, int h, bool facingRight){
    m_catX=x; m_catY=y; m_catW=w; m_catH=h; m_facingRight=facingRight;
    update();
}

void AccessoryOverlay::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setFont(QFont("Segoe UI Emoji", 18));

    int cx = m_catX + m_catW/2;
    int headY = m_catY + m_catH/6;

    QString hat    = m_brain->equippedHat();
    QString collar = m_brain->equippedCollar();
    QString bow    = m_brain->equippedBow();

    // Hat — sits above head
    if(!hat.isEmpty())
        p.drawText(cx-14, headY-4, hat);

    // Collar — sits at neck area
    if(!collar.isEmpty())
        p.setFont(QFont("Segoe UI Emoji",13)),
        p.drawText(cx-10, m_catY+m_catH*5/8, collar);

    // Bow — sits beside ear
    if(!bow.isEmpty()){
        p.setFont(QFont("Segoe UI Emoji",13));
        int bx = m_facingRight ? cx+8 : cx-22;
        p.drawText(bx, headY+2, bow);
    }
}
