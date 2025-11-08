@echo off
REM Setup build environment for Bank Transfer Program
REM This script adds MSYS2/MinGW tools to PATH

echo Setting up build environment...

REM Add MSYS2 MinGW to PATH
set PATH=C:\msys64\mingw64\bin;%PATH%

REM Verify tools are available
echo.
echo Verifying build tools:
echo.

echo === GCC Compiler ===
gcc --version
if %ERRORLEVEL% neq 0 (
    echo ERROR: GCC not found! Please install MSYS2/MinGW-w64
    goto :error
)

echo.
echo === CMake Build System ===
cmake --version
if %ERRORLEVEL% neq 0 (
    echo ERROR: CMake not found! Please install CMake via MSYS2
    goto :error
)

echo.
echo === MinGW Make ===
mingw32-make --version
if %ERRORLEVEL% neq 0 (
    echo ERROR: MinGW Make not found! Please install make via MSYS2
    goto :error
)

echo.
echo ✓ All build tools are available!
echo ✓ Environment setup complete.
echo.
echo You can now run:
echo   gcc -std=c99 -Wall -Wextra -O3 -o bank_transfer.exe main.c input_processing.c -lpthread
echo   or
echo   mingw32-make
echo   or 
echo   cmake --build build
echo.
goto :end

:error
echo.
echo ❌ Environment setup failed!
echo Please install MSYS2 from: https://www.msys2.org/
echo Then install build tools:
echo   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-make
pause
exit /b 1

:end
REM Keep the environment active by not exiting
cmd /k
