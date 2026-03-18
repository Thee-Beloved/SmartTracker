@echo off
rem Build SmartTracker using g++ (requires MSYS2 / MinGW toolchain)
set "SRC=src\main.cpp src\tracker.cpp"
g++ -std=c++20 -Wall -Wextra -Wpedantic %SRC% -o SmartTracker.exe
if %ERRORLEVEL% neq 0 (
 echo Build failed.
 exit /b %ERRORLEVEL%
)
echo Build succeeded: SmartTracker.exe