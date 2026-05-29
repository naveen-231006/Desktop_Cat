#pragma once
#include <QWidget>
#include <QTimer>
#include <QElapsedTimer>
#include <QLabel>
#include <QMap>
#include <QList>
#include <QSystemTrayIcon>
#include "Pet.h"
#include "SpriteSheet.h"
#include "StatsWidget.h"
#include "SoundManager.h"
#include "NotificationManager.h"
#include "FoodItem.h"
#include "PawPrint.h"
#include "YarnBall.h"
#include "LaserPointer.h"
#include "BirdGame.h"
#include "AccessoryOverlay.h"
#include "DesktopIntegration.h"
#include "SettingsWindow.h"

struct Animation { SpriteSheet sheet; int fps=8, frameCount=4; };

class PetWindow : public QWidget {
    Q_OBJECT
public:
    explicit PetWindow(QWidget *parent=nullptr);

protected:
    void paintEvent(QPaintEvent *)         override;
    void mousePressEvent(QMouseEvent *)    override;
    void mouseReleaseEvent(QMouseEvent *)  override;
    void mouseMoveEvent(QMouseEvent *)     override;
    void mouseDoubleClickEvent(QMouseEvent *) override;
    void contextMenuEvent(QContextMenuEvent *)override;

private slots:
    void gameLoop();
    void onStateChanged(PetState s);
    void showSpeechBubble(const QString &msg);
    void spawnFood(int index);
    void spawnYarnBall();
    void spawnLaser();
    void spawnBirds();
    void showSettings();
    void showSaveSlots();
    void showWeatherReaction();
    void spawnSecondCat();
    void toggleStats();
    void onSpawnPawPrint(QPoint pos, bool facingRight);
    void onBirthday();
    void onAppChanged(const QString &app, const QString &reaction);

private:
    void    loadAnimations();
    void    buildTrayIcon();
    QPixmap tintedFrame(int index);
    void    drawBirthdayOverlay(QPainter &p);
    void    updateTrayTooltip();

    Pet                 *m_pet;
    QTimer               m_timer;
    QElapsedTimer        m_clock;

    QMap<PetState,Animation*> m_anims;
    Animation           *m_currentAnim = nullptr;
    int                  m_frameIndex  = 0;
    float                m_frameTimer  = 0.0f;

    QLabel              *m_bubble;
    QLabel              *m_nameLabel;
    QTimer               m_bubbleTimer;
    QTimer               m_purrTimer;

    bool                 m_dragging   = false;
    QPoint               m_dragOffset;

    SoundManager        *m_sound;
    NotificationManager *m_notify      = nullptr;
    StatsWidget         *m_stats;
    AccessoryOverlay    *m_accessories;
    DesktopIntegration  *m_desktop;
    QSystemTrayIcon     *m_tray        = nullptr;

    QList<FoodItem*>     m_foods;
    PetWindow           *m_secondCat   = nullptr;
    YarnBall            *m_yarn        = nullptr;
    LaserPointer        *m_laser       = nullptr;
    BirdGame            *m_birds       = nullptr;

    float   m_notifyTimer   = 0.0f;
    float   m_birthdayTimer = 0.0f;
    bool    m_showBirthday  = false;

    static constexpr int PET_W = 96;
    static constexpr int PET_H = 96;
};
