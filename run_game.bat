@echo off
cd /d "%~dp0"
title Disney: Run Through the Stories
echo ============================================================
echo   DISNEY: RUN THROUGH THE STORIES
echo ============================================================
echo Starting game...
set "PATH=C:\Users\PC\AppData\Local\Python\bin;%PATH%"
"C:\Users\PC\AppData\Local\Python\bin\python.exe" main.py %*
if errorlevel 1 (
    echo.
    echo ============================================================
    echo An error occurred while launching the game.
    echo ============================================================
    pause
)
