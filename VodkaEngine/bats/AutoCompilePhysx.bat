:: Reset errorlevel status so we are not inheriting this state from the calling process:
:: @call :CLEAN_EXIT
@echo off
setlocal enabledelayedexpansion

if "%1"=="" ( 
    set CONFIGURATION=Debug
) else ( 
    set CONFIGURATION=%1
)
:: setear el directorio de descarga de packman
set "PM_PACKAGES_ROOT=%~dp0..\dependencies\packman-repo\"
set "PHYSX_ROOT_DIR=%~dp0..\Dependencies\physx\"
:: Convert backslashes to forward slashes
set "PHYSX_ROOT_DIR=%PHYSX_ROOT_DIR:\=/%"
set PACKMAN_CMD="%PHYSX_ROOT_DIR%buildtools\packman\packman"
:: Initialize Packman (Needed to get PM_PYTHON)
call %PACKMAN_CMD% init
if errorlevel 1 @exit /b %errorlevel%
call %PM_PYTHON% %PHYSX_ROOT_DIR%buildtools/cmake_generate_projects.py 
:: Run packman to ensure dependencies are present and run cmake generation script afterwards
echo Running packman in preparation for cmake ...

call %PACKMAN_CMD% pull "%PHYSX_ROOT_DIR%dependencies.xml" --platform
:: setear el directorio de descarga de packman
set PM_PACKAGES_ROOT= %BAT_DIR%\..\..\dependencies\packman-repo

for /f "usebackq tokens=*" %%i in (`"%PM_vswhere_PATH%\VsWhere.exe  -version [16.0,17.0) -latest -property installationPath"`) do (
  set "Install2019Dir=%%i"
	set "VS160PATH=%%i"
  @REM Setting VS160COMNTOOLS: This is mainly needed for building for Switch
  @REM Reason: When both MS build tools and Visual Studio are installed together in the same system
  @REM Cmake will use msbuild to generate the project instead of Visual Studio. Which make Cmake fail
  @REM When generating the project for Switch. However, if an environment variable of the form VS##0COMNTOOLS,
  @REM where ## the Visual Studio major version number, is set and points to the Common7/Tools directory within
  @REM one of the VS instances, that instance will be used. see: https://cmake.org/cmake/help/latest/variable/CMAKE_GENERATOR_INSTANCE.html
  set "VS160COMNTOOLS=%%i\Common7\Tools\"
)

for /f "usebackq tokens=*" %%i in (`"%PM_vswhere_PATH%\VsWhere.exe  -version [17.0,18.0) -latest -property installationPath"`) do (
	set "Install2022Dir=%%i"
	set "VS170PATH=%%i"
  set "VS170COMNTOOLS=%%i\Common7\Tools\"
)

if exist "%Install2017Dir%\VC\Auxiliary\Build\Microsoft.VCToolsVersion.default.txt" (
  pushd "%Install2017Dir%\VC\Auxiliary\Build\"
  set /p Version=<Microsoft.VCToolsVersion.default.txt
  for /f "delims=" %%x in (Microsoft.VCToolsVersion.default.txt) do (
    if not "%%x"=="" (
      rem Example hardcodes x64 as the host and target architecture, but you could parse it from arguments
      set "VS150CLPATH=%Install2017Dir%\VC\Tools\MSVC\%%x\bin\HostX64\x64\cl.exe"
    )
  )
  popd
)

if exist "%Install2019Dir%\VC\Auxiliary\Build\Microsoft.VCToolsVersion.default.txt" (
  pushd "%Install2019Dir%\VC\Auxiliary\Build\"
  set /p Version=<Microsoft.VCToolsVersion.default.txt
  for /f "delims=" %%x in (Microsoft.VCToolsVersion.default.txt) do (
    if not "%%x"=="" (
      rem Example hardcodes x64 as the host and target architecture, but you could parse it from arguments
      set "VS160CLPATH=%Install2019Dir%\VC\Tools\MSVC\%%x\bin\HostX64\x64\cl.exe"
    )
  )
  popd
)

if exist "%Install2022Dir%\VC\Auxiliary\Build\Microsoft.VCToolsVersion.default.txt" (
  pushd "%Install2022Dir%\VC\Auxiliary\Build\"
  set /p Version=<Microsoft.VCToolsVersion.default.txt
  for /f "delims=" %%x in (Microsoft.VCToolsVersion.default.txt) do (
      if not "%%x"=="" (
      rem Example hardcodes x64 as the host and target architecture, but you could parse it from arguments
      set "VS170CLPATH=%Install2022Dir%\VC\Tools\MSVC\%%x\bin\HostX64\x64\cl.exe"
    )
  )
  popd
)

::COMPILADO DE LOS DIFERENTES PROYECTOS DE PHYSX

::configuracion del proyecto
set MSBUILD_PATH=MSBuild

set BAT_DIR=%~dp0

::directorio de salida de la compilacion (es el por defecto de los proyectos de physx, no se puede especificar en cada proyecto porque se vuelven locos buscando libs en un directorio que no se han generado al existir dependencias en unos proyectos de otros, como Physx y los de LowLevel)
::(basicamente si por ejemplo la compilacion de low level tiene su salida en un directorio "physx\out", al intentar compilar physx el enlazado fallara porque lowlevel.lib no esta en "bin\configuracion"(el path por defecto de salida), y no consigo cambiar el path de busqueda para la entrada, solo el de salida)
::se usa despues de la compilacion para saber donde buscar los ficheros resultantes para moverlos
set BIN_DIR=%BAT_DIR%\..\Dependencies\physx\bin\win.x86_64.vc143.md\%CONFIGURATION%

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