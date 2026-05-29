#include "SpriteSheet.h"
#include <QPainter>
#include <QDebug>
#include <QtMath>

static QPixmap drawCat(
    QColor body, QColor dark, QColor belly, QColor eyeCol,
    QColor nose, QColor innerEar, QColor whiskerCol, QColor paw,
    bool blink, int legOff, bool puff, bool happy,
    bool hungry, bool sleeping, bool surprised, float tailAngle)
{
    QPixmap pm(64, 64);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, false);

    const int S = 4;
    auto h = [&](int c,int r,int len,QColor col){ for(int i=0;i<len;i++) p.fillRect((c+i)*S,r*S,S,S,col); };
    auto v = [&](int c,int r,int len,QColor col){ for(int i=0;i<len;i++) p.fillRect(c*S,(r+i)*S,S,S,col); };
    auto d = [&](int c,int r,QColor col){ p.fillRect(c*S,r*S,S,S,col); };

    // Body
    int bw = puff ? 9 : 8, bx = puff ? 2 : 3;
    h(bx,6,bw,body); h(bx,7,bw,body); h(bx,8,bw,body);
    h(bx,9,bw,body); h(bx,10,bw,body);
    h(bx-1,11,bw+2,body); h(bx-1,12,bw+2,body);
    h(bx,13,bw,body); h(bx,14,bw,body);
    // belly
    h(5,9,4,belly); h(5,10,4,belly); h(5,11,4,belly); h(5,12,4,belly);
    // stripes
    h(4,7,2,dark); h(7,7,2,dark); h(3,10,2,dark); h(9,10,2,dark);

    // Head
    h(3,1,8,body); h(2,2,10,body); h(2,3,10,body); h(2,4,10,body); h(3,5,8,body);

    // Ears
    h(2,0,2,body); d(2,-1,body);
    h(10,0,2,body); d(11,-1,body);
    d(3,0,innerEar); d(10,0,innerEar);

    // Eyes
    if (blink || sleeping) {
        h(3,3,2,dark); h(9,3,2,dark);
    } else if (happy) {
        d(3,3,dark); d(4,2,dark); d(5,3,dark);
        d(9,3,dark); d(10,2,dark); d(11,3,dark);
    } else if (surprised) {
        p.fillRect(3*S,2*S,2*S,3*S,eyeCol);
        p.fillRect(9*S,2*S,2*S,3*S,eyeCol);
        p.fillRect(4*S,3*S,S,S,QColor(20,20,20));
        p.fillRect(10*S,3*S,S,S,QColor(20,20,20));
    } else {
        p.fillRect(3*S,2*S,2*S,2*S,eyeCol);
        p.fillRect(9*S,2*S,2*S,2*S,eyeCol);
        d(4,3,QColor(20,20,20)); d(10,3,QColor(20,20,20));
        p.fillRect(3*S,2*S,S,S,QColor(255,255,255,130));
        p.fillRect(9*S,2*S,S,S,QColor(255,255,255,130));
    }

    // Nose
    p.fillRect(6*S,4*S,2*S,S,nose);

    // Mouth
    if (hungry) {
        p.fillRect(5*S,5*S,4*S,2*S,QColor(80,20,20));
        p.fillRect(5*S,6*S,4*S,S,QColor(255,130,130));
    } else {
        d(5,5,dark); d(8,5,dark);
    }

    // Whiskers
    p.fillRect(0,4*S,2*S,2,whiskerCol); p.fillRect(0,5*S,2*S,2,whiskerCol);
    p.fillRect(12*S,4*S,4*S,2,whiskerCol); p.fillRect(12*S,5*S,4*S,2,whiskerCol);

    // Cheeks
    if (happy || sleeping) {
        d(2,4,QColor(255,160,160,140)); d(11,4,QColor(255,160,160,140));
    }

    // Tail
    int ta = (int)(tailAngle * 1.5f);
    v(13,8,4,body); h(13+ta,7,2,body); d(13+ta*2,6,body);

    // Legs & paws
    int lly=14, rly=14;
    if (!sleeping) { lly+=legOff; rly-=legOff; }
    v(4,lly,2,body); v(9,rly,2,body);
    h(3,lly+2,3,paw); h(8,rly+2,3,paw);

    // Zzz
    if (sleeping) {
        p.setFont(QFont("Arial",10,QFont::Bold));
        p.setPen(QColor(150,180,255));
        p.drawText(44,18,"z");
        p.setFont(QFont("Arial",8));
        p.drawText(50,12,"z");
    }

    return pm;
}

bool SpriteSheet::load(const QString &path, int fw, int fh) {
    m_frameW=fw; m_frameH=fh; m_frames.clear();
    QPixmap sheet(path);
    if (sheet.isNull()) return false;
    int cols = sheet.width()/fw;
    for (int i=0;i<cols;i++) m_frames.append(sheet.copy(i*fw,0,fw,fh));
    return true;
}

