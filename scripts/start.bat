@echo off
setlocal
pushd "%~dp0"
main.exe
set "result=%errorlevel%"
if not "%result%"=="0" pause
popd
exit /b %result%
