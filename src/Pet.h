#pragma once
#include <QObject>
#include <QPoint>
#include <QRect>
#include <QColor>
#include <QJsonObject>
#include <QString>
#include <QDate>
#include "AIBrain.h"

enum class PetState {
    Idle, Walking, Sleeping, LyingDown, Hungry, Happy, Dragged, Reacting, Birthday
};

struct PetStats {
    float hunger    = 50.0f;
    float happiness = 80.0f;
    float energy    = 100.0f;
    int   age       = 0;
    QDate birthday;
    QJsonObject toJson()  const;
    void fromJson(const QJsonObject &o);
};

struct SaveSlot {
    QString  name;
    PetStats stats;
    QPoint   pos;
    QColor   tint;
    bool     used = false;
};

class Pet : public QObject {
    Q_OBJECT
public:
    explicit Pet(QObject *parent = nullptr);
    ~Pet();

    PetState   state()        const { return m_state; }
    PetStats  &stats()              { return m_stats; }
    QPoint     position()     const { return m_pos; }
    bool       facingRight()  const { return m_facingRight; }
    QColor     tintColor()    const { return m_tintColor; }
    QString    name()         const { return m_name; }
    int        currentSlot()  const { return m_slot; }
    AIBrain   *brain()              { return m_brain; }

    void setTintColor(QColor c)    { m_tintColor=c; save(); emit tintChanged(c); }
    void setName(const QString &n) { m_name=n; save(); emit nameChanged(n); }

    void onClicked();
    void onStartDrag();
    void onEndDrag(QPoint pos);
    void onFed(float hungerReduce=40.0f, float happyBoost=10.0f);
    void onPetted();
    void onFoodDropped(const QString &foodName, float hr, float hb);
    void onYarnPlayed();
    void onLaserCaught();
    void onBirdCaught(int count);

    void update(float dt, const QRect &screen);
    void save(int slot=-1);
    void load(int slot=-1);
    void saveToSlot(int slot);
    void loadFromSlot(int slot);
    QList<SaveSlot> allSlots() const;

    QString moodMessage() const;
    bool    isBirthday()  const;

signals:
    void stateChanged(PetState s);
    void statsChanged();
    void showMessage(const QString &msg);
    void playSound(int soundId);
    void tintChanged(QColor c);
    void nameChanged(const QString &n);
    void spawnPawPrint(QPoint pos, bool facingRight);
    void birthdayTriggered();

private:
    void    setState(PetState s);
    void    pickNewWalkTarget(const QRect &r);
    void    decayStats(float dt);
    QString saveFilePath(int slot) const;

    PetState m_state       = PetState::Idle;
    PetStats m_stats;
    QPoint   m_pos         = QPoint(300,500);
    QPoint   m_walkTarget  = QPoint(300,500);
    bool     m_facingRight = true;
    QColor   m_tintColor   = QColor(255,255,255);
    QString  m_name        = "Mochi";
    int      m_slot        = 0;
    AIBrain *m_brain;

    float m_idleTimer    = 0.0f;
    float m_reactTimer   = 0.0f;
    float m_stateTimer   = 0.0f;
    float m_saveTimer    = 0.0f;
    float m_pawTimer     = 0.0f;
    float m_lyingTimer   = 0.0f;
    bool  m_birthdayShown= false;

    static constexpr float WALK_SPEED       = 80.0f;
    static constexpr float IDLE_BEFORE_LIE  = 10.0f;
    static constexpr float LIE_BEFORE_SLEEP = 6.0f;
    static constexpr float HUNGER_RATE      = 0.8f;
    static constexpr float HAPPINESS_RATE   = 0.3f;
    static constexpr float ENERGY_RATE      = 0.2f;
    static constexpr float ENERGY_RESTORE   = 1.5f;
    static constexpr float PAW_INTERVAL     = 0.4f;
};
