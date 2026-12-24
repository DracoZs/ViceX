@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set "SRC=%~dp0.."
set "FLAGS=/nologo /EHsc /std:c++17 /O2 /MT /DNOMINMAX /DWIN32_LEAN_AND_MEAN /DUNICODE /D_UNICODE /W3 /I"%SRC%\src" /Fo"%~dp0objt\\""
if not exist "%~dp0objt" mkdir "%~dp0objt"
cl %FLAGS% /c "%SRC%\tests\core_tests.cpp" || exit /b 1
link /nologo /OUT:"%~dp0core_tests.exe" "%~dp0objt\core_tests.obj" "%~dp0obj\Holo.obj" "%~dp0obj\Lang.obj" "%~dp0obj\LangData.obj" "%~dp0obj\Menu.obj" "%~dp0obj\Overlays.obj" "%~dp0obj\PadInput.obj" "%~dp0obj\Settings.obj" "%~dp0obj\Trainer.obj" "%~dp0obj\TrainerExtras.obj" "%~dp0obj\AddOns.obj" "%~dp0obj\SaveGuard.obj" "%~dp0obj\CrashReport.obj" user32.lib || exit /b 1
echo TESTS-OK
