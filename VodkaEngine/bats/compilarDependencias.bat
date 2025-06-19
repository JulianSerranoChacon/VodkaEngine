@echo off

if "%1"=="" ( 
    set CONFIGURATION=Debug
) else ( 
    set CONFIGURATION=%1
)

set LOG_FILE_NAME=compilacion_%CONFIGURATION%.log

:: Limpiar log anterior
if exist %LOG_FILE_NAME% del %LOG_FILE_NAME%

echo Iniciando proceso de compilacion...
echo Iniciando proceso de compilacion... >> %LOG_FILE_NAME%
echo %date% %time%
echo %date% %time% >> %LOG_FILE_NAME%

set BUILD_DIR=%~dp0\..\build
set LIB_DIR=%~dp0\..\lib

if not exist "%BUILD_DIR%" (
    echo Creando directorio build: %BUILD_DIR%
    echo Creando directorio build: %BUILD_DIR% >> %LOG_FILE_NAME%
    mkdir "%BUILD_DIR%"
)

if not exist "%LIB_DIR%" (
    echo Creando directorio lib: %LIB_DIR%
    echo Creando directorio lib: %LIB_DIR% >> %LOG_FILE_NAME%
    mkdir "%LIB_DIR%"
)

:: Llamar a todos los .bat con redirección de salida
echo Ejecutando AutoCompileLua.bat...
echo Ejecutando AutoCompileLua.bat... >> %LOG_FILE_NAME%
call AutoCompileLua.bat %CONFIGURATION% x64 >> %LOG_FILE_NAME% 2>&1

echo Ejecutando AutoCompileSDL.bat...
echo Ejecutando AutoCompileSDL.bat... >> %LOG_FILE_NAME%
call AutoCompileSDL.bat %CONFIGURATION% x64 >> %LOG_FILE_NAME% 2>&1

echo Ejecutando AutoCompileOgre.bat...
echo Ejecutando AutoCompileOgre.bat... >> %LOG_FILE_NAME%
call AutoCompileOgre.bat %CONFIGURATION% x64 >> %LOG_FILE_NAME% 2>&1

echo Ejecutando AutoCompilePhysx.bat...
echo Ejecutando AutoCompilePhysx.bat... >> %LOG_FILE_NAME%
call AutoCompilePhysx.bat %CONFIGURATION% >> %LOG_FILE_NAME% 2>&1

echo Ejecutando AutoCompileSonido.bat...
echo Ejecutando AutoCompileSonido.bat... >> %LOG_FILE_NAME%
call AutoCompileSonido.bat %CONFIGURATION% x64 >> %LOG_FILE_NAME% 2>&1

echo fin de la compilacion de dependencias
echo fin de la compilacion de dependencias >> %LOG_FILE_NAME%
echo %date% %time%
echo %date% %time% >> %LOG_FILE_NAME%

echo Proceso de compilacion completado. Revisa %LOG_FILE_NAME% para ver los detalles.
echo Proceso de compilacion completado. Revisa %LOG_FILE_NAME% para ver los detalles. >> %LOG_FILE_NAME%