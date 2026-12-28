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
cl /nologo /std:c++20 /utf-8 /EHsc /MT /O2 /W3 /Fobuild\make_icon.obj tools\make_icon.cpp /Febuild\make_icon.exe
if errorlevel 1 exit /b 1
build\make_icon.exe build\TerraAntiqua.ico
if errorlevel 1 exit /b 1
rc /nologo /fo build\desktop.res src\desktop.rc
if errorlevel 1 exit /b 1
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
fxc /nologo /O3 /T vs_5_0 /E RoadVS /Vn RoadVS /Fh build\RoadVS.h src\road_strokes.hlsl
if errorlevel 1 exit /b 1
fxc /nologo /O3 /T ps_5_0 /E RoadPS /Vn RoadPS /Fh build\RoadPS.h src\road_strokes.hlsl
if errorlevel 1 exit /b 1
cl /nologo /std:c++20 /utf-8 /EHsc /permissive- /bigobj /MT /O2 /W3 /DUNICODE /D_UNICODE /DNOMINMAX /Ibuild /Fobuild\atlas.obj src\atlas.cpp build\desktop.res /Fe"%OUT%\Terra Antiqua.exe" /link /SUBSYSTEM:WINDOWS /INCREMENTAL:NO d3d11.lib dxgi.lib d2d1.lib dwrite.lib windowscodecs.lib user32.lib gdi32.lib ole32.lib shell32.lib uuid.lib
exit /b %errorlevel%
