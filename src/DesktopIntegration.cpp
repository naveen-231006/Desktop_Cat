#include "DesktopIntegration.h"
#include <QRandomGenerator>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

DesktopIntegration::DesktopIntegration(QObject *parent) : QObject(parent) {
    connect(&m_timer, &QTimer::timeout, this, &DesktopIntegration::poll);
    m_timer.start(5000); // check every 5 seconds
}

void DesktopIntegration::poll() {
#ifdef Q_OS_WIN
    HWND hwnd = GetForegroundWindow();
    if(!hwnd) return;
    wchar_t buf[512] = {0};
    GetWindowTextW(hwnd, buf, 512);
    QString title = QString::fromWCharArray(buf).toLower();
    if(title.isEmpty()) return;

    QString app = classify(title);
    if(app == m_currentApp) return;
    m_currentApp = app;

    // Generate a reaction
    QStringList reactions;
    if(app=="game")
        reactions={"You're gaming without me?! 😾","Can I play too? 🎮","Ooh what game is that? 👀"};
    else if(app=="video")
        reactions={"*watches screen intently* 👀","Is that a bird on screen?! 🐦","Ooh moving pictures!"};
    else if(app=="music")
        reactions={"*ears perk up* 🎵","I like this song! 🎶","*tail sways to the beat*"};
    else if(app=="code")
        reactions={"Coding again? 💻","*walks across keyboard* 🐾","Can I help? I'll sit on the keyboard!"};
    else if(app=="browser")
        reactions={"Surfing the web? 🌐","Look up cat videos! 🐱","Are you looking at other cats?! 😾"};
    else if(app=="work")
        reactions={"Work work work... 😴","Pet me instead? 🥺","You need a break! 🐾"};
    else if(app=="food")
        reactions={"FOOD?! Where?! 🍣😻","Did someone say food? 🐟","I want some too! 😻"};
    else
        reactions={"*watches curiously* 👀","What are you doing? 🔍","Hmm..."};

    if(reactions.isEmpty()) return;
    QString r = reactions[QRandomGenerator::global()->bounded(reactions.size())];
    if(r != m_lastReaction){
        m_lastReaction = r;
        emit appChanged(app, r);
    }
#endif
}

QString DesktopIntegration::classify(const QString &title) const {
    if(title.contains("steam")||title.contains("game")||title.contains("minecraft")
       ||title.contains("fortnite")||title.contains("league"))  return "game";
    if(title.contains("youtube")||title.contains("netflix")||title.contains("vlc")
       ||title.contains("video"))                               return "video";
    if(title.contains("spotify")||title.contains("music")||title.contains("itunes")) return "music";
    if(title.contains("visual studio")||title.contains("vscode")||title.contains("qt creator")
       ||title.contains("code")||title.contains("notepad++"))   return "code";
    if(title.contains("chrome")||title.contains("firefox")||title.contains("edge")
       ||title.contains("browser"))                             return "browser";
    if(title.contains("word")||title.contains("excel")||title.contains("outlook")
       ||title.contains("teams")||title.contains("slack"))      return "work";
    if(title.contains("food")||title.contains("recipe")||title.contains("doordash")
       ||title.contains("uber eats"))                           return "food";
    return "other";
}
