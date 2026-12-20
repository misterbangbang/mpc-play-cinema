@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0"
title MPC PLAY Cinema 0.3 - Preparar USB
echo MPC PLAY Cinema 0.3 - LIVE III
echo Copia SOLO el nuevo explorador y reproductor. No borra ni formatea.
if not exist "%~dp0Launchers\MPC PLAY Cinema 03\bin\browser" goto failed
if not exist "%~dp0Launchers\MPC PLAY Cinema 03\bin\ffplay" goto failed
set "LETTERS=DEFGHIJKLMNOPQRSTUVWXYZ"
choice /c DEFGHIJKLMNOPQRSTUVWXYZ /n /m "Letra de tu USB (I para TOSHIBA si no ha cambiado): "
set "SELECT=%errorlevel%"
if %SELECT% LSS 1 goto failed
if %SELECT% GTR 23 goto failed
set /a "INDEX=SELECT-1"
call set "UNIT=%%LETTERS:~%INDEX%,1%%"
set "DST=%UNIT%:\Launchers\MPC PLAY Cinema 03"
if not exist "%UNIT%:\" goto failed
if exist "%DST%" goto conflict
echo Destino: %DST%
choice /c SN /n /m "Confirmas que es tu pendrive [S/N]: "
if not "%errorlevel%"=="1" exit /b 0
robocopy "%~dp0Launchers\MPC PLAY Cinema 03" "%DST%" /E /R:1 /W:1
if errorlevel 8 goto failed
if not exist "%DST%\bin\browser" goto failed
if not exist "%DST%\bin\ffplay" goto failed
echo LISTO. Expulsa el USB con seguridad.
echo En MPC abre Cinema 0.3 ^(guardar^).
pause
exit /b 0
:conflict
echo Ya existe esta version. No se sobrescribe nada.
pause
exit /b 1
:failed
echo No se pudo copiar. Extrae primero el ZIP en el PC y revisa la unidad.
pause
exit /b 1
