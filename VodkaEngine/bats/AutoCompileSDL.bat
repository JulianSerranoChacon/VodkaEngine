@echo off
setlocal enabledelayedexpansion

::Configuraciones de compilación
set CONFIG=Release
set PLATFORM=x64

:: Si queremos hacer esto super seguro, se puede comprobar si Visual Studio 2022 está instalado
set MSBUILD_PATH=MSBuild
set BAT_DIR=%~dp0
set DEST_DIR="%BAT_DIR%\..\Dependencies\SDL\out\%PLATFORM%\%CONFIG%"
set PROJECT_PATH="%BAT_DIR%\..\Dependencies\SDL\VisualC\SDL\SDL.vcxproj"

set LIB_DEST="%BAT_DIR%\..\lib\SDL\"

set BIN_DEST="%BAT_DIR%\..\build\"

if not "%~1"=="" set CONFIG=%~1
if not "%~2"=="" set PLATFORM=%~2

echo Comenzando a compilar SDL...

:: Dejamos aquí las dos opciones para decidir si queremos más o menos información en la compilación
:: %MSBUILD_PATH% /v:q -p:Configuration=%CONFIG% -p:Platform=%PLATFORM% -p:OutDir="%DEST_DIR%" "%PROJECT_PATH%" 
%MSBUILD_PATH% -p:Configuration=%CONFIG% -p:Platform=%PLATFORM% -p:OutDir=%DEST_DIR% %PROJECT_PATH%
if %ERRORLEVEL% NEQ 0 (
    echo Error: La compilación de SDL falló.
    echo Num Error: %ERRORLEVEL%
    exit /b 1
) else (
    echo SDL compilado!!

    mkdir %LIB_DEST%
    
    MOVE /Y %DEST_DIR%\*.dll %BIN_DEST%
    MOVE /Y %DEST_DIR%\*.lib %LIB_DEST%
    MOVE /Y %DEST_DIR%\*.pdb %BIN_DEST%
    MOVE /Y %DEST_DIR%\*.exp %LIB_DEST%
)

endlocal
