
set SON_DESTINO=%~dp0\..\build

if "%2"=="" (
    set CONFIG=x64
) else (
    set CONFIG=%2
)

set SON_ORIGEN=%~dp0\..\dependencies\FMOD\fmod_core\lib\%CONFIG%

:: Se necesita tanto para Debug como para Release
copy /Y "%SON_ORIGEN%\fmod.dll" "%SON_DESTINO%"
copy /Y "%SON_ORIGEN%\fmod_vc.lib" "%SON_DESTINO%"

:: Si estamos en Debug, copiar el resto
if "%1"=="Debug" (
    copy /Y "%SON_ORIGEN%\fmodL.dll" "%SON_DESTINO%"
    copy /Y "%SON_ORIGEN%\fmodL_vc.lib" "%SON_DESTINO%"
)

