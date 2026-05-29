#include "SaveSlotDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStandardPaths>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

static QString slotInfo(int i) {
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QFile f(dir + QString("/pet_save_%1.json").arg(i));
    if (!f.open(QIODevice::ReadOnly))
        return QString("Slot %1  —  Empty").arg(i + 1);
    QJsonObject o = QJsonDocument::fromJson(f.readAll()).object();
    QString name = o.value("name").toString("Unknown");
    int age = o.value("age").toInt(0);
    return QString("Slot %1  —  %2  (age %3)").arg(i + 1).arg(name).arg(age);
}

SaveSlotDialog::SaveSlotDialog(Pet *pet, QWidget *parent)
    : QDialog(parent), m_pet(pet)
{
    setWindowTitle("Save Slots");
    setWindowFlags(Qt::Dialog | Qt::WindowStaysOnTopHint);
    setStyleSheet(
        "QDialog{background:#1e1e2e;}"
        "QLabel{color:#eee;font:13px 'Segoe UI';}"
        "QPushButton{background:#2e2e4e;color:#eee;border:1px solid #ff88bb;"
        "border-radius:8px;padding:8px 16px;font:12px 'Segoe UI';}"
        "QPushButton:hover{background:#3e2e5e;}"
        "QPushButton:pressed{background:#ff88bb;color:#222;}");

    auto *lay = new QVBoxLayout(this);

    auto *title = new QLabel("🐱  Save / Load Cat", this);
    title->setStyleSheet("font:bold 15px 'Segoe UI';color:#ffccdd;padding:8px;");
    lay->addWidget(title);

    for (int i = 0; i < 4; i++) {
        auto *row  = new QHBoxLayout();
        auto *lbl  = new QLabel(slotInfo(i), this);
        lbl->setFixedWidth(220);
        auto *loadBtn = new QPushButton("Load", this);
        auto *saveBtn = new QPushButton("Save", this);
        row->addWidget(lbl);
        row->addWidget(loadBtn);
        row->addWidget(saveBtn);
        lay->addLayout(row);

        int slot = i;
        connect(loadBtn, &QPushButton::clicked, this, [this, slot] {
            m_pet->loadFromSlot(slot);
            accept();
        });
        connect(saveBtn, &QPushButton::clicked, this, [this, slot] {
            m_pet->saveToSlot(slot);
        });
    }

    auto *closeBtn = new QPushButton("Close", this);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    lay->addWidget(closeBtn);
    setFixedWidth(400);
}

void SaveSlotDialog::refresh() {}
