# 🐱 Desktop Cat

A living, breathing cat that sits on your Windows desktop — fully animated, interactive, and persistent.

---

## Features
| Feature | Details |
|---|---|
| 🎨 Animated | Idle, Walk, Sleep, Hungry, Happy, React, Dragged states |
| 💖 Stats | Hunger, Happiness, Energy — decay over time |
| 🖱 Interactive | Click to react, double-click to pet, right-click for menu |
| 😴 Smart Sleep | Cat falls asleep when idle or low energy |
| 🍣 Hunger | Gets hungry over time, shows visual indicator |
| 💾 Persistent | Saves state to disk, survives restarts |
| 🔔 System Tray | Feed/Pet from tray icon, hide/show window |
| 🚀 Auto-start | Optional registry entry to launch at login |

---

## Build Instructions

### 1. Install Qt
Download from **https://www.qt.io/download** (free Open Source edition).

During install, select:
- ✅ Qt 6.x (or Qt 5.15)
- ✅ MinGW 64-bit compiler
- ✅ Qt Creator

### 2. Open the project
- Launch **Qt Creator**
- File → Open File or Project → select `DesktopCat.pro`
- Click **Configure Project** (accept defaults)

### 3. Build & Run
- Press **Ctrl+R** or click the green ▶ button
- The cat appears on your desktop immediately!

### 4. Auto-startup (optional)
After building, find your `DesktopCat.exe` in the build output folder, then:
- Copy `add_to_startup.bat` next to the `.exe`
- Double-click `add_to_startup.bat`
- Done — cat launches at every login

---

## Adding Real Sprites (optional)

The app ships with **generated placeholder sprites** (purple/blue cat drawn in code).
To use real pixel-art sprites:

1. Create PNG files: `cat_idle.png`, `cat_walk.png`, `cat_sleep.png`, etc.
2. Each file is a **horizontal sprite sheet**: frames side by side, each frame **64×64 px**
3. Drop them into `assets/sprites/`
4. Rebuild

Recommended frame counts:
| File | Frames |
|---|---|
| cat_idle.png | 4 |
| cat_walk.png | 6 |
| cat_sleep.png | 2 |
| cat_hungry.png | 4 |
| cat_happy.png | 4 |
| cat_react.png | 3 |
| cat_dragged.png | 2 |

Good free sprite sources: **itch.io** (search "cat sprite sheet pixel")

---

## Controls

| Action | Result |
|---|---|
| Left click + drag | Pick up and move the cat |
| Double click | Pet the cat (happiness +8) |
| Right click | Context menu (Feed, Pet, Stats, Quit) |
| System tray → Feed | Feed the cat (hunger -40) |
| System tray → Pet | Pet the cat (happiness +15) |
| System tray → Show/Hide | Toggle cat visibility |

---

## Project Structure

```
DesktopCat/
├── DesktopCat.pro      # Qt project file
├── add_to_startup.bat  # Windows auto-launch helper
├── remove_startup.bat
├── src/
│   ├── main.cpp        # Entry point, single-instance guard
│   ├── Pet.h/cpp       # State machine + stats (the "brain")
│   ├── PetWindow.h/cpp # Transparent overlay window + rendering
│   ├── StatsWidget.h/cpp # Floating HUD panel
│   └── SpriteSheet.h/cpp # Sprite sheet loader + placeholder generator
└── assets/
    ├── assets.qrc      # Qt resource bundle
    └── sprites/        # PNG sprite sheets go here
```

---

## Save File Location
Stats are saved automatically every 30 seconds to:
```
C:\Users\<you>\AppData\Roaming\YourName\DesktopCat\pet_save.json
```
Delete this file to reset your cat.
