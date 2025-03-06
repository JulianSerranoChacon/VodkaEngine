@echo off
setlocal

:: Copia el .user que hace que el working Dir de el VDK_MAIN sea en build y no en projects/VDK_Main
set CONFIG=%~dp0\data\changeWorkingDir.txt
set DEST_CONFIG=%~dp0\..\projects\VDK_Main\VDK_Main.vcxproj.user

if not exist "%DEST_CONFIG%" (
    type nul > "%DEST_CONFIG%"
)

copy /y "%CONFIG%" "%DEST_CONFIG%"

endlocal