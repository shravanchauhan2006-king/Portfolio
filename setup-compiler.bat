@echo off
REM ============================================================
REM  Student Management System - Compiler Setup Guide
REM  Run this after installing MinGW
REM ============================================================

setlocal enabledelayedexpansion

echo.
echo ============================================================
echo  Student Management System - Compilation
echo ============================================================
echo.

REM Check for g++
where g++ >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo [✓] g++ compiler found! Proceeding with compilation...
    goto :compile
)

REM If not found, provide instructions
echo [✗] g++ compiler not found in system PATH
echo.
echo To run the Student Management System, you need to:
echo.
echo STEP 1: Install MinGW-w64
echo ───────────────────────────
echo 1. Go to: https://www.mingw-w64.org/downloads/
echo 2. Download the installer (recommended: Online Installer)
echo 3. Run the installer
echo 4. Choose settings:
echo    - Version: Latest (currently 14.2 or higher)
echo    - Architecture: x86_64
echo    - Threads: posix
echo    - Exception: seh
echo    - Build revision: Latest
echo 5. Install to: C:\mingw64 (default)
echo 6. Check: "Add to PATH during installation"
echo.
echo STEP 2: Verify Installation
echo ────────────────────────────
echo Open a NEW Command Prompt or PowerShell and run:
echo   g++ --version
echo.
echo STEP 3: Compile the Program
echo ────────────────────────────
echo Run this batch file again:
echo   launch-auto.bat
echo.
echo Or compile manually:
echo   g++ -O2 -Wall -std=c++11 -o StudentManagementSystem.exe StudentManagementSystem.cpp
echo.
echo STEP 4: Run the Program
echo ───────────────────────
echo   StudentManagementSystem.exe
echo.
echo ============================================================
echo.
pause
exit /b 1

:compile
echo.
echo [*] Compiling StudentManagementSystem...
echo.

REM Navigate to project directory
cd /d "c:\Users\shrav\OneDrive\Desktop\C"

REM Check if source file exists
if not exist "StudentManagementSystem.cpp" (
    echo [✗] StudentManagementSystem.cpp not found!
    echo Check you're in the correct directory.
    pause
    exit /b 1
)

REM Compile with optimization
g++ -O2 -Wall -std=c++11 -o StudentManagementSystem.exe StudentManagementSystem.cpp

if %ERRORLEVEL% EQU 0 (
    echo.
    echo [✓] Compilation successful!
    echo [*] Executable created: StudentManagementSystem.exe
    echo.
    echo ============================================================
    echo  Starting Student Management System...
    echo ============================================================
    echo.
    
    REM Run the program
    call StudentManagementSystem.exe
    
    echo.
    echo ============================================================
    echo  Goodbye! Thank you for using Student Management System.
    echo ============================================================
    echo.
) else (
    echo.
    echo [✗] Compilation failed!
    echo.
    echo Possible causes:
    echo 1. Compiler not properly installed
    echo 2. Old shell session - close all terminals and try again
    echo 3. Source file corrupted
    echo.
)

pause
exit /b %ERRORLEVEL%
