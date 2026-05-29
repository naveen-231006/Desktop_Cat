#pragma once
#include <QDialog>
#include "Pet.h"
#include "AIBrain.h"
#include "SoundManager.h"

class SettingsWindow : public QDialog {
    Q_OBJECT
public:
    explicit SettingsWindow(Pet *pet, AIBrain *brain, SoundManager *sound,
                            QWidget *parent = nullptr);
signals:
    void colorChangeRequested();
    void notificationsToggled(bool on);
    void soundToggled(bool on);
};
