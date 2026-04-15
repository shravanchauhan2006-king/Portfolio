# Student Management System - PowerShell Build Script
# This script compiles the StudentManagementSystem.cpp file

Write-Host ""
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host "  Compiling Student Management System..." -ForegroundColor Yellow
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host ""

# Compile the program
try {
    & g++ -o StudentManagementSystem.exe StudentManagementSystem.cpp
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host ""
        Write-Host "============================================================" -ForegroundColor Green
        Write-Host "  Compilation successful!" -ForegroundColor Green
        Write-Host "  Executable: StudentManagementSystem.exe" -ForegroundColor Green
        Write-Host "============================================================" -ForegroundColor Green
        Write-Host ""
        
        $response = Read-Host "Do you want to run the application now? (Y/N)"
        if ($response -eq 'Y' -or $response -eq 'y') {
            Write-Host "Starting application..." -ForegroundColor Cyan
            Write-Host ""
            & .\StudentManagementSystem.exe
        }
    } else {
        Write-Host ""
        Write-Host "============================================================" -ForegroundColor Red
        Write-Host "  Compilation failed!" -ForegroundColor Red
        Write-Host "  Please check your g++ installation and try again." -ForegroundColor Red
        Write-Host "============================================================" -ForegroundColor Red
        Write-Host ""
        Read-Host "Press Enter to continue"
    }
}
catch {
    Write-Host ""
    Write-Host "Error: $_" -ForegroundColor Red
    Write-Host "Make sure g++ is installed and added to your PATH" -ForegroundColor Yellow
    Read-Host "Press Enter to continue"
}
