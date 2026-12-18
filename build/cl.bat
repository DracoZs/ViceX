@echo off
rem Runs cl with the x64 MSVC environment: build\cl.bat <cl arguments>
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
cl %*
