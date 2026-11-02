@echo off
setlocal
cd /d "%~dp0"
where cl >nul 2>nul
if not errorlevel 1 goto build
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto missing
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT goto missing
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
:build
if not exist build mkdir build
cl /nologo /std:c++20 /EHsc /W4 /WX /O2 /utf-8 Autoplay.cpp /Fo:build\Autoplay.obj /Fe:build\Autoplay.exe
if errorlevel 1 exit /b 1
build\Autoplay.exe --self-test
if errorlevel 1 exit /b 1
echo Ready: build\Autoplay.exe
exit /b 0
:missing
echo Install Visual Studio Build Tools with Desktop development with C++ and Windows SDK.
exit /b 1
