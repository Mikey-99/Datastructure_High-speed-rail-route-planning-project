@echo off
setlocal
cd /d "%~dp0"
if not exist "build\qt-widget\MetroQt.exe" call "%~dp0build-qt.cmd"
if errorlevel 1 (
    pause
    exit /b 1
)
start "" "%~dp0build\qt-widget\MetroQt.exe"
