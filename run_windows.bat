@echo off
cd /d "%~dp0"
g++ -std=c++17 server.cpp password.cpp -o password_checker.exe -lws2_32 -lbcrypt
if errorlevel 1 (
    echo Build failed. Check that Windows g++ is installed and available in PATH.
    pause
    exit /b 1
)
start "Password checker server" cmd /k password_checker.exe
timeout /t 1 /nobreak >nul
start "" "http://127.0.0.1:8080"
