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
set LUA_CMAKE_DIR=..\dependencies\lua

::Ejecutamos el archivo cmake que nos creara la solucion de nuestro modulo
cmake -S %LUA_CMAKE_DIR% -B %LUA_CMAKE_DIR%\build\%PLATFORM% -G "Visual Studio 17 2022" -A %PLATFORM%



