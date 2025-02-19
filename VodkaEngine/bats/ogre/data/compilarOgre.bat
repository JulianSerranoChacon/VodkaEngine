@echo off
setlocal

:: Descarga OGRE y lo pone en la carpeta dependencies\ogre\src
:: Luego crea la carpeta ogre\build donde se almacenará el ogre compilado

:: Tipo de configuracion Release o Debug y con un guión la configuracion
set CONFIGURATION="%1"
set PLATFORM=%2

:: Configurar paths
cd ../../../
set SOLUTION_DIR=%CD%
set BAT_DIR=%CD%\bats\ogre\data
set BIN_DIR=%CD%\build
set OGRE_DIR=%CD%\dependencies\ogre
set OGRE_SOURCE_DIR=%OGRE_DIR%\src
set OGRE_BUILD_DIR=%OGRE_DIR%\build\%PLATFORM%
cd %SOLUTION_DIR%\bats\ogre\data

:: Si no existe la configuracion
if not exist "%OGRE_BUILD_DIR%" (

    :: Si no hay carpeta de ogre
    if not exist "%OGRE_DIR%" (
        mkdir "%OGRE_DIR%"
    )

    :: Clonar OGRE si no esta
    if not exist "%OGRE_SOURCE_DIR%" (
        echo Descargando OGRE...
        git clone https://github.com/OGRECave/ogre.git "%OGRE_SOURCE_DIR%"
    )

    :: Crear carpeta de build
    mkdir "%OGRE_BUILD_DIR%"

    :: Poner el CMakePresets.json en el src
    copy "%BAT_DIR%\CMakePresets.json" "%OGRE_SOURCE_DIR%"
)

:: Ejecutar CMake
echo Ejecutando CMake...
cmake "%OGRE_SOURCE_DIR%" -B "%OGRE_BUILD_DIR%" --preset=%CONFIGURATION%-%PLATFORM%

:: Compilar OGRE
echo Compilando OGRE...
cmake --build "%OGRE_BUILD_DIR%" --config %CONFIGURATION% --target install

:: Copiar dlls al bin
echo Copiando dlls al bin...
set SUFFIX=""
if %1=="Debug" (
    set SUFFIX="_d"
)

copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\OgreMain%SUFFIX%.dll" "%BIN_DIR%"
copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\RenderSystem_GL3Plus%SUFFIX%.dll" "%BIN_DIR%"
copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\RenderSystem_Direct3D11%SUFFIX%.dll" "%BIN_DIR%"


:: Mostrar mensaje de inicio
echo ==============================================
echo Compilando OGRE en Windows
echo ==============================================


echo ==============================================
echo OGRE Compilado y Listo
echo ==============================================

pause

endlocal