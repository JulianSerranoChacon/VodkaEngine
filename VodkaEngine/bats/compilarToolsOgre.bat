@echo off
setlocal

if exist "C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe" (
    for /f "usebackq tokens=*" %%i in (`"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set InstallDir=%%i
) else (
    echo "Error: vswhere.exe not found."
    exit /b 1
)

:: La ubicacion de la developer cmd de visual studio
set VsDevCmd="%InstallDir%\Common7\Tools\VsDevCmd.bat"
:: Llamar a developer build winddow
call %VsDevCmd%

:: Configurar paths
set BAT_DIR=%~dp0
set BIN_DIR=%BAT_DIR%\..\Dependencies\ogre\out\x64\bin\tools
set OGRE_SOURCE_DIR=%BAT_DIR%\..\Dependencies\ogre\src
set OGRE_BUILD_DIR=%BAT_DIR%\..\Dependencies\ogre\temp_out

echo ==============================================
echo Compilando OGRE tools
echo ==============================================

if not exist "%OGRE_BUILD_DIR%" (
    :: Crear carpeta de build
    mkdir "%OGRE_BUILD_DIR%"
)

if not exist "%BIN_DIR%" (
    mkdir "%BIN_DIR%"
)

:: Ejecutar CMake
echo Ejecutando CMake...
set PRESET=Build-Tools
echo cmake "%OGRE_SOURCE_DIR%" -B "%OGRE_BUILD_DIR%" --preset=%PRESET%
cmake "%OGRE_SOURCE_DIR%" -B "%OGRE_BUILD_DIR%" --preset=%PRESET%

:: Compilar OGRE
echo Compilando OGRE...
cmake --build "%OGRE_BUILD_DIR%" --config Release --target ALL_BUILD

:: Copiar exe al bin y quitar carpeta temporal
echo Sacando .exe necesarios... 

copy /Y "%OGRE_BUILD_DIR%\bin\release\*.exe" "%BIN_DIR%"
copy /Y "%OGRE_BUILD_DIR%\bin\release\OgreMain.dll" "%BIN_DIR%"

:: Quitamos carpeta build temporal
rmdir /s /q "%OGRE_BUILD_DIR%"

endlocal