@echo off

: Llamar a vswhere.exe para sacar la ubicacion de instalacion de Visual Studio 2022
for /f "usebackq tokens=*" %%i in (`"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set InstallDir=%%i

set VsDevCmd="%InstallDir%\Common7\Tools\VsDevCmd.bat"

for %%A in (%RUTA%) do set DISCO=%%~dA

start cmd /c "call %VsDevCmd% && AutoCompileLua.bat Debug x64"
start cmd /c "call %VsDevCmd% && AutoCompileSDL.bat Debug x64"
::start cmd /k "AutoCompileOgre.bat Debug x64"
::start cmd /c "call %VsDevCmd% && AutoCompilePhysx.bat Debug x64"

pause