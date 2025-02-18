@echo off


:: IMPORTANTE: este script compila el motor ASUMIENDO que las dependencias ya estan compiladas, usar despues de haber compilado las dependencias con otro bat

:: Configuracion y plataforma
set CONFIG=Release
set PLATFORM=x64

::cambiar config y platform por los argumentos (se usara en un futuro con un script que compile todo)
if not "%1"=="" set CONFIG=%1
if not "%2"=="" set PLATFORM=%2

:: Obtener la ruta del script y usarla como base
set BASE_DIR=%~dp0

:: Ruta al archivo .vcxproj del proyecto principal (el resto de projectos se compilan automaticamente porque estan marcados como referencia)
set PROJECT_PATH=%BASE_DIR%..\projects\VDK_Main\VDK_Main.vcxproj

:: Buscar MSBuild en Visual Studio
set MSBUILD_PATH="%ProgramFiles%\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"

:: Compilar el proyecto usando la configuracion del .vcxproj
::IMPORTANTE SI SE USA UN .vcxproj, en lugar de un .sln, hay que indicar el SolutionDir para que genere bien las rutas que dependan de dicha macro
%MSBUILD_PATH% %PROJECT_PATH% /p:Configuration=%CONFIG% /p:Platform=%PLATFORM% /p:SolutionDIr=%BASE_DIR%..\ 

if %ERRORLEVEL% NEQ 0 (
    echo Error: La compilacion fallo.
    exit /b 1
)

echo Compilacion de Modulos completada con exito.

:: pausar la terminal para que no desaparezca, comentar/descomentar segun necesidad
:: pause
