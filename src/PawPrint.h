#pragma once
#include <QWidget>
#include <QTimer>

// A fading paw print that appears where the cat walks
class PawPrint : public QWidget {
    Q_OBJECT
public:
    explicit PawPrint(QPoint pos, bool facingRight, QWidget *parent=nullptr);
protected:
    void paintEvent(QPaintEvent *) override;
private:
    bool   m_facingRight;
    float  m_opacity = 1.0f;
    QTimer m_fadeTimer;
};
