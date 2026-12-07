@echo off
if exist "bin\Release\Disney_Run_Through_Stories.exe" (
    cd /d "%~dp0"
    start "" "bin\Release\Disney_Run_Through_Stories.exe"
) else if exist "bin\Debug\Disney_Run_Through_Stories.exe" (
    cd /d "%~dp0"
    start "" "bin\Debug\Disney_Run_Through_Stories.exe"
) else (
    echo [ERROR] Game executable not found. Please run build.bat first or compile in Code::Blocks.
    pause
)
