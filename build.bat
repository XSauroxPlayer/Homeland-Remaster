@echo off
rem Builds the game (build\x64\Release\Homeland.exe) and the start window
rem (build\launcher\x64\Release\Homeland Remaster.exe) with Visual Studio 2022.
setlocal
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do set "MSBUILD=%%i"
if not defined MSBUILD (echo MSBuild not found: install Visual Studio 2022 with C++ and MFC & exit /b 1)
"%MSBUILD%" "%~dp0Homeland Remaster.sln" -p:Configuration=Release -p:Platform=x64 -m -nologo -v:m || exit /b 1
echo Built build\x64\Release\Homeland.exe and "build\launcher\x64\Release\Homeland Remaster.exe"
