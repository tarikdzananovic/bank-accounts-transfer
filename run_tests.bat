@echo off
echo ============================================
echo   Bank Transfer - Comprehensive Test Suite
echo ============================================
echo.

REM Build first
echo Building program...
mingw32-make clean >nul 2>&1
mingw32-make >nul 2>&1
echo Build complete
echo.

REM Test 1: Happy Path
echo === TEST 1: Happy Path (Valid Transfers) ===
REM Create clean input file without trailing spaces
(
echo 1000
echo 500
echo 50
echo 1000
echo 30
echo 2000
echo 5
) > tests\test1.txt
cmd /c "bank_transfer.exe < tests\test1.txt"
echo.

REM Test 2: Input Validation (5-retry limit)
echo === TEST 2: Input Validation (5-retry limit) ===
(
echo invalid
echo -100
echo abc
echo -50
echo xyz
) > tests\test2.txt
cmd /c "bank_transfer.exe < tests\test2.txt"
echo.

REM Test 3: Insufficient Funds
echo === TEST 3: Insufficient Funds ===
(
echo 100
echo 50
echo 200
echo 500
echo 150
echo 500
echo 3
) > tests\test3.txt
cmd /c "bank_transfer.exe < tests\test3.txt"
echo.

REM Cleanup
del /q tests\test*.txt >nul 2>&1
echo All tests completed!
