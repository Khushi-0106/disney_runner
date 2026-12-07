@echo off
setlocal

echo ========================================================
echo   Building Disney: Run Through the Stories (C++ OpenGL)
echo ========================================================

:: Detect compiler
set GXX=g++
where g++ >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    if exist "C:\Qt\Tools\mingw1310_64\bin\g++.exe" (
        set "PATH=C:\Qt\Tools\mingw1310_64\bin;%PATH%"
    ) else if exist "C:\MinGW\bin\g++.exe" (
        set "PATH=C:\MinGW\bin;%PATH%"
    ) else if exist "C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" (
        set "PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%"
    )
)

if not exist "bin\Release" mkdir bin\Release
if not exist "obj\Release" mkdir obj\Release

echo Compiling C++ sources...
g++ -std=c++17 -O2 -Wall -Iinclude -Isrc ^
    src/main.cpp ^
    src/glew.c ^
    src/Engine/Window.cpp ^
    src/Engine/Shader.cpp ^
    src/Engine/Camera.cpp ^
    src/Engine/Mesh.cpp ^
    src/Engine/Texture.cpp ^
    src/Engine/AudioManager.cpp ^
    src/Engine/InputManager.cpp ^
    src/Engine/OrganicMesh.cpp ^
    src/Player/Player.cpp ^
    src/Entities/Villain.cpp ^
    src/Entities/Obstacle.cpp ^
    src/Entities/Collectible.cpp ^
    src/Entities/PowerUp.cpp ^
    src/Entities/Scenery.cpp ^
    src/Worlds/WorldManager.cpp ^
    src/Score/ScoreManager.cpp ^
    src/UI/UIManager.cpp ^
    src/UI/MainMenu.cpp ^
    src/UI/WorldSelection.cpp ^
    src/UI/HUD.cpp ^
    src/UI/GameOver.cpp ^
    src/UI/HowToPlay.cpp ^
    -Llib -lglfw3 -lopengl32 -lgdi32 -lwinmm ^
    -o bin/Release/Disney_Run_Through_Stories.exe

if %ERRORLEVEL% EQU 0 (
    copy /Y lib\glfw3.dll bin\Release\ >nul
    copy /Y lib\glfw3.dll . >nul
    echo.
    echo ========================================================
    echo   BUILD SUCCESSFUL!
    echo   Output: bin\Release\Disney_Run_Through_Stories.exe
    echo   Launch with: run.bat
    echo ========================================================
) else (
    echo.
    echo [ERROR] Compilation failed.
)
