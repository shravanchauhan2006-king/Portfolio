@echo off
REM Student Management System - Compilation Script
REM This script compiles the StudentManagementSystem.cpp file

echo.
echo ============================================================
echo  Compiling Student Management System...
echo ============================================================
echo.

g++ -o StudentManagementSystem.exe StudentManagementSystem.cpp

if %errorlevel% equ 0 (
    echo.
    echo ============================================================
    echo  Compilation successful!
    echo  Executable: StudentManagementSystem.exe
    echo ============================================================
    echo.
    echo Starting application...
    StudentManagementSystem.exe
) else (
    echo.
    echo ============================================================
    echo  Compilation failed!
    echo  Please check your g++ installation and try again.
    echo ============================================================
    pause
)
