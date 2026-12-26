@echo off
rem Local MSVC build of what goes into the release zip, without CMake:
rem the core (darner\vicex\vicex_core.dll) and the loader (darner\vicex.dll). Every source is
rem compiled every time: a changed header must not leave a stale obj behind.
rem Each dll links an explicit list of objs, never obj\*.obj, so test objs in
rem the same folder can't end up inside the core.
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set "SRC=%~dp0.."
set "B=%~dp0"
set "O=%~dp0obj"
set "FLAGS=/nologo /EHsc /std:c++17 /O2 /MT /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /DUNICODE /D_UNICODE /W3 /I"%SRC%\src" /Fo"%O%\\""
if not exist "%O%" mkdir "%O%"
if not exist "%B%darner\vicex" mkdir "%B%darner\vicex"

rem Each folder's files in one cl, several at a time (/MP).
set "COREOBJS="
set "CORESRC="
set "GAMESRC="
for %%f in (AddOns Holo Lang LangData Menu Overlays PadInput Settings Trainer TrainerExtras) do (
  call set "CORESRC=%%CORESRC%% "%SRC%\src\core\%%f.cpp""
  call set "COREOBJS=%%COREOBJS%% "%O%\%%f.obj""
)
for %%f in (CoreMain CrashReport DarnerPadHold GameActions GameActionsDirect GameActionsExtras GameActionsMore GameActionsScenes GameTraining GameWeaponParts GameDirect GameClock GameMemory GamePlayer Gta6Game Gta6GameExtras Gta6GameFun Gta6GameKits Gta6GameTrust ImportSlots Log MenuKeyBlock MenuSounds Overlay Probe SaveGuard TextPrompt ViceHookBridge Watch XInputPadHold) do (
  call set "GAMESRC=%%GAMESRC%% "%SRC%\src\gta6\%%f.cpp""
  call set "COREOBJS=%%COREOBJS%% "%O%\%%f.obj""
)
cl %FLAGS% /MP /c %CORESRC% || exit /b 1
cl %FLAGS% /MP /c %GAMESRC% || exit /b 1
link /nologo /DLL /OUT:"%B%darner\vicex\vicex_core.dll" /MAP:"%B%darner\vicex\vicex_core.map" %COREOBJS% gdiplus.lib gdi32.lib user32.lib winmm.lib || exit /b 1

cl %FLAGS% /c "%SRC%\src\darner\Loader.cpp" || exit /b 1
link /nologo /DLL /OUT:"%B%darner\vicex.dll" "%O%\Loader.obj" || exit /b 1

echo CORE-OK
