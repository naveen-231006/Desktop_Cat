#pragma once
#include <QObject>
#include <QMap>
#include <QVector>
#include <QString>
#include <QTime>
#include <QDate>
#include <QJsonObject>

// Personality types that shape dialogue and behaviour
enum class Personality { Playful, Lazy, Grumpy, Affectionate, Curious };

// Tracks hourly activity patterns to learn the user's schedule
struct HourlyPattern {
    int interactions = 0;   // how many times user interacted this hour
    int feedCount    = 0;
    int petCount     = 0;
};

class AIBrain : public QObject {
    Q_OBJECT
public:
    explicit AIBrain(QObject *parent = nullptr);

    // Called by Pet on every user action
    void recordInteraction();
    void recordFeed();
    void recordPet();
    void recordGamePlay();

    // Returns context-aware message
    QString generateMessage(float hunger, float happiness, float energy,
                            const QString &petName) const;

    // Personality
    Personality personality()    const { return m_personality; }
    QString personalityName()    const;
    void    setPersonality(Personality p) { m_personality = p; save(); }

    // Predictions
    bool  userLikelyActive()     const;   // based on learned schedule
    int   predictedFeedHour()    const;   // hour user usually feeds
    float moodModifier()         const;   // -1..1 personality mood offset

    // Accessory
    QString equippedHat()        const { return m_hat; }
    QString equippedCollar()     const { return m_collar; }
    QString equippedBow()        const { return m_bow; }
    void    setHat(const QString &h)    { m_hat=h;    save(); }
    void    setCollar(const QString &c) { m_collar=c; save(); }
    void    setBow(const QString &b)    { m_bow=b;    save(); }

    void save();
    void load();

private:
    QString saveFilePath() const;

    Personality          m_personality = Personality::Playful;
    HourlyPattern        m_patterns[24];
    int                  m_totalInteractions = 0;
    QDate                m_lastActiveDate;

    // Accessories
    QString m_hat    = "";
    QString m_collar = "";
    QString m_bow    = "";

    // Dialogue memory — avoid repeating last 5 messages
    mutable QVector<QString> m_recentMessages;
};
