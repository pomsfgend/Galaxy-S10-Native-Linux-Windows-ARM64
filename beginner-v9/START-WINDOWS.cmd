@echo off
setlocal
where py.exe >nul 2>nul
if errorlevel 1 (
  where python3.exe >nul 2>nul
  if errorlevel 1 (
    echo Python 3 is required: https://www.python.org/downloads/
    pause
    exit /b 2
  )
  python3.exe -X utf8 "%~dp0beginner-v9.py" %*
) else (
  py.exe -3 -X utf8 "%~dp0beginner-v9.py" %*
)
exit /b %errorlevel%
