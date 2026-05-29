#pragma once
#include <QPixmap>
#include <QVector>
#include <QString>
#include <QColor>

class SpriteSheet {
public:
    SpriteSheet() = default;

    bool load(const QString &path, int frameWidth, int frameHeight);

    // Legacy fallback (no longer uses color arg)
    void generatePlaceholder(int frameCount, int w, int h, QColor color);

    // Pixel-art cat generators — one per state
    void generateIdle   (int frames);
    void generateWalk   (int frames);
    void generateSleep  (int frames);
    void generateHungry (int frames);
    void generateHappy  (int frames);
    void generateReact  (int frames);
    void generateDragged(int frames);

    int     frameCount()                   const { return m_frames.size(); }
    QPixmap frame(int index)               const;
    QPixmap scaledFrame(int index, int w, int h) const;

private:
    QVector<QPixmap> m_frames;
    int m_frameW = 64;
    int m_frameH = 64;
};
