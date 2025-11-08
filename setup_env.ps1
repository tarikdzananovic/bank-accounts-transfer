# Setup build environment for Bank Transfer Program
# This script adds MSYS2/MinGW tools to PATH

Write-Host "Setting up build environment..." -ForegroundColor Cyan

# Add MSYS2 MinGW to PATH
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"

# Verify tools are available
Write-Host "`nVerifying build tools:" -ForegroundColor Yellow

try {
    Write-Host "`n=== GCC Compiler ===" -ForegroundColor Green
    $gccVersion = & gcc --version 2>&1
    Write-Host $gccVersion[0] -ForegroundColor Gray
    
    Write-Host "`n=== CMake Build System ===" -ForegroundColor Green  
    $cmakeVersion = & cmake --version 2>&1
    Write-Host $cmakeVersion[0] -ForegroundColor Gray
    
    Write-Host "`n=== MinGW Make ===" -ForegroundColor Green
    $makeVersion = & mingw32-make --version 2>&1
    Write-Host $makeVersion[0] -ForegroundColor Gray
    
    Write-Host "`n✓ All build tools are available!" -ForegroundColor Green
    Write-Host "✓ Environment setup complete." -ForegroundColor Green
    
    Write-Host "`nYou can now run:" -ForegroundColor Cyan
    Write-Host "  gcc -std=c99 -Wall -Wextra -O3 -o bank_transfer.exe main.c input_processing.c -lpthread" -ForegroundColor White
    Write-Host "  or" -ForegroundColor Cyan
    Write-Host "  mingw32-make" -ForegroundColor White  
    Write-Host "  or" -ForegroundColor Cyan
    Write-Host "  cmake --build build" -ForegroundColor White
    Write-Host ""
}
catch {
    Write-Host "`n❌ Environment setup failed!" -ForegroundColor Red
    Write-Host "Please install MSYS2 from: https://www.msys2.org/" -ForegroundColor Yellow
    Write-Host "Then install build tools:" -ForegroundColor Yellow
    Write-Host "  pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-make" -ForegroundColor Gray
    exit 1
}
