#include "SoundManager.h"
#include <QBuffer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QRandomGenerator>
#include <QtMath>

SoundManager::SoundManager(QObject *parent) : QObject(parent) {}

QByteArray SoundManager::buildWav(const QVector<float> &samples, int sr) {
    QByteArray pcm;
    for (float s : samples) {
        qint16 v = qBound(-32767,(int)(s*32767),32767);
        pcm.append(char(v&0xFF)); pcm.append(char((v>>8)&0xFF));
    }
    auto le16=[](quint16 v)->QByteArray{ QByteArray b; b.append(char(v&0xFF)); b.append(char((v>>8)&0xFF)); return b;};
    auto le32=[](quint32 v)->QByteArray{ QByteArray b; b.append(char(v&0xFF)); b.append(char((v>>8)&0xFF)); b.append(char((v>>16)&0xFF)); b.append(char((v>>24)&0xFF)); return b;};
    QByteArray w;
    w+="RIFF"; w+=le32(36+pcm.size()); w+="WAVE";
    w+="fmt "; w+=le32(16); w+=le16(1); w+=le16(1);
    w+=le32(sr); w+=le32(sr*2); w+=le16(2); w+=le16(16);
    w+="data"; w+=le32(pcm.size()); w+=pcm;
    return w;
}

QByteArray SoundManager::makePurr() {
    const int SR=22050; int N=SR*1.2f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=(t<0.1f)?t/0.1f:(t>1.0f)?(1.2f-t)/0.2f:1.0f;
        float mod=0.5f+0.5f*qSin(2*M_PI*25*t);
        s[i]=env*mod*0.18f*(qSin(2*M_PI*28*t)+0.6f*qSin(2*M_PI*56*t)+0.3f*qSin(2*M_PI*84*t));
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makePurrDeep() {
    const int SR=22050; int N=SR*1.5f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=(t<0.15f)?t/0.15f:(t>1.3f)?(1.5f-t)/0.2f:1.0f;
        float mod=0.5f+0.5f*qSin(2*M_PI*18*t);
        s[i]=env*mod*0.22f*(qSin(2*M_PI*20*t)+0.7f*qSin(2*M_PI*40*t)+0.4f*qSin(2*M_PI*60*t));
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeMeow() {
    const int SR=22050; int N=SR*0.5f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=qSin(M_PI*t/0.5f)*qExp(-t*1.5f);
        float freq=400+350*qSin(M_PI*t/0.3f);
        s[i]=env*0.30f*(qSin(2*M_PI*freq*t)+0.4f*qSin(4*M_PI*freq*t)+0.2f*qSin(6*M_PI*freq*t));
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeMeowLong() {
    const int SR=22050; int N=SR*0.9f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=qSin(M_PI*t/0.9f)*qPow(1.0f-t/0.9f,0.3f);
        float freq=(t<0.4f)?(300+500*(t/0.4f)):(800-400*((t-0.4f)/0.5f));
        s[i]=env*0.28f*(qSin(2*M_PI*freq*t)+0.35f*qSin(4*M_PI*freq*t));
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeMeowHigh() {
    const int SR=22050; int N=SR*0.35f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=qSin(M_PI*t/0.35f);
        float freq=900+400*qSin(M_PI*t/0.35f);
        s[i]=env*0.25f*(qSin(2*M_PI*freq*t)+0.2f*qSin(4*M_PI*freq*t));
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeNom() {
    const int SR=22050; int N=SR*0.4f;
    QVector<float> s(N);
    auto rng=QRandomGenerator::global();
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float noise=(rng->generateDouble()*2.0-1.0);
        float smack1=qExp(-qAbs(t-0.05f)*60)*qSin(2*M_PI*500*t);
        float smack2=qExp(-qAbs(t-0.22f)*60)*qSin(2*M_PI*450*t);
        s[i]=0.35f*(noise*qExp(-t*8)*0.2f+smack1+smack2);
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeYawn() {
    const int SR=22050; int N=SR*1.0f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=qSin(M_PI*t/1.0f);
        float freq=180+160*qSin(M_PI*t/1.0f);
        s[i]=env*0.20f*(1.0f+0.04f*qSin(2*M_PI*6*t))*(qSin(2*M_PI*freq*t)+0.3f*qSin(4*M_PI*freq*t));
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeSqueak() {
    const int SR=22050; int N=SR*0.25f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        s[i]=qExp(-t*18.0f)*0.26f*qSin(2*M_PI*(1400-900*t/0.25f)*t);
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeHiss() {
    const int SR=22050; int N=SR*0.6f;
    QVector<float> s(N);
    auto rng=QRandomGenerator::global();
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=(t<0.05f)?t/0.05f:(t>0.5f)?(0.6f-t)/0.1f:1.0f;
        float noise=(rng->generateDouble()*2.0-1.0);
        s[i]=env*0.22f*(noise*0.7f+qSin(2*M_PI*2800*t)*0.3f+qSin(2*M_PI*3500*t)*0.2f);
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeChirp() {
    const int SR=22050; int N=SR*0.3f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float burst=(qSin(2*M_PI*40*t)>0)?1.0f:0.0f;
        float freq=800+200*qSin(2*M_PI*20*t);
        s[i]=qExp(-t*5)*burst*0.24f*qSin(2*M_PI*freq*t);
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeTrill() {
    const int SR=22050; int N=SR*0.5f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=qSin(M_PI*t/0.5f);
        float trill=(qSin(2*M_PI*30*t)>0)?1.0f:0.7f;
        float freq=500+100*trill;
        s[i]=env*trill*0.22f*(qSin(2*M_PI*freq*t)+0.3f*qSin(4*M_PI*freq*t));
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeGrowl() {
    const int SR=22050; int N=SR*0.8f;
    QVector<float> s(N);
    auto rng=QRandomGenerator::global();
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=(t<0.1f)?t/0.1f:(t>0.7f)?(0.8f-t)/0.1f:1.0f;
        float mod=0.6f+0.4f*qSin(2*M_PI*12*t);
        s[i]=env*mod*0.20f*(qSin(2*M_PI*80*t)+0.5f*qSin(2*M_PI*160*t)+(rng->generateDouble()*2.0-1.0)*0.15f);
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeMrrp() {
    const int SR=22050; int N=SR*0.35f;
    QVector<float> s(N);
    for(int i=0;i<N;i++){
        float t=i/float(SR);
        float env=qSin(M_PI*t/0.35f);
        float freq=350+250*(t/0.35f)*(1.0f-t/0.35f)*4;
        s[i]=env*0.26f*(qSin(2*M_PI*freq*t)+0.25f*qSin(4*M_PI*freq*t));
    }
    return buildWav(s,SR);
}

QByteArray SoundManager::makeBirthday() {
    const int SR=22050;
    float notes[]={392,392,440,392,523,494};
    float durs[] ={0.2f,0.2f,0.4f,0.4f,0.4f,0.6f};
    QVector<float> s;
    for(int n=0;n<6;n++){
        int len=SR*durs[n];
        for(int i=0;i<len;i++){
            float t=i/float(SR);
            float env=(i<SR*0.02f)?i/float(SR*0.02f):(len-i<SR*0.05f)?(len-i)/float(SR*0.05f):1.0f;
            s.append(env*0.22f*(qSin(2*M_PI*notes[n]*t)+0.3f*qSin(4*M_PI*notes[n]*t)+0.1f*qSin(6*M_PI*notes[n]*t)));
        }
        for(int i=0;i<SR*0.05f;i++) s.append(0);
    }
    return buildWav(s,SR);
}

void SoundManager::playWav(const QByteArray &wav) {
    auto *buf=new QBuffer;
    buf->setData(wav);
    buf->open(QIODevice::ReadOnly);
    auto *player=new QMediaPlayer;
    auto *out=new QAudioOutput;
    out->setVolume(0.55f);
    player->setAudioOutput(out);
    player->setSourceDevice(buf,QUrl("audio/wav"));
    player->play();
    QObject::connect(player,&QMediaPlayer::playbackStateChanged,
        [player,buf,out](QMediaPlayer::PlaybackState st){
            if(st==QMediaPlayer::StoppedState){
                player->deleteLater(); buf->deleteLater(); out->deleteLater();
            }
        });
}

void SoundManager::play(int id) {
    if(!m_enabled) return;
    switch(id){
        case Purr:     playWav(makePurr());     break;
        case Meow:     playWav(makeMeow());     break;
        case NomNom:   playWav(makeNom());      break;
        case Yawn:     playWav(makeYawn());     break;
        case Squeak:   playWav(makeSqueak());   break;
        case Hiss:     playWav(makeHiss());     break;
        case Chirp:    playWav(makeChirp());    break;
        case Trill:    playWav(makeTrill());    break;
        case Growl:    playWav(makeGrowl());    break;
        case Mrrp:     playWav(makeMrrp());     break;
        case PurrDeep: playWav(makePurrDeep()); break;
        case MeowLong: playWav(makeMeowLong()); break;
        case MeowHigh: playWav(makeMeowHigh()); break;
        case Birthday: playWav(makeBirthday()); break;
        default: break;
    }
}
