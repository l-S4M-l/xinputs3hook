@echo off
setlocal

rem Some terminals can provide both PATH and Path. MSBuild/CL can crash when
rem both exist, so normalize to one variable inside this script process.
set "Path=%PATH%"
set "PATH="

set "ROOT=%~dp0"
set "SOURCE_DIR=%ROOT%."
set "BUILD_BASE=%ROOT%build"
set "DIST_DIR=%ROOT%dist"
set "PROXY_DLL=XInput1_4.dll"
set "EXAMPLE_DLL=example_mod.dll"

where cmake >nul 2>nul
if errorlevel 1 (
    echo ERROR: CMake was not found on PATH.
    echo.
    echo Install CMake, then open a new Command Prompt or VS Code terminal and run build.bat again.
    exit /b 1
)

if not exist "%DIST_DIR%" mkdir "%DIST_DIR%"

if exist "%DIST_DIR%\%PROXY_DLL%" del /q "%DIST_DIR%\%PROXY_DLL%"
if exist "%DIST_DIR%\%EXAMPLE_DLL%" del /q "%DIST_DIR%\%EXAMPLE_DLL%"

set "GENERATOR="

set "BUILD_DIR=%BUILD_BASE%\vs2022"
cmake -S "%SOURCE_DIR%" -B "%BUILD_DIR%" -G "Visual Studio 17 2022" -A x64
if not errorlevel 1 (
    set "GENERATOR=Visual Studio 17 2022"
    goto build
)

echo.
echo Visual Studio 2022 generator was not available. Trying Visual Studio 2019...
echo.

set "BUILD_DIR=%BUILD_BASE%\vs2019"
cmake -S "%SOURCE_DIR%" -B "%BUILD_DIR%" -G "Visual Studio 16 2019" -A x64
if not errorlevel 1 (
    set "GENERATOR=Visual Studio 16 2019"
    goto build
)

echo.
echo ERROR: CMake could not configure this project with a Visual Studio x64 generator.
echo.
echo Please install Microsoft Visual Studio Build Tools with the "Desktop development with C++" workload.
echo You can get it from:
echo https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio
echo.
echo After installing, open a new normal Command Prompt or VS Code terminal and run build.bat again.
exit /b 1

:build
echo.
echo Configured with %GENERATOR%.
echo Building x64 Release DLLs...
echo.

cmake --build "%BUILD_DIR%" --config Release
if errorlevel 1 (
    echo.
    echo ERROR: Build failed.
    echo Make sure Visual Studio Build Tools are installed with the C++ workload.
    exit /b 1
)

if not exist "%DIST_DIR%\%PROXY_DLL%" (
    echo.
    echo ERROR: Build completed, but %DIST_DIR%\%PROXY_DLL% was not found.
    exit /b 1
)

if not exist "%DIST_DIR%\%EXAMPLE_DLL%" (
    echo.
    echo ERROR: Build completed, but %DIST_DIR%\%EXAMPLE_DLL% was not found.
    exit /b 1
)

echo.
echo Build complete.
echo.
echo Main proxy DLL:
echo %DIST_DIR%\%PROXY_DLL%
echo.
echo Example mod DLL:
echo %DIST_DIR%\%EXAMPLE_DLL%
echo.
echo Install/test:
echo 1. Copy dist\%PROXY_DLL% next to the game .exe.
echo 2. Run the game once to create Mods and modloader.log.
echo 3. Copy dist\%EXAMPLE_DLL% into GameFolder\Mods.
echo 4. Run the game again.
echo 5. Check GameFolder\modloader.log.
echo 6. Check GameFolder\example_mod_success.txt.
echo.
exit /b 0
