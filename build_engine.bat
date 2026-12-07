@echo off
setlocal
cd /d "%~dp0"

g++ -std=c++20 -O3 -DNDEBUG main.cpp Board.cpp MoveGenerator.cpp Search.cpp -o chess_engine.exe
if errorlevel 1 (
    echo.
    echo C++ engine build failed. Check if you have a compiler installed.
	pause
    exit /b 1
)

echo.
echo C++ engine built successfully: chess_engine.exe
pause
