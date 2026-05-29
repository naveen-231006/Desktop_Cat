#pragma once
#include <QObject>
#include <QSystemTrayIcon>

class NotificationManager : public QObject {
    Q_OBJECT
public:
    explicit NotificationManager(QSystemTrayIcon *tray, QObject *parent=nullptr);
    void notify(const QString &title, const QString &msg,
                QSystemTrayIcon::MessageIcon icon=QSystemTrayIcon::Information);
    void setEnabled(bool on) { m_enabled=on; }
    bool isEnabled() const   { return m_enabled; }
private:
    QSystemTrayIcon *m_tray;
    bool             m_enabled  = true;
    qint64           m_lastTime = 0;
    static constexpr int GAP_MS = 12000;
};
