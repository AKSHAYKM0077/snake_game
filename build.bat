@echo off
echo Building Snake Game GUI...

REM Check if SFML is installed
where sfml-config >nul 2>&1
if %errorlevel% neq 0 (
    echo SFML not found in PATH. Please install SFML first.
    echo.
    echo Installation options:
    echo 1. Download from https://www.sfml-dev.org/download.php
    echo 2. Use vcpkg: vcpkg install sfml
    echo 3. Use MSYS2: pacman -S mingw-w64-x86_64-sfml
    echo.
    pause
    exit /b 1
)

REM Create build directory
if not exist build mkdir build
cd build

REM Configure with CMake
cmake .. -G "MinGW Makefiles"
if %errorlevel% neq 0 (
    echo CMake configuration failed!
    pause
    exit /b 1
)

REM Build the project
cmake --build .
if %errorlevel% neq 0 (
    echo Build failed!
    pause
    exit /b 1
)

echo.
echo Build successful! Run SnakeGameGUI.exe to play.
echo.
pause 