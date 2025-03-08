:: Reset errorlevel status so we are not inheriting this state from the calling process:
:: @call :CLEAN_EXIT
@echo off
setlocal enabledelayedexpansion

::Configuraciones de compilación
if "%1"=="" ( 
    set CONFIGURATION=Debug
) else ( 
    set CONFIGURATION=%1
)

:: setear el directorio de descarga de packman
set PM_PACKAGES_ROOT= %BAT_DIR%\..\..\dependencies\packman-repo

:: crear la solución
call "%~dp0\..\Dependencies\physx\generate_projects.bat"


::COMPILADO DE LOS DIFERENTES PROYECTOS DE PHYSX
::configuracion del proyecto
set MSBUILD_PATH=MSBuild
set BAT_DIR=%~dp0

::directorio de salida de la compilacion (es el por defecto de los proyectos de physx, no se puede especificar en cada proyecto porque se vuelven locos buscando libs en un directorio que no se han generado al existir dependencias en unos proyectos de otros, como Physx y los de LowLevel)
::(basicamente si por ejemplo la compilacion de low level tiene su salida en un directorio "physx\out", al intentar compilar physx el enlazado fallara porque lowlevel.lib no esta en "bin\configuracion"(el path por defecto de salida), y no consigo cambiar el path de busqueda para la entrada, solo el de salida)
::se usa despues de la compilacion para saber donde buscar los ficheros resultantes para moverlos
set BIN_DIR=%~dp0\..\Dependencies\physx\bin\win.x86_64.vc143.md\%CONFIGURATION%

::path al que mover las libs
set LIB_DEST=%BAT_DIR%\..\lib\physx
::path al que mover las dlls
set BIN_DEST=%BAT_DIR%\..\build

::path al directorio con todos los proyectos
set PROJECTS_PATH=%BAT_DIR%\..\Dependencies\physx\compiler\vc17win64\sdk_source_bin


echo "HELLO COTTO %PROJECTS_PATH%\PhysX.vcxproj"
::compilar los proyectos
%MSBUILD_PATH% "%PROJECTS_PATH%\PhysX.vcxproj" /p:Configuration=%CONFIGURATION% /p:Platform=x64 
%MSBUILD_PATH% "%PROJECTS_PATH%\PhysXExtensions.vcxproj" /p:Configuration=%CONFIGURATION% /p:Platform=x64

::cada mochuelo a su olivo

if not exist "%LIB_DEST%" (
  mkdir "%LIB_DEST%"
)

copy /Y "%BIN_DIR%\*.dll" "%BIN_DEST%"
copy /Y "%BIN_DIR%\*.lib" "%LIB_DEST%"
copy /Y "%BIN_DIR%\*.pdb" "%BIN_DEST%"
copy /Y "%BIN_DIR%\*.exp" "%LIB_DEST%"

endlocal