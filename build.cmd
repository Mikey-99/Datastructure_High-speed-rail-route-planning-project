@echo off
setlocal
cd /d "%~dp0"
call "D:\visual studio\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b %errorlevel%
if not exist build mkdir build
cl /nologo /EHsc /std:c++17 /utf-8 /Zi /Od /Fobuild\main.obj /Fdbuild\compile.pdb /Febuild\rail-route-planner.exe "main3.cpp"
exit /b %errorlevel%
