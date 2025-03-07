@echo off

:: Configuracion y plataforma
set CONFIG=Release
set PLATFORM=x64

::cambiar config y platform por los argumentos (se usara en un futuro con un script que compile todo)
if not "%1"=="" set CONFIG=%1
if not "%2"=="" set PLATFORM=%2

:: Obtener la ruta del script y usarla como base
set BASE_DIR=%~dp0

::Nos movemos a la carpeta donde se encuentra el cmake del propio modulo
set LUA_CMAKE_DIR=%BASE_DIR%\..\dependencies\lua

::Ruta donde se genera la build de lua
set LUA_BUILD_PATH=%BASE_DIR%\..\dependencies\lua\build\%PLATFORM%

::Ejecutamos el archivo cmake que nos creara la solucion de nuestro modulo
cmake -S "%LUA_CMAKE_DIR%" -B "%LUA_BUILD_PATH%" -G "Visual Studio 17 2022" -A %PLATFORM%

:: Ruta al archivo .vcxproj del proyecto principal (el resto de projectos se compilan automaticamente porque estan marcados como referencia)
set PROJECT_PATH=%BASE_DIR%..\dependencies\lua\build\%PLATFORM%\ALL_BUILD.vcxproj

:: Buscar MSBuild en Visual Studio
set MSBUILD_PATH=MSBuild

:: Compilar el proyecto usando la configuracion del .vcxproj
::IMPORTANTE SI SE USA UN .vcxproj, en lugar de un .sln, hay que indicar el SolutionDir para que genere bien las rutas que dependan de dicha macro
::IMPORTANTE, Todas las rutas son absolutas
%MSBUILD_PATH% "%PROJECT_PATH%" /p:Configuration=%CONFIG% /p:Platform=%PLATFORM% /p:SolutionDir="%LUA_BUILD_PATH%"

if %ERRORLEVEL% NEQ 0 (
    echo Error: La compilacion fallo.
    exit /b 1
)

echo Compilacion de Modulos completada con exito.

:: pausar la terminal para que no desaparezca, comentar/descomentar segun necesidad
:: pause


