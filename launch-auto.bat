@echo off
REM ============================================================
REM  Student Management System - Auto-Setup & Launch Script
REM  This script will install MinGW and compile the program
REM ============================================================

echo.
echo ============================================================
echo  Student Management System Setup
echo ============================================================
echo.

REM Check if g++ is already available
where g++ >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo [OK] g++ compiler found!
    goto :compile
)

REM Try to find portable MinGW installation
if exist "%UserProfile%\mingw\bin\g++.exe" (
    echo [OK] Portable MinGW found!
    set "PATH=%UserProfile%\mingw\bin;%PATH%"
    goto :compile
)

REM Download portable MinGW
echo.
echo [*] Downloading MinGW compiler...
echo [!] This may take 2-3 minutes...
echo.

cd /d "%Temp%"

REM Download using PowerShell (simplified)
powershell -NoProfile -Command "Invoke-WebRequest -Uri 'https://github.com/brechtsanders/winlibs_mingw/releases/download/14.2.0-16.0.0-11.0.1-ucrt-r0/winlibs-i686-posix-dwarf-gcc-14.2.0-mingw-w64ucrt-11.0.1-r0.7z' -OutFile mingw.7z -ErrorAction Stop; Write-Host '[OK] Downloaded'" 2>nul

if %ERRORLEVEL% NEQ 0 (
    echo [!] Network download is restricted. Skipping MinGW download.
    echo.
    echo To use the program, please manually:
    echo 1. Install MinGW from: https://www.mingw-w64.org/downloads/
    echo 2. Or install Visual Studio Build Tools
    echo 3. Add the compiler to your system PATH
    echo.
    pause
    exit /b 1
)

REM Extract MinGW
echo.
echo [*] Extracting MinGW...
if exist "7z.exe" (
    7z x mingw.7z -o"%UserProfile%\mingw" >nul
) else if exist "%ProgramFiles%\7-Zip\7z.exe" (
    "%ProgramFiles%\7-Zip\7z.exe" x mingw.7z -o"%UserProfile%\mingw" >nul
) else (
    echo [ERROR] 7-Zip not found. Please extract mingw.7z manually.
    pause
    exit /b 1
)

REM Add to PATH
set "PATH=%UserProfile%\mingw\mingw64\bin;%PATH%"

REM Verify installation
:compile
echo.
echo [*] Verifying compiler...
g++ --version >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] g++ not found in PATH
    pause
    exit /b 1
)
echo [OK] Compiler ready!

REM Go to project directory
cd /d "c:\Users\shrav\OneDrive\Desktop\C"

REM Check if source file exists
if not exist "StudentManagementSystem.cpp" (
    echo [ERROR] StudentManagementSystem.cpp not found!
    pause
    exit /b 1
)

REM Compile
echo.
echo [*] Compiling StudentManagementSystem...
g++ -O2 -Wall -std=c++11 -o StudentManagementSystem.exe StudentManagementSystem.cpp

if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Compilation failed!
    pause
    exit /b 1
)

echo [OK] Compilation successful!

REM Launch
echo.
echo ============================================================
echo [*] Launching Student Management System...
echo ============================================================
echo.

StudentManagementSystem.exe

echo.
echo ============================================================
echo Thank you for using Student Management System!
echo ============================================================
echo.
pause
