@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set "SRC=%~dp0.."
set "FLAGS=/nologo /EHsc /std:c++17 /O2 /MT /DNOMINMAX /DWIN32_LEAN_AND_MEAN /DUNICODE /D_UNICODE /W3 /I"%SRC%\src" /Fo"%~dp0obj\\""
cl %FLAGS% /c "%SRC%\tests\inject_target.cpp" || exit /b 1
cl %FLAGS% /c "%SRC%\tests\inject_payload.cpp" || exit /b 1
cl %FLAGS% /I"%SRC%\tools\dev" /c "%SRC%\tests\inject_test.cpp" || exit /b 1
cl %FLAGS% /c "%SRC%\tools\dev\GameProcess.cpp" || exit /b 1
link /nologo /OUT:"%~dp0inject_target.exe" "%~dp0obj\inject_target.obj" user32.lib || exit /b 1
link /nologo /DLL /OUT:"%~dp0inject_payload.dll" "%~dp0obj\inject_payload.obj" || exit /b 1
link /nologo /OUT:"%~dp0inject_test.exe" "%~dp0obj\inject_test.obj" "%~dp0obj\GameProcess.obj" user32.lib shell32.lib ole32.lib || exit /b 1
rem The loader (darner\vicex.dll, from rebuild-release.bat) against a stand-in core
cl %FLAGS% /c "%SRC%\tests\darner_fake_core.cpp" || exit /b 1
cl %FLAGS% /c "%SRC%\tests\darner_loader_test.cpp" || exit /b 1
link /nologo /DLL /OUT:"%~dp0darner_fake_core.dll" "%~dp0obj\darner_fake_core.obj" || exit /b 1
link /nologo /OUT:"%~dp0darner_loader_test.exe" "%~dp0obj\darner_loader_test.obj" || exit /b 1
echo TESTS-BUILD-OK
