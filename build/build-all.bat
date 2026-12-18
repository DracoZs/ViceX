@echo off
rem Everything, from the maintained scripts: the core and the loader
rem (rebuild-release), core_tests, the unit tests, the injection and loader tests
rem and the developer tools. Each of those links explicit lists of objs.
rem (This file used to compile by itself and link obj\*.obj into the core,
rem which picked up other objs from the same folder: D-001.)
rem Players install ViceX with installer\install.bat; tests\installer_integration.mjs tests it.
call "%~dp0rebuild-release.bat" || exit /b 1
call "%~dp0build-core-tests.bat" || exit /b 1
call "%~dp0build-unit-tests.bat" || exit /b 1
call "%~dp0build-tests.bat" || exit /b 1
call "%~dp0build-dev-tools.bat" || exit /b 1
echo BUILD-OK
