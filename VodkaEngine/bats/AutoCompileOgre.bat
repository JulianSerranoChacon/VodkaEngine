@echo off
setlocal EnableDelayedExpansion

:: Descarga OGRE y lo pone en la carpeta dependencies\ogre\src
:: Luego crea la carpeta ogre\build donde se almacenará el ogre compilado

:: Tipo de configuracion Release o Debug y con un guión la configuracion
set CONFIGURATION=%1
set PLATFORM=%2

:: Configurar paths
set BAT_DIR=%~dp0
set BIN_DIR=!BAT_DIR!..\build\
set OGRE_DIR=!BAT_DIR!..\Dependencies\ogre\
set OGRE_SOURCE_DIR=!BAT_DIR!..\Dependencies\ogre\src\
set OGRE_BUILD_DIR=!BAT_DIR!..\Dependencies\ogre\out\%PLATFORM%\
echo hola !BAT_DIR!


:: Si no existe la configuracion
if not exist "%OGRE_BUILD_DIR%" (
    :: Crear carpeta de build
    mkdir "%OGRE_BUILD_DIR%"
)



:: Ejecutar CMake
echo Ejecutando CMake...
cmake "!OGRE_SOURCE_DIR!" -B "!OGRE_BUILD_DIR!" --preset=!CONFIGURATION!-!PLATFORM!

:: Compilar OGRE
echo Compilando OGRE...
::cmake --build "%OGRE_BUILD_DIR%" --config %CONFIGURATION% --target install

:: Copiar dlls al bin
echo Copiando dlls al bin...
set SUFFIX=""
if %1=="Debug" (
    set SUFFIX="_d"
)

copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\OgreMain%SUFFIX%.dll" "%BIN_DIR%"
copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\RenderSystem_GL3Plus%SUFFIX%.dll" "%BIN_DIR%"
copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\RenderSystem_Direct3D11%SUFFIX%.dll" "%BIN_DIR%"
copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\OgreRTShaderSystem%SUFFIX%.dll" "%BIN_DIR%"
copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\Codec_STBI%SUFFIX%.dll" "%BIN_DIR%"
copy "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\Plugin_OctreeSceneManager%SUFFIX%.dll" "%BIN_DIR%"


:: Mostrar mensaje de inicio
echo ==============================================
echo Compilando OGRE en Windows
echo ==============================================


echo ==============================================
echo OGRE Compilado y Listo
echo ==============================================


pause
endlocal