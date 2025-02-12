@echo off

set DEST_DIR=%~dp0\build\
set PROJECT_PATH=.\SDL\VisualC\SDL\SDL.vcxproj

echo comenzando a compliar SDL...
MSBuild /v:q -p:Configuration=Release -p:Platform=x64 -p:OutDir=%DEST_DIR% %PROJECT_PATH%
echo SDL compilado!!