#pragma once
#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include "Pet.h"

class StatsWidget : public QWidget {
    Q_OBJECT
public:
    explicit StatsWidget(Pet *pet, QWidget *parent=nullptr);
public slots:
    void refresh();
private:
    Pet          *m_pet;
    QProgressBar *m_hunger, *m_happy, *m_energy;
    QLabel       *m_status, *m_title, *m_age;
    QProgressBar *makeBar(const QString &color);
};
