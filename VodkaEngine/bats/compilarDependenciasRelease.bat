@echo off

:: Limpiar log anterior
if exist compilacion_release.log del compilacion_release.log

echo Iniciando proceso de compilacion Release...
echo Iniciando proceso de compilacion Release... >> compilacion_release.log
echo %date% %time%
echo %date% %time% >> compilacion_release.log

set BUILD_DIR=%~dp0\..\build
set LIB_DIR=%~dp0\..\lib

if not exist "%BUILD_DIR%" (
    echo Creando directorio build: %BUILD_DIR%
    echo Creando directorio build: %BUILD_DIR% >> compilacion_release.log
    mkdir "%BUILD_DIR%"
)

if not exist "%LIB_DIR%" (
    echo Creando directorio lib: %LIB_DIR%
    echo Creando directorio lib: %LIB_DIR% >> compilacion_release.log
    mkdir "%LIB_DIR%"
)

:: Llamar a todos los .bat con redirección de salida
echo Ejecutando AutoCompileLua.bat...
echo Ejecutando AutoCompileLua.bat... >> compilacion_release.log
call AutoCompileLua.bat Release x64 >> compilacion_release.log 2>&1

echo Ejecutando AutoCompileSDL.bat...
echo Ejecutando AutoCompileSDL.bat... >> compilacion_release.log
call AutoCompileSDL.bat Release x64 >> compilacion_release.log 2>&1

echo Ejecutando AutoCompileOgre.bat...
echo Ejecutando AutoCompileOgre.bat... >> compilacion_release.log
call AutoCompileOgre.bat Release x64 >> compilacion_release.log 2>&1

echo Ejecutando AutoCompilePhysx.bat...
echo Ejecutando AutoCompilePhysx.bat... >> compilacion_release.log
call AutoCompilePhysx.bat Release >> compilacion_release.log 2>&1

echo Ejecutando AutoCompileSonido.bat...
echo Ejecutando AutoCompileSonido.bat... >> compilacion_release.log
call AutoCompileSonido.bat Release x64 >> compilacion_release.log 2>&1

echo fin de la compilacion de dependencias Release
echo fin de la compilacion de dependencias Release >> compilacion_release.log
echo %date% %time%
echo %date% %time% >> compilacion_release.log

echo Proceso de compilacion Release completado. Revisa compilacion_release.log para ver los detalles.
echo Proceso de compilacion Release completado. Revisa compilacion_release.log para ver los detalles. >> compilacion_release.log