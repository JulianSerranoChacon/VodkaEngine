@echo off

::Configuraciones de compilacion
set CONFIG=Release
set PLATFORM=x64

::Si queremos hacer esto super segure se puede comprobar si Visual studio 2022 está instalado
set MSBUILD_PATH= MSBuild
set DEST_DIR=%~dp0\..\Dependencies\SDL\out\%PLATFORM%\%CONFIG%\
set PROJECT_PATH=%~dp0\..\Dependencies\SDL\VisualC\SDL\SDL.vcxproj
set LIB_DEST=%~dp0\..\lib\SDL\
set BIN_DEST=%~dp0\..\build\

if not "%1"=="" set CONFIG=%1
if not "%2"=="" set PLATFORM=%2

echo comenzando a compliar SDL...

::Dejamos aqui las dos opciones para decidir si queremos tener mas o menos informacion en la compilacion
::%MSBUILD_PATH% /v:q -p:Configuration=%CONFIG% -p:Platform=%PLATFORM% -p:OutDir=%DEST_DIR% %PROJECT_PATH% 
%MSBUILD_PATH% -p:Configuration=%CONFIG% -p:Platform=%PLATFORM% -p:OutDir=%DEST_DIR% %PROJECT_PATH% 
if %ERRORLEVEL% NEQ 0 (
    echo Error: La compilacion de SDL fallo.
    echo Num Error: %ERRORLEVEL%
    exit /b 1
) else (
    echo SDL compilado!!

    mkdir %LIB_DEST%
    
    MOVE /Y %DEST_DIR%*.dll %BIN_DEST%
    MOVE /Y %DEST_DIR%*.lib %LIB_DEST%
    MOVE /Y %DEST_DIR%*.pdb %BIN_DEST%
    MOVE /Y %DEST_DIR%*.exp %LIB_DEST%
)