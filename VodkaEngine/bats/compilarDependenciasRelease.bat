@echo off

: Llamar a vswhere.exe para sacar la ubicacion de instalacion de Visual Studio 2022
if exist "C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe" (
    for /f "usebackq tokens=*" %%i in (`"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set InstallDir=%%i
) else (
    echo "Error: vswhere.exe not found."
    exit /b 1
)

set BUILD_DIR=%~dp0\..\build
set LIB_DIR=%~dp0\..\lib

if not exist "%BUILD_DIR%" (
    mkdir "%BUILD_DIR%"
)

if not exist "%LIB_DIR%" (
    mkdir "%LIB_DIR%"
)

:: La ubicacion de la developer cmd de visual studio
set VsDevCmd="%InstallDir%\Common7\Tools\VsDevCmd.bat"

:: (en caso de no encontrarla deberiamos saltar un error diciendo que ejecutes el .bat con ventana developer)
:: y cuando detecte que se ejecuta desde developer funcione pero eso lo añadiremos en un futuro

:: Llamamos a todos los .bat
(
start cmd /c "call %VsDevCmd% && AutoCompileLua.bat Release x64"
start cmd /c "call %VsDevCmd% && AutoCompileSDL.bat Release x64"
start cmd /c "call %VsDevCmd% && AutoCompileOgre.bat Release x64"
start cmd /c "call %VsDevCmd% && call AutoCompilePhysx.bat Release"
start cmd /c "call %VsDevCmd% && call AutoCompileSonido.bat Release x64"
) | set /P "="

echo fin de la compilacion de dependencias

type NUL > ReleaseCompiled.txt
