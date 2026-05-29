#pragma once
#include <QDialog>
#include "Pet.h"

class SaveSlotDialog : public QDialog {
    Q_OBJECT
public:
    explicit SaveSlotDialog(Pet *pet, QWidget *parent = nullptr);
private:
    void refresh();
    Pet *m_pet;
};
