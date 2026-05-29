QT += core gui widgets multimedia network

CONFIG += c++17
TARGET = DesktopCat
TEMPLATE = app

SOURCES += \
    src/main.cpp \
    src/Pet.cpp \
    src/PetWindow.cpp \
    src/StatsWidget.cpp \
    src/SpriteSheet.cpp \
    src/SoundManager.cpp \
    src/FoodItem.cpp \
    src/NotificationManager.cpp \
    src/PawPrint.cpp \
    src/YarnBall.cpp \
    src/SaveSlotDialog.cpp \
    src/AIBrain.cpp \
    src/LaserPointer.cpp \
    src/BirdGame.cpp \
    src/AccessoryOverlay.cpp \
    src/SettingsWindow.cpp \
    src/DesktopIntegration.cpp

HEADERS += \
    src/Pet.h \
    src/PetWindow.h \
    src/StatsWidget.h \
    src/SpriteSheet.h \
    src/SoundManager.h \
    src/FoodItem.h \
    src/NotificationManager.h \
    src/PawPrint.h \
    src/YarnBall.h \
    src/SaveSlotDialog.h \
    src/AIBrain.h \
    src/LaserPointer.h \
    src/BirdGame.h \
    src/AccessoryOverlay.h \
    src/SettingsWindow.h \
    src/DesktopIntegration.h

RESOURCES += assets/assets.qrc

win32 {
    QMAKE_TARGET_DESCRIPTION = "Desktop Cat Pet"
}