void SpriteSheet::generatePlaceholder(int frameCount, int w, int h, QColor color) {
    (void)color; m_frameW=w; m_frameH=h; m_frames.clear();
    for (int i=0;i<frameCount;i++) {
        float tail = qSin(i*6.28f/frameCount);
        m_frames << drawCat(
            QColor(180,160,220),QColor(120,100,160),QColor(220,210,240),
            QColor(80,180,80),QColor(255,150,150),QColor(255,180,200),
            QColor(130,120,110),QColor(210,200,230),
            false,0,false,false,false,false,false,tail);
    }
}

void SpriteSheet::generateIdle(int frames) {
    m_frameW=m_frameH=64; m_frames.clear();
    for (int i=0;i<frames;i++) {
        bool blink=(i==frames-1);
        float tail=qSin(i*3.14159f/frames);
        m_frames << drawCat(QColor(232,160,80),QColor(190,110,40),QColor(255,200,160),
            QColor(60,200,80),QColor(255,150,150),QColor(255,180,192),
            QColor(140,120,100),QColor(255,210,180),
            blink,0,false,false,false,false,false,tail);
    }
}

void SpriteSheet::generateWalk(int frames) {
    m_frameW=m_frameH=64; m_frames.clear();
    for (int i=0;i<frames;i++) {
        int lo=(i%2==0)?1:-1;
        float tail=qSin(i*6.28318f/frames);
        m_frames << drawCat(QColor(170,170,170),QColor(110,110,110),QColor(230,230,230),
            QColor(120,160,210),QColor(255,150,150),QColor(255,180,192),
            QColor(100,100,100),QColor(210,210,210),
            false,lo,false,false,false,false,false,tail);
    }
}

void SpriteSheet::generateSleep(int frames) {
    m_frameW=m_frameH=64; m_frames.clear();
    for (int i=0;i<frames;i++)
        m_frames << drawCat(QColor(245,237,208),QColor(200,185,155),QColor(255,245,230),
            QColor(180,140,100),QColor(255,180,180),QColor(255,200,200),
            QColor(180,160,130),QColor(245,230,210),
            false,0,false,false,false,true,false,0.0f);
}

void SpriteSheet::generateHungry(int frames) {
    m_frameW=m_frameH=64; m_frames.clear();
    for (int i=0;i<frames;i++) {
        float tail=qSin(i*6.28318f/frames)*0.5f;
        m_frames << drawCat(QColor(170,119,68),QColor(120,80,40),QColor(220,180,140),
            QColor(200,140,40),QColor(255,150,150),QColor(255,180,192),
            QColor(120,95,70),QColor(210,180,150),
            false,0,false,false,true,false,false,tail);
    }
}

void SpriteSheet::generateHappy(int frames) {
    m_frameW=m_frameH=64; m_frames.clear();
    for (int i=0;i<frames;i++) {
        int lo=(i%2==0)?1:0;
        float tail=qSin(i*6.28318f/frames);
        m_frames << drawCat(QColor(232,160,80),QColor(190,110,40),QColor(255,220,180),
            QColor(60,200,80),QColor(255,150,150),QColor(255,180,192),
            QColor(140,120,100),QColor(255,210,180),
            false,lo,false,true,false,false,false,tail);
    }
}

void SpriteSheet::generateReact(int frames) {
    m_frameW=m_frameH=64; m_frames.clear();
    for (int i=0;i<frames;i++)
        m_frames << drawCat(QColor(232,160,80),QColor(190,110,40),QColor(255,200,160),
            QColor(60,200,80),QColor(255,150,150),QColor(255,180,192),
            QColor(140,120,100),QColor(255,210,180),
            false,0,true,false,false,false,false,0.5f);
}

void SpriteSheet::generateDragged(int frames) {
    m_frameW=m_frameH=64; m_frames.clear();
    for (int i=0;i<frames;i++) {
        int lo=(i%2==0)?2:-2;
        m_frames << drawCat(QColor(60,60,60),QColor(30,30,30),QColor(130,130,130),
            QColor(240,200,20),QColor(255,150,150),QColor(255,180,192),
            QColor(80,80,80),QColor(90,90,90),
            false,lo,false,false,false,false,true,0.0f);
    }
}

QPixmap SpriteSheet::frame(int index) const {
    if (m_frames.isEmpty()) return QPixmap();
    return m_frames[qBound(0,index,m_frames.size()-1)];
}

QPixmap SpriteSheet::scaledFrame(int index, int w, int h) const {
    return frame(index).scaled(w,h,Qt::KeepAspectRatio,Qt::FastTransformation);
}
