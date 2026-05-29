#include <QApplication>
#include <QSharedMemory>
#include <QMessageBox>
#include "PetWindow.h"

int main(int argc, char *argv[]) {
    // Qt6: High-DPI is always on, no setAttribute needed
    QApplication app(argc, argv);
    app.setApplicationName("DesktopCat");
    app.setOrganizationName("YourName");
    // Don't quit when all windows hidden (tray icon keeps it alive)
    app.setQuitOnLastWindowClosed(false);

    // ── Single-instance guard ─────────────────────────────────────────────
    QSharedMemory guard("DesktopCat_SingleInstance");
    if (!guard.create(1)) {
        QMessageBox::information(nullptr, "Desktop Cat",
            "Desktop Cat is already running!\nCheck your system tray.");
        return 0;
    }

    PetWindow window;
    return app.exec();
}
