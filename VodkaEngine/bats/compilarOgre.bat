@echo off
setlocal

:: Configurar variables
set CONFIGURATION = "Release"
set PLATFORM = "x64"
set VS_VERSION="Visual Studio 17 2022"

cd ..
set SOLUTION_DIR = %CD%
set OGRE_SOURCE_DIR=%CD%\dependencies\ogre\src
set OGRE_BUILD_DIR=%CD%\dependencies\ogre\build
set OGRE_INSTALL_DIR=%CD%\install

:: Mostrar mensaje de inicio
echo ==============================================
echo Compilando OGRE en Windows con version %VS_VERSION%
echo ==============================================

:: Clonar OGRE si no existe
if not exist "%OGRE_SOURCE_DIR%" (
    echo Codigo source de OGRE no detectado, clonando OGRE...
    cd %OGRE_SOURCE_DIR%
    git clone https://github.com/OGRECave/ogre.git
)

:: Crear carpeta de build si no existe
if not exist "%OGRE_BUILD_DIR%" mkdir "%OGRE_BUILD_DIR%"
cd "%OGRE_BUILD_DIR%"

:: Ejecutar CMake
echo Ejecutando CMake...
cmake %OGRE_BUILD_DIR% -G %VS_VERSION% -A %PLATFORM% -DCMAKE_BUILD_TYPE=%CONFIGURATION%

:: Compilar OGRE
echo Compilando OGRE...
cmake --build . --config %CONFIGURATION%

:: Instalar OGRE en build
echo Instalando OGRE...
cmake --install . --prefix "%OGRE_INSTALL_DIR%"

echo ==============================================
echo OGRE Compilado y Listo en "%OGRE_INSTALL_DIR%"
echo ==============================================

pause

endlocal