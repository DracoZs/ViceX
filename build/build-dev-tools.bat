@echo off
rem Developer tools: vicex-inject.exe (tools\dev), which ViceX Dev uses to load
rem a build into the running game (tools\dev\GameProcess).
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
set "SRC=%~dp0.."
if not exist "%~dp0dobj" mkdir "%~dp0dobj"
set FLAGS=/nologo /c /EHsc /std:c++17 /O2 /MT /W4 /permissive- /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /DUNICODE /D_UNICODE /I"%SRC%\src"
cl %FLAGS% /Fo"%~dp0dobj\GameProcess.obj" "%SRC%\tools\dev\GameProcess.cpp" || exit /b 1
cl %FLAGS% /Fo"%~dp0dobj\vicex-inject.obj" "%SRC%\tools\dev\vicex-inject.cpp" || exit /b 1
link /nologo /OUT:"%~dp0vicex-inject.exe" "%~dp0dobj\vicex-inject.obj" "%~dp0dobj\GameProcess.obj" user32.lib shell32.lib ole32.lib || exit /b 1
rem vicex-features.exe: the feature list (docs\FEATURES*.md) from the real menu. It links the
rem core's objs that rebuild-release.bat compiled into obj\ (run that first; build-all does).
cl %FLAGS% /Fo"%~dp0dobj\vicex-features.obj" "%SRC%\tools\dev\vicex-features.cpp" || exit /b 1
set "CORE="
for %%f in (AddOns Holo Lang LangData Menu Overlays PadInput Settings Trainer TrainerExtras CrashReport DarnerPadHold GameActions GameActionsDirect GameActionsExtras GameActionsMore GameActionsScenes GameTraining GameWeaponParts GameDirect GameClock GameMemory GamePlayer Gta6Game Gta6GameExtras Gta6GameFun Gta6GameKits Gta6GameTrust ImportSlots Log MenuKeyBlock MenuSounds Overlay Probe SaveGuard TextPrompt ViceHookBridge Watch XInputPadHold) do call set "CORE=%%CORE%% "%~dp0obj\%%f.obj""
link /nologo /OUT:"%~dp0vicex-features.exe" "%~dp0dobj\vicex-features.obj" %CORE% gdiplus.lib gdi32.lib user32.lib winmm.lib || exit /b 1
rem vicex-menu-shots.exe: pictures of the in-game menu, drawn by the game's renderer without the game.
cl %FLAGS% /Fo"%~dp0dobj\vicex-menu-shots.obj" "%SRC%\tools\dev\vicex-menu-shots.cpp" || exit /b 1
link /nologo /OUT:"%~dp0vicex-menu-shots.exe" "%~dp0dobj\vicex-menu-shots.obj" %CORE% gdiplus.lib gdi32.lib user32.lib winmm.lib || exit /b 1
echo DEV-TOOLS-OK
