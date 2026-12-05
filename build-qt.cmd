@echo off
setlocal
cd /d "%~dp0"
if not defined METRO_QT_DIR set "METRO_QT_DIR=%~dp0build\qt-sdk\6.8.3\msvc2022_64"
if not exist "%METRO_QT_DIR%\lib\cmake\Qt6\Qt6Config.cmake" (
    echo Set METRO_QT_DIR to a Qt 6 MSVC 64-bit kit directory.
    exit /b 1
)
set "TOOLS_DIR=D:\visual studio\Common7\IDE\CommonExtensions\Microsoft\CMake"
if not defined VSCMD_VER call "D:\visual studio\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
set "PATH=%TOOLS_DIR%\Ninja;%TOOLS_DIR%\CMake\bin;%PATH%"
cmake -S qt -B build/qt-widget -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=%METRO_QT_DIR%"
if errorlevel 1 exit /b 1
cmake --build build/qt-widget
if errorlevel 1 exit /b 1
"%METRO_QT_DIR%\bin\windeployqt.exe" --release --no-translations --no-compiler-runtime --no-opengl-sw "build\qt-widget\MetroQt.exe"
exit /b %errorlevel%
