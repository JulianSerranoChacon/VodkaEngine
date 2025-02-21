@echo off

set "PHYSX_ROOT_DIR=%~dp0"

REM set "PHYSX_ROOT_DIR=%PHYSX_ROOT_DIR:\=/%"

REM Inicializar el entorno de Visual Studio
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Ruta al proyecto o solución
set "PROJECT_PATH=%PHYSX_ROOT_DIR%compiler\vc17win64\sdk_source_bin\PhysX.vcxproj"

REM Compilar un proyecto específico dentro de la solución
msbuild "%PROJECT_PATH%" /p:Configuration=Debug /p:Platform=x64

REM "-m" junto al x64 de la plataforma es para compilacion en paralelo, por si alguien lo tiene encuenta

pause

