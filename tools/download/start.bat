@echo off
setlocal
pushd "%~dp0" || exit /b 1
where py >nul 2>&1
if errorlevel 1 (
    python -B start.py %*
) else (
    py -3 -B start.py %*
)
set "result=%errorlevel%"
popd
if not "%result%"=="0" (
    echo ReRA2 could not start. Check Python 3.11 or newer and read README.txt.
    if "%~1"=="" pause
)
exit /b %result%
