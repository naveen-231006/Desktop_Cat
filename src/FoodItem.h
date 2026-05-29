#pragma once
#include <QWidget>
#include <QString>

struct FoodDef {
    QString emoji;
    QString name;
    float   hungerReduce;
    float   happyBoost;
};

class FoodItem : public QWidget {
    Q_OBJECT
public:
    explicit FoodItem(const FoodDef &def, QPoint startPos, QWidget *parent=nullptr);
    const FoodDef &def() const { return m_def; }
    void setCatPos(QPoint p)   { m_catPos = p; }
signals:
    void droppedOnCat();
    void dismissed();
protected:
    void paintEvent(QPaintEvent *)       override;
    void mousePressEvent(QMouseEvent *)  override;
    void mouseMoveEvent(QMouseEvent *)   override;
    void mouseReleaseEvent(QMouseEvent *)override;
private:
    FoodDef m_def;
    QPoint  m_dragOffset;
    QPoint  m_catPos;
    bool    m_dragging = false;
    static constexpr int SIZE = 52;
    static constexpr int DROP_DIST = 90;
};
