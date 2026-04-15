@echo off
REM Student Management System - Run Script
REM This script runs the compiled StudentManagementSystem.exe

if not exist StudentManagementSystem.exe (
    echo.
    echo ============================================================
    echo  Error: StudentManagementSystem.exe not found!
    echo  Please compile the program first using build.bat
    echo ============================================================
    pause
    exit /b 1
)

echo.
echo ============================================================
echo  Student Management System
echo ============================================================
echo.

StudentManagementSystem.exe

echo.
echo ============================================================
echo  Thank you for using Student Management System!
echo ============================================================
echo.
