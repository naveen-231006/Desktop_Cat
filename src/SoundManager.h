#pragma once
#include <QObject>

class SoundManager : public QObject {
    Q_OBJECT
public:
    enum Sound {
        Purr=0, Meow=1, NomNom=2, Yawn=3, Squeak=4,
        Hiss=5, Chirp=6, Trill=7, Growl=8, Mrrp=9,
        PurrDeep=10, MeowLong=11, MeowHigh=12, Birthday=13
    };
    explicit SoundManager(QObject *parent = nullptr);
    void setEnabled(bool on) { m_enabled = on; }
    bool isEnabled() const   { return m_enabled; }
public slots:
    void play(int soundId);
private:
    // Core sounds
    QByteArray makePurr();
    QByteArray makePurrDeep();
    QByteArray makeMeow();
    QByteArray makeMeowLong();
    QByteArray makeMeowHigh();
    QByteArray makeNom();
    QByteArray makeYawn();
    QByteArray makeSqueak();
    QByteArray makeHiss();
    QByteArray makeChirp();
    QByteArray makeTrill();
    QByteArray makeGrowl();
    QByteArray makeMrrp();
    QByteArray makeBirthday();
    void       playWav(const QByteArray &wav);
    QByteArray buildWav(const QVector<float> &s, int sr=22050);
    bool m_enabled = true;
};
