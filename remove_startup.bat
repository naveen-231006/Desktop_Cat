@echo off
REG DELETE "HKCU\Software\Microsoft\Windows\CurrentVersion\Run" /v "DesktopCat" /f
echo Desktop Cat removed from Windows startup.
pause
