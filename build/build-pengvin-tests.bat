@echo off
rem ViceX for PengVIn (src\pengvin) against a stand-in for PengVIn: pengvin_test.exe.
rem PengVIn itself runs on Linux only; this checks ViceX's side of it on Windows.
rem Needs the core's objs from rebuild-release.bat.
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set "SRC=%~dp0.."
set "O=%~dp0objp"
set "FLAGS=/nologo /EHsc /std:c++17 /O2 /MT /W4 /permissive- /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /I"%SRC%\src" /I"%SRC%\third_party\pengvin" /Fo"%O%\\""
if not exist "%O%" mkdir "%O%"
cl %FLAGS% /MP /c "%SRC%\src\pengvin\Script.cpp" "%SRC%\src\pengvin\Input.cpp" "%SRC%\src\pengvin\Screen.cpp" "%SRC%\src\pengvin\Fonts.cpp" "%SRC%\src\pengvin\Letters.cpp" "%SRC%\src\pengvin\Game.cpp" "%SRC%\src\pengvin\Mod.cpp" "%SRC%\tests\pengvin_test.cpp" || exit /b 1
link /nologo /OUT:"%~dp0pengvin_test.exe" "%O%\Script.obj" "%O%\Input.obj" "%O%\Screen.obj" "%O%\Fonts.obj" "%O%\Letters.obj" "%O%\Game.obj" "%O%\Mod.obj" "%O%\pengvin_test.obj" "%~dp0obj\Holo.obj" "%~dp0obj\Lang.obj" "%~dp0obj\LangData.obj" "%~dp0obj\Menu.obj" "%~dp0obj\Overlays.obj" "%~dp0obj\PadInput.obj" "%~dp0obj\Settings.obj" "%~dp0obj\Trainer.obj" "%~dp0obj\TrainerExtras.obj" "%~dp0obj\AddOns.obj" "%~dp0obj\AutoTest.obj" || exit /b 1
echo PENGVIN-TESTS-OK
