@echo off
call "%~dp0build.bat"
if errorlevel 1 exit /b 1
"%~dp0bin\test_correctness.exe"
