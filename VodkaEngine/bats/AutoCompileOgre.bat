@echo off
setlocal

:: Tipo de configuracion Release o Debug y con un guión la configuracion

:: valores por defecto
if "%1"=="" ( 
    set CONFIGURATION=Debug
) else ( 
    set CONFIGURATION=%1
)

:: Configurar paths
set BAT_DIR=%~dp0
cd "%BAT_DIR%"
:: Para cambiar al disco en caso de estar en distinto disco
for %%A in (%~dp0) do set DISCO=%%~dA
call %DISCO%
cd ..
set BAT_DIR=%CD%
set BIN_DIR=%BAT_DIR%\build
set OGRE_DIR=%BAT_DIR%\Dependencies\ogre
set OGRE_SOURCE_DIR=%BAT_DIR%\Dependencies\ogre\src
set OGRE_BUILD_DIR=%BAT_DIR%\Dependencies\ogre\out\x64
cd "%BAT_DIR%"

echo ==============================================
echo Compilando OGRE
echo ==============================================

:: Si no existe la configuracion
if not exist "%OGRE_BUILD_DIR%" (
    :: Crear carpeta de build
    mkdir "%OGRE_BUILD_DIR%"
)

:: Ejecutar CMake
echo Ejecutando CMake...
set PRESET=%CONFIGURATION%-x64
echo cmake ""%OGRE_SOURCE_DIR%"" -B "%OGRE_BUILD_DIR%" --preset=%PRESET%
cmake "%OGRE_SOURCE_DIR%" -B "%OGRE_BUILD_DIR%" --preset=%PRESET%

:: Compilar OGRE
echo Compilando OGRE...
cmake --build "%OGRE_BUILD_DIR%" --config %CONFIGURATION% --target ALL_BUILD

:: Copiar dlls al bin
echo Copiando dlls al bin...

:: Ajustamos sufijo de release/debug
::set SUFFIX=
::if "%1"=="Debug" (
::    set SUFFIX=_d
::)

copy /Y "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\*.dll" "%BIN_DIR%"
copy /Y "%OGRE_BUILD_DIR%\bin\%CONFIGURATION%\*.pdb" "%BIN_DIR%"

echo "%OGRE_SOURCE_DIR%\Media\Main"
xcopy /E /I /Y "%OGRE_SOURCE_DIR%\Media\Main" "%BIN_DIR%\OgreMainAssets\"
xcopy /E /I /Y "%OGRE_SOURCE_DIR%\Media\RTShaderLib" "%BIN_DIR%\RTShaderLib\"

echo ==============================================
echo OGRE Compilado y Listo
echo ==============================================

endlocal