@echo off
REM ── Desktop Cat - Add to Windows startup ────────────────────────────────────
REM Run this once after building. It adds DesktopCat.exe to your registry
REM startup so it launches automatically when you log in.

SET APP_PATH=%~dp0DesktopCat.exe
IF NOT EXIST "%APP_PATH%" (
    echo ERROR: DesktopCat.exe not found in the same folder as this script.
    echo Please build the project first, then copy this script next to the .exe
    pause
    exit /b 1
)

REG ADD "HKCU\Software\Microsoft\Windows\CurrentVersion\Run" ^
    /v "DesktopCat" /t REG_SZ /d "\"%APP_PATH%\"" /f

echo.
echo Desktop Cat has been added to Windows startup!
echo It will launch automatically the next time you log in.
echo.
echo To remove it, run: remove_startup.bat
pause
