@echo off

:: Limpiar log anterior
if exist compilacion_debug.log del compilacion_debug.log

echo Iniciando proceso de compilacion...
echo Iniciando proceso de compilacion... >> compilacion_debug.log
echo %date% %time%
echo %date% %time% >> compilacion_debug.log

set BUILD_DIR=%~dp0\..\build
set LIB_DIR=%~dp0\..\lib

if not exist "%BUILD_DIR%" (
    echo Creando directorio build: %BUILD_DIR%
    echo Creando directorio build: %BUILD_DIR% >> compilacion_debug.log
    mkdir "%BUILD_DIR%"
)

if not exist "%LIB_DIR%" (
    echo Creando directorio lib: %LIB_DIR%
    echo Creando directorio lib: %LIB_DIR% >> compilacion_debug.log
    mkdir "%LIB_DIR%"
)

:: Llamar a todos los .bat
echo Ejecutando AutoCompileLua.bat...
echo Ejecutando AutoCompileLua.bat... >> compilacion_debug.log
call AutoCompileLua.bat Debug x64

echo Ejecutando AutoCompileSDL.bat...
echo Ejecutando AutoCompileSDL.bat... >> compilacion_debug.log
call AutoCompileSDL.bat Debug x64

echo Ejecutando AutoCompileOgre.bat...
echo Ejecutando AutoCompileOgre.bat... >> compilacion_debug.log
call AutoCompileOgre.bat Debug x64

echo Ejecutando AutoCompilePhysx.bat...
echo Ejecutando AutoCompilePhysx.bat... >> compilacion_debug.log
call AutoCompilePhysx.bat Debug
@echo off

:: Limpiar log anterior
if exist compilacion_debug.log del compilacion_debug.log

echo Iniciando proceso de compilacion...
echo Iniciando proceso de compilacion... >> compilacion_debug.log
echo %date% %time%
echo %date% %time% >> compilacion_debug.log

set BUILD_DIR=%~dp0\..\build
set LIB_DIR=%~dp0\..\lib

if not exist "%BUILD_DIR%" (
    echo Creando directorio build: %BUILD_DIR%
    echo Creando directorio build: %BUILD_DIR% >> compilacion_debug.log
    mkdir "%BUILD_DIR%"
)

if not exist "%LIB_DIR%" (
    echo Creando directorio lib: %LIB_DIR%
    echo Creando directorio lib: %LIB_DIR% >> compilacion_debug.log
    mkdir "%LIB_DIR%"
)

:: Llamar a todos los .bat con redirección de salida
echo Ejecutando AutoCompileLua.bat...
echo Ejecutando AutoCompileLua.bat... >> compilacion_debug.log
call AutoCompileLua.bat Debug x64 >> compilacion_debug.log 2>&1

echo Ejecutando AutoCompileSDL.bat...
echo Ejecutando AutoCompileSDL.bat... >> compilacion_debug.log
call AutoCompileSDL.bat Debug x64 >> compilacion_debug.log 2>&1

echo Ejecutando AutoCompileOgre.bat...
echo Ejecutando AutoCompileOgre.bat... >> compilacion_debug.log
call AutoCompileOgre.bat Debug x64 >> compilacion_debug.log 2>&1

echo Ejecutando AutoCompilePhysx.bat...
echo Ejecutando AutoCompilePhysx.bat... >> compilacion_debug.log
call AutoCompilePhysx.bat Debug >> compilacion_debug.log 2>&1

echo Ejecutando AutoCompileSonido.bat...
echo Ejecutando AutoCompileSonido.bat... >> compilacion_debug.log
call AutoCompileSonido.bat Debug x64 >> compilacion_debug.log 2>&1

echo fin de la compilacion de dependencias
echo fin de la compilacion de dependencias >> compilacion_debug.log
echo %date% %time%
echo %date% %time% >> compilacion_debug.log

:: Crear el archivo marcador
type NUL > DebugCompiled.txt

echo Proceso de compilacion completado. Revisa compilacion_debug.log para ver los detalles.
echo Proceso de compilacion completado. Revisa compilacion_debug.log para ver los detalles. >> compilacion_debug.log
echo Ejecutando AutoCompileSonido.bat...
echo Ejecutando AutoCompileSonido.bat... >> compilacion_debug.log
call AutoCompileSonido.bat Debug x64

echo fin de la compilacion de dependencias
echo fin de la compilacion de dependencias >> compilacion_debug.log
echo %date% %time%
echo %date% %time% >> compilacion_debug.log

echo Proceso de compilacion completado. Revisa compilacion.log para ver los detalles.
echo Proceso de compilacion completado. Revisa compilacion.log para ver los detalles. >> compilacion_debug.log