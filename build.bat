@echo off
REM Build script for Space Shooter Game on Windows
REM Requires MinGW and FreeGLUT

echo ========================================
echo Building 2D Space Shooter Game
echo ========================================
echo.

REM Check if FreeGLUT path exists
if not exist "C:\freeglut" (
    echo WARNING: FreeGLUT not found at C:\freeglut
    echo Please install FreeGLUT or modify the script with correct path
    echo.
    echo Download from: https://www.transmissionzero.co.uk/software/freeglut-devel/
    echo.
    pause
    exit /b 1
)

echo Compiling SpaceShooter.cpp...
g++ SpaceShooter.cpp -o SpaceShooter.exe -lfreeglut -lopengl32 -lglu32 -L"C:\freeglut\lib\x64" -I"C:\freeglut\include"

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo Build successful!
    echo ========================================
    echo.
    echo Run SpaceShooter.exe to play the game
    echo.
    
    REM Ask if user wants to run the game
    set /p run="Do you want to run the game now? (Y/N): "
    if /i "%run%"=="Y" (
        echo.
        echo Starting game...
        SpaceShooter.exe
    )
) else (
    echo.
    echo ========================================
    echo Build failed!
    echo ========================================
    echo.
    echo Please check:
    echo 1. MinGW is installed and in PATH
    echo 2. FreeGLUT is installed at C:\freeglut
    echo 3. SpaceShooter.cpp exists in current directory
    echo.
    pause
)
