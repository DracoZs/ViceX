// How ViceX ships as a darner mod, in the same shape as worldsmith, the
// first mod made for GTA VI under darner:
//
//   %LOCALAPPDATA%\darner\mods\
//     vicex.dll               the loader. darner loads every DLL at the top of
//                             its mods folder, so this is the only one there.
//     vicex\vicex_core.dll    the trainer. Out of darner's sight in its own
//                             folder; the loader copies it to %TEMP% and loads
//                             the copy, so the file itself is never locked and
//                             can be replaced while the game runs.
//     vicex\*.png             the menu images
//     vicex\settings.ini      the player's settings (made by ViceX)
//     vicex\vicex.log         what happened, for support (made by ViceX)
//
// The loader and the core talk through two exports, with the signatures
// worldsmith's own loader uses, so either loader can start either core:
//
//   int  ws_start(const wchar_t* modsFolder);  // non-zero: started
//   void ws_stop(void);                          // returns once nothing of the core runs
//
// With vicex\vicex.dev present the loader keeps watching vicex_core.dll and
// reloads it when it changes (ws_stop, unload, copy, load, ws_start).
#pragma once

namespace vicex::darner {

inline constexpr const wchar_t* kFolder = L"vicex";
inline constexpr const wchar_t* kCoreFile = L"vicex_core.dll";
inline constexpr const wchar_t* kDevMarker = L"vicex.dev";
inline constexpr const wchar_t* kLogFile = L"vicex.log";
inline constexpr const wchar_t* kLiveFolder = L"vicex-live";  // under %TEMP%

inline constexpr const char* kStartExport = "ws_start";
inline constexpr const char* kStopExport = "ws_stop";

using StartFn = int (*)(const wchar_t* modsFolder);
using StopFn = void (*)();

}  // namespace vicex::darner
