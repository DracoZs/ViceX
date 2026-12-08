// A DLL that does nothing, loaded into the stand-in game by
// tests/inject_test.cpp. Built twice: as the script loader and as ViceX.
#include <windows.h>

BOOL APIENTRY DllMain(HMODULE, DWORD, LPVOID) { return TRUE; }
