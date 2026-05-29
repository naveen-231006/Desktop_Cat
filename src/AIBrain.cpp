#include "AIBrain.h"
#include <QStandardPaths>
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonArray>
#include <QRandomGenerator>
#include <QTime>

AIBrain::AIBrain(QObject *parent) : QObject(parent) { load(); }

void AIBrain::recordInteraction() {
    int h = QTime::currentTime().hour();
    m_patterns[h].interactions++;
    m_totalInteractions++;
    m_lastActiveDate = QDate::currentDate();
    save();
}
void AIBrain::recordFeed()     { m_patterns[QTime::currentTime().hour()].feedCount++;  save(); }
void AIBrain::recordPet()      { m_patterns[QTime::currentTime().hour()].petCount++;   save(); }
void AIBrain::recordGamePlay() { recordInteraction(); }

QString AIBrain::personalityName() const {
    switch(m_personality){
        case Personality::Playful:      return "Playful";
        case Personality::Lazy:         return "Lazy";
        case Personality::Grumpy:       return "Grumpy";
        case Personality::Affectionate: return "Affectionate";
        case Personality::Curious:      return "Curious";
    }
    return "Playful";
}

bool AIBrain::userLikelyActive() const {
    int h = QTime::currentTime().hour();
    // Check if historically user is active around this hour
    int nearby = m_patterns[h].interactions
               + m_patterns[(h+23)%24].interactions
               + m_patterns[(h+1)%24].interactions;
    return nearby > 3;
}

int AIBrain::predictedFeedHour() const {
    int best = 8; int bestCount = 0;
    for(int i=0;i<24;i++){
        if(m_patterns[i].feedCount > bestCount){
            bestCount = m_patterns[i].feedCount;
            best = i;
        }
    }
    return best;
}

float AIBrain::moodModifier() const {
    switch(m_personality){
        case Personality::Grumpy:       return -0.15f;
        case Personality::Affectionate: return  0.10f;
        case Personality::Lazy:         return -0.05f;
        default:                        return  0.0f;
    }
}

QString AIBrain::generateMessage(float hunger, float happiness,
                                  float energy, const QString &name) const {
    auto rng = QRandomGenerator::global();
    int  h   = QTime::currentTime().hour();

    QVector<QString> candidates;

    // Personality-flavoured messages
    switch(m_personality){
    case Personality::Grumpy:
        if(hunger>70) candidates << "...fine, I'm hungry. Whatever." << "Feed me. Now." << "Hmph. Starving here.";
        if(happiness>80) candidates << "I guess today is... acceptable." << "Not bad. I suppose.";
        candidates << "Don't stare at me." << "What do you want?" << "..." << "Leave me alone.";
        break;
    case Personality::Lazy:
        if(energy<40) candidates << "So... tired..." << "Can't move. Too comfy." << "Nap time. Again.";
        candidates << "*yawns*" << "zzzz..." << "Five more minutes..." << "Bed > everything.";
        break;
    case Personality::Affectionate:
        candidates << "I love you! 💕" << "You're my favourite human! 🥰" << "Stay close! 🐾";
        if(happiness>70) candidates << "*rubs against you* 💕" << "Best. Day. Ever! 😻";
        break;
    case Personality::Curious:
        candidates << "What's that?? 👀" << "I heard something!" << "Ooh, what are you doing?";
        candidates << "Tell me everything!" << "That's interesting... 🔍" << "*investigates*";
        break;
    case Personality::Playful:
    default:
        candidates << "Play with me! 🐾" << "Catch me if you can!" << "Boing! 🎉";
        break;
    }

    // Time-aware messages
    if(h>=22||h<5)  candidates << "Psst... night patrol time 🌙" << "I can see in the dark 👀";
    if(h>=6&&h<9)   candidates << "Good morning, "+name+"! ☀️" << "Breakfast time? 🍣";
    if(h>=12&&h<14) candidates << "Lunch? For me too please 🍣" << "*afternoon stretch*";
    if(h>=17&&h<19) candidates << "You're home! 🎉" << "Evening cuddle time? 💕";

    // Schedule-aware
    if(userLikelyActive() && hunger > 60)
        candidates << "Hey, it's usually feeding time about now... 🍣";
    if(!userLikelyActive() && m_totalInteractions > 20)
        candidates << "You're unusually quiet today..." << "Everything okay? 🥺";

    // State-aware
    if(hunger>80) candidates << "I'm SO hungry "+name+"! 😿" << "FEED ME PLEASE 🍣😿";
    if(happiness<25) candidates << "I feel sad 😢" << "Need hugs "+name+" 🥺";
    if(energy<20)  candidates << "Falling... asleep... 💤" << "*can barely keep eyes open*";
    if(happiness>85&&hunger<30) candidates << "Life is PERFECT 😻" << "Best human ever! 💕";

    // Filter out recently used messages
    QVector<QString> fresh;
    for(auto &m : candidates)
        if(!m_recentMessages.contains(m)) fresh << m;
    if(fresh.isEmpty()) fresh = candidates;

    QString chosen = fresh[rng->bounded(fresh.size())];
    m_recentMessages.append(chosen);
    if(m_recentMessages.size()>6) m_recentMessages.removeFirst();
    return chosen;
}

// ── Persistence ────────────────────────────────────────────────────────────
QString AIBrain::saveFilePath() const {
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + "/ai_brain.json";
}

void AIBrain::save() {
    QJsonObject root;
    root["personality"] = (int)m_personality;
    root["totalInteractions"] = m_totalInteractions;
    root["hat"]    = m_hat;
    root["collar"] = m_collar;
    root["bow"]    = m_bow;
    QJsonArray pa;
    for(int i=0;i<24;i++){
        QJsonObject p;
        p["i"]=m_patterns[i].interactions;
        p["f"]=m_patterns[i].feedCount;
        p["p"]=m_patterns[i].petCount;
        pa.append(p);
    }
    root["patterns"] = pa;
    QFile f(saveFilePath());
    if(f.open(QIODevice::WriteOnly)) f.write(QJsonDocument(root).toJson());
}

void AIBrain::load() {
    QFile f(saveFilePath());
    if(!f.open(QIODevice::ReadOnly)) return;
    QJsonObject root = QJsonDocument::fromJson(f.readAll()).object();
    m_personality = (Personality)root.value("personality").toInt(0);
    m_totalInteractions = root.value("totalInteractions").toInt(0);
    m_hat    = root.value("hat").toString("");
    m_collar = root.value("collar").toString("");
    m_bow    = root.value("bow").toString("");
    QJsonArray pa = root.value("patterns").toArray();
    for(int i=0;i<qMin(24,(int)pa.size());i++){
        QJsonObject p = pa[i].toObject();
        m_patterns[i].interactions = p.value("i").toInt(0);
        m_patterns[i].feedCount    = p.value("f").toInt(0);
        m_patterns[i].petCount     = p.value("p").toInt(0);
    }
}
