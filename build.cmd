@echo off
setlocal
cd /d "%~dp0"
if "%VSCMD_VER%"=="" (
 for /f "tokens=*" %%p in ('"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do call "%%p\VC\Auxiliary\Build\vcvars64.bat" >nul
)
set OUT=..\Terra Antiqua Desktop
if not "%~1"=="" set "OUT=%~1"
if not exist "%OUT%" mkdir "%OUT%"
if not exist build mkdir build
for %%e in (Sections PackPage) do (
 fxc /nologo /O3 /T cs_5_0 /E %%e /Vn %%e /Fh build\%%e.h src\channel_page.hlsl
 if errorlevel 1 exit /b 1
)
for %%e in (EarthVS SkyVS) do (
 fxc /nologo /O3 /T vs_5_0 /E %%e /Vn %%e /Fh build\%%e.h src\terrain.hlsl
 if errorlevel 1 exit /b 1
)
for %%e in (EarthPS SkyPS) do (
 fxc /nologo /O3 /T ps_5_0 /E %%e /Vn %%e /Fh build\%%e.h src\terrain.hlsl
 if errorlevel 1 exit /b 1
)
cl /nologo /std:c++20 /utf-8 /EHsc /permissive- /MT /O2 /W3 /DUNICODE /D_UNICODE /DNOMINMAX /Ibuild /Fobuild\atlas.obj src\atlas.cpp /Fe"%OUT%\Terra Antiqua.exe" /link /SUBSYSTEM:WINDOWS /INCREMENTAL:NO d3d11.lib dxgi.lib d2d1.lib dwrite.lib windowscodecs.lib user32.lib gdi32.lib ole32.lib shell32.lib uuid.lib
exit /b %errorlevel%
