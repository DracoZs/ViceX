@echo off
rem Opens ViceX Dev, the window that picks which ViceX build Vodka loads.
rem -ExecutionPolicy Bypass applies to this run only; no setting of the PC changes.
start "" powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "%~dp0ViceX-Dev.ps1" %*
