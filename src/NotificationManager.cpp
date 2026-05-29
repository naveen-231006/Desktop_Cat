#include "NotificationManager.h"
#include <QDateTime>

NotificationManager::NotificationManager(QSystemTrayIcon *tray, QObject *parent)
    : QObject(parent), m_tray(tray) {}

void NotificationManager::notify(const QString &title, const QString &msg,
                                  QSystemTrayIcon::MessageIcon icon) {
    if (!m_enabled || !m_tray) return;
    qint64 now = QDateTime::currentMSecsSinceEpoch();
    if (now - m_lastTime < GAP_MS) return;
    m_lastTime = now;
    m_tray->showMessage(title, msg, icon, 4000);
}
