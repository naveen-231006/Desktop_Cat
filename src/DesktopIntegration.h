#pragma once
#include <QObject>
#include <QTimer>
#include <QString>

// Polls the active foreground window title on Windows
// and emits reactions based on what app is open
class DesktopIntegration : public QObject {
    Q_OBJECT
public:
    explicit DesktopIntegration(QObject *parent = nullptr);
    QString currentApp() const { return m_currentApp; }

signals:
    void appChanged(const QString &appName, const QString &reaction);

private:
    void     poll();
    QString  classify(const QString &title) const;

    QTimer  m_timer;
    QString m_currentApp;
    QString m_lastReaction;
    float   m_cooldown = 0.0f;
};
