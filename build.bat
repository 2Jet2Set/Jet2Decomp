@echo off
rem Build the game from source and check it against the retail XBE. Drop your disc image on this file, or run
rem   build.bat "JSRF - Jet Set Radio Future (USA).iso"
rem Everything else is downloaded on the first run.
rem PowerShell 7's module path, inherited when this is run from it, hides Windows PowerShell's own modules.
set PSModulePath=
if "%~1"=="" (
  powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\build.ps1"
) else (
  powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\build.ps1" -Iso "%~f1"
)
echo.
pause
