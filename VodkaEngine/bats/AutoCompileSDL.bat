@echo off
setlocal enabledelayedexpansion

::Configuraciones de compilación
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

:: Si queremos hacer esto super seguro, se puede comprobar si Visual Studio 2022 está instalado
set MSBUILD_PATH=MSBuild
set BAT_DIR=%~dp0
set SDL_DIR=%BAT_DIR%\..\Dependencies\SDL
set SOLUTION_DIR=%BAT_DIR%\..\Dependencies\SDL\VisualC\SDL\SDL.vcxproj
set BUILD_DIR=%BAT_DIR%\..\Dependencies\SDL\out\%PLATFORM%\%CONFIGURATION%
set LIB_DEST=%BAT_DIR%\..\lib\SDL\
set BIN_DEST=%BAT_DIR%\..\build\

:: cmake del proyecto
if not exist "%BUILD_DIR%" (
    mkdir "%BUILD_DIR%"
)

echo Comenzando a compilar SDL...

:: Dejamos aquí las dos opciones para decidir si queremos más o menos información en la compilación
:: %MSBUILD_PATH% /v:q -p:Configuration=%CONFIG% -p:Platform=%PLATFORM% -p:OutDir="%DEST_DIR%" "%PROJECT_PATH%" 
%MSBUILD_PATH% "%SOLUTION_DIR%" -p:Configuration=%CONFIGURATION% -p:Platform=%PLATFORM% -p:OutDir="%BUILD_DIR%"


if %ERRORLEVEL% NEQ 0 (
    echo Error: La compilacion de SDL ha fallado.
    echo Num Error: %ERRORLEVEL%
    exit /b 1
) else (
    echo SDL compilado!!

    if not exist "%LIB_DEST%" (
        mkdir "%LIB_DEST%"
    )

    copy /Y "%BUILD_DIR%\*.dll" "%BIN_DEST%"
    copy /Y "%BUILD_DIR%\*.lib" "%LIB_DEST%"
    copy /Y "%BUILD_DIR%\*.pdb" "%BIN_DEST%"
    copy /Y "%BUILD_DIR%\*.exp" "%LIB_DEST%"
)

pause   

endlocal
