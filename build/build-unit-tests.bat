@echo off
rem The unit tests CMake builds (CMakeLists.txt, VICEX_BUILD_TESTS), without
rem CMake: actions_test, clock_test, overlay_test,
rem pads_test, player_test, prompt_test, watch_test. Objects go to build\uobj.
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
set "SRC=%~dp0.."
set "O=%~dp0uobj"
if not exist "%O%" mkdir "%O%"
set "FLAGS=/nologo /MP /EHsc /std:c++17 /O2 /MT /W4 /permissive- /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /DUNICODE /D_UNICODE /I"%SRC%\src" /I"%SRC%\tests""
cl %FLAGS% /Fo"%O%\\" /Fe"%~dp0actions_test.exe" "%SRC%\tests\actions_test.cpp" "%SRC%\src\gta6\GameActions.cpp" "%SRC%\src\gta6\GameActionsDirect.cpp" "%SRC%\src\gta6\GameActionsExtras.cpp" "%SRC%\src\gta6\GameActionsMore.cpp" "%SRC%\src\gta6\GameActionsScenes.cpp" "%SRC%\src\gta6\GameTraining.cpp" "%SRC%\src\gta6\GameWeaponParts.cpp" "%SRC%\src\gta6\GameDirect.cpp" "%SRC%\src\gta6\GameMemory.cpp" "%SRC%\src\gta6\ImportSlots.cpp" "%SRC%\src\gta6\ViceHookBridge.cpp" || exit /b 1
cl %FLAGS% /Fo"%O%\\" /Fe"%~dp0player_test.exe" "%SRC%\tests\player_test.cpp" "%SRC%\src\gta6\GamePlayer.cpp" "%SRC%\src\gta6\GameMemory.cpp" || exit /b 1
cl %FLAGS% /Fo"%O%\\" /Fe"%~dp0watch_test.exe" "%SRC%\tests\watch_test.cpp" "%SRC%\src\gta6\Watch.cpp" || exit /b 1
cl %FLAGS% /LD /Fo"%O%\\" /Fe"%~dp0clock_fake_image.dll" "%SRC%\tests\clock_fake_image.cpp" || exit /b 1
cl %FLAGS% /Fo"%O%\\" /Fe"%~dp0clock_test.exe" "%SRC%\tests\clock_test.cpp" "%SRC%\src\gta6\GameClock.cpp" "%SRC%\src\gta6\GameMemory.cpp" "%SRC%\src\gta6\DarnerPadHold.cpp" "%SRC%\src\gta6\ImportSlots.cpp" "%SRC%\src\gta6\XInputPadHold.cpp" "%SRC%\src\gta6\Log.cpp" || exit /b 1
rem The same, linked as LarpMoreBetter is: xinput1_4.dll is a delayed import.
if not exist "%O%\delay" mkdir "%O%\delay"
cl %FLAGS% /DVICEX_TEST_DELAYED_XINPUT /Fo"%O%\delay\\" /Fe"%~dp0clock_test_delay.exe" "%SRC%\tests\clock_test.cpp" "%SRC%\src\gta6\GameClock.cpp" "%SRC%\src\gta6\GameMemory.cpp" "%SRC%\src\gta6\DarnerPadHold.cpp" "%SRC%\src\gta6\ImportSlots.cpp" "%SRC%\src\gta6\XInputPadHold.cpp" "%SRC%\src\gta6\Log.cpp" delayimp.lib /link /DELAYLOAD:xinput1_4.dll || exit /b 1
cl %FLAGS% /Fo"%O%\\" /Fe"%~dp0overlay_test.exe" "%SRC%\tests\overlay_test.cpp" "%SRC%\src\gta6\Overlay.cpp" "%SRC%\src\gta6\Log.cpp" user32.lib gdi32.lib gdiplus.lib ole32.lib || exit /b 1
cl %FLAGS% /Fo"%O%\\" /Fe"%~dp0prompt_test.exe" "%SRC%\tests\prompt_test.cpp" "%SRC%\src\gta6\TextPrompt.cpp" "%SRC%\src\gta6\Overlay.cpp" "%SRC%\src\gta6\Log.cpp" "%SRC%\src\core\Lang.cpp" "%SRC%\src\core\LangData.cpp" user32.lib gdi32.lib gdiplus.lib ole32.lib || exit /b 1
cl %FLAGS% /Fo"%O%\\" /Fe"%~dp0pads_test.exe" "%SRC%\tests\pads_test.cpp" "%SRC%\src\gta6\Pads.cpp" "%SRC%\src\gta6\HidPadHold.cpp" "%SRC%\src\gta6\SdlPadHold.cpp" "%SRC%\src\gta6\ImportSlots.cpp" "%SRC%\src\gta6\Log.cpp" hid.lib cfgmgr32.lib || exit /b 1
rem Darner Native: the library has to be called darner_native.dll.
if not exist "%~dp0native" mkdir "%~dp0native"
if not exist "%O%\native" mkdir "%O%\native"
cl %FLAGS% /LD /Fo"%O%\native\\" /Fe"%~dp0native\darner_native.dll" "%SRC%\tests\darner_fake_native.cpp" user32.lib xinput.lib || exit /b 1
cl %FLAGS% /Fo"%O%\native\\" /Fe"%~dp0native_test.exe" "%SRC%\tests\native_test.cpp" "%SRC%\src\gta6\GameMemory.cpp" "%SRC%\src\gta6\ImportSlots.cpp" "%SRC%\src\gta6\MenuKeyBlock.cpp" "%SRC%\src\gta6\XInputPadHold.cpp" "%SRC%\src\gta6\Log.cpp" user32.lib || exit /b 1
echo UNIT-BUILD-OK
