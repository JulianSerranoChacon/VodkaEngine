@echo off
setlocal

:: valores por defecto de la configuracion
if "%1"=="" ( 
    set CONFIGURATION=Debug
) else ( 
    set CONFIGURATION=%1
)

if "%2"=="" (
    set PLATFORM=x64
) else (
    set PLATFORM=%2
)

:: Variables de paths
set BAT_DIR=%~dp0
set SRC_DIR=%BAT_DIR%\..\Dependencies\cegui\src
set BUILD_DIR=%BAT_DIR%\..\Dependencies\cegui\build
set DEPENDENCIES_SRC_DIR=%BAT_DIR%\..\Dependencies\cegui\cegui-dependencies-src
set DEPENDENCIES_BUILD_DIR=%BAT_DIR%\..\Dependencies\cegui\cegui-dependencies-build\

if not exist "%BUILD_DIR%" (
    mkdir "%BUILD_DIR%"
)

if not exist "%DEPENDENCIES_BUILD_DIR%" (
    mkdir "%DEPENDENCIES_BUILD_DIR%"
)

:: COMPILAR DEPENDENCIAS
:: Crear solución de las dependencias
echo Compilando dependencias de cegui...

cmake "%DEPENDENCIES_SRC_DIR%" -B "%DEPENDENCIES_BUILD_DIR%"

:: Generar las dependencias
cmake --build "%DEPENDENCIES_BUILD_DIR%\" --config Debug
cmake --build "%DEPENDENCIES_BUILD_DIR%\" --config Release

:: mover dependencias a build
xcopy "%DEPENDENCIES_BUILD_DIR%\dependencies\*" "%SRC_DIR%\dependencies" /E /I /Y

:: COMPILAR CEGUI
echo Compilando cegui...

:: Crear solución de cegui
cmake "%SRC_DIR%" -B "%BUILD_DIR%"

:: Compilar
cmake --build "%BUILD_DIR%\\" --config %CONFIGURATION% --target install

:: mover dll y libs
set DIR_DLL=%BAT_DIR%\..\build
set DIR_LIB=%BAT_DIR%\..\lib\cegui

if not exist "%DIR_LIB%" (
    mkdir "%DIR_LIB%"
)

copy /Y "%BUILD_DIR%\bin\*.dll" "%DIR_DLL%"
copy /Y "%BUILD_DIR%\bin\*.pdb" "%DIR_LIB%"

echo Compilado cegui

endlocal