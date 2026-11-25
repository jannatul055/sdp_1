@echo off
title Color Vision Deficiency Diagnosis System (SDP-1)
color 0b
echo =========================================================================
echo    COLOR VISION DEFICIENCY (CVD) ASSESSMENT SYSTEM - SDP-1
echo =========================================================================
echo Compiling latest code with C++17...
g++ -std=c++17 main.cpp -o sdp1.exe
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo [ERROR] Compilation failed. Please make sure MinGW is on PATH.
    pause
    exit /b %ERRORLEVEL%
)
echo Compilation Successful! Launching application...
echo.
sdp1.exe
pause
