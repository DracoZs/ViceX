// Which game host ViceX runs in, told by the process's exe: darner, larp, or
// one of the hosts made from larp: VODKA (github.com/skuza-oss/vodka),
// Tequila (github.com/recompdev/tequila), DarlingLucia
// (github.com/Praisser/DarlingLucia), victory-bogdy (on Radicle), Suspect
// (github.com/DKSus17/Suspect), Kelvaroq (github.com/fablinoo/kelvaroq)
// and CoroQ (coroq.app), made from Kelvaroq; and Mandy (getmandy.ch), whose
// program is leonida.exe. LarpMoreBetter is larp too, under its own exe names.
//
// They all map GTA VI the same way (<host>-image-<hash>.dll, GameMemory.h),
// so most of ViceX doesn't need to know; what differs is how a trainer keeps
// the controller from the game while its menu is open: darner and larp share
// a page for it (DARNER_TRAINER=1, LARP_TRAINER=1, DarnerPadHold.h), and so
// do Suspect Classic (SUSPECT_TRAINER=1) and Mandy (LEONIDA_TRAINER=1, or
// darner's); the others have none (XInputPadHold.h).
//
// Darner Native is darner without that image: the game itself is the process's
// exe, and darner_native.dll stands for the host (ImportSlots.h). It has no
// page for trainers either. Mandy's native engine is made the same way: the
// game runs as leonida-native-game.exe, with leonida_native.dll. And so is
// LarpMoreBetter's from 0.9 on: the game is larp.exe, with larp_runtime.dll.
// Tequila's native renderer runs the game as native\tequila.exe, with
// tequila_native.dll; the tequila.exe above it starts it, loads no mods then
// and waits until it's over.
// neon-agi's Tequila became MERLIN on 2026-12-29 (github.com/neon-agi/merlin;
// recompdev's goes on as Tequila): merlin.exe where tequila.exe was before 0.8 (runner\bin): the same host here.
// Suspect has two engines from 3.0 on: Classic, made from larp, and Native, which
// is Darner Native under names of its own: native\suspect-native.exe with
// suspect_native.dll. While Native loads the mods it shows itself to them as
// darner.exe, so there the library tells the host, not the exe (HostProgram).
// So it is in vodka-continued's native renderer: native\vodka-native.exe
// prepares the game and starts it as a larp.exe in its cache, with
// hustler_game.dll; that larp.exe is VODKA, not larp.
#pragma once

#include <windows.h>

#include <cwctype>
#include <string>
#include <string_view>

namespace vicex::gta6 {

enum class Host { Unknown, Darner, Larp, Vodka, Tequila, DarlingLucia, Bogdy, BogdyNvidia, Suspect, Coroq, Kelvaroq, Mandy };

// A program that comes with a host and doesn't run the game.
inline bool IsHelperName(std::wstring_view name) {
    for (std::wstring_view other : {L"launcher", L"setup", L"install", L"update"}) {
        if (name.find(other) != std::wstring_view::npos) return true;
    }
    return false;
}

// A host's program under a longer name, `start` and something more, in lower
// case: larp's builds for one kind of processor, from any of the projects made
// from it (larp-v3.exe, larp-zen4.exe, larp-alderlake.exe...), or
// vodka-continued.exe. Its launcher isn't one: it doesn't run the game.
inline bool IsFlavourOf(std::wstring_view start, std::wstring_view name) {
    constexpr std::wstring_view kEnd = L".exe";
    if (name.size() <= start.size() + kEnd.size() || name.substr(0, start.size()) != start ||
        name.substr(name.size() - kEnd.size()) != kEnd) {
        return false;
    }
    return !IsHelperName(name);
}

constexpr const wchar_t* kSuspectNativeExe = L"suspect-native.exe";
constexpr const wchar_t* kVodkaNativeExe = L"vodka-native.exe";

// From the exe's file name, any case: "vodka.exe" -> Vodka.
inline Host HostFromExeName(std::wstring_view fileName) {
    std::wstring name(fileName);
    for (wchar_t& c : name) c = static_cast<wchar_t>(std::towlower(c));
    if (name == L"darner.exe") return Host::Darner;
    if (name == L"larp.exe" || IsFlavourOf(L"larp-", name)) return Host::Larp;
    // Made from larp too, and it maps the game the same way.
    if (name == L"minixs.exe") return Host::Larp;
    if (name == L"vodka.exe" || IsFlavourOf(L"vodka-", name)) return Host::Vodka;
    if (name == L"tequila.exe" || name == L"merlin.exe") return Host::Tequila;
    // Its launcher starts the game under a second name, victory.exe.
    if (name == L"darlinglucia.exe" || name == L"victory.exe") return Host::DarlingLucia;
    if (name == L"victory-amd.exe" || name == L"bogdy.exe") return Host::Bogdy;
    // Up to 2.4, and then Classic and Native.
    if (name == L"victory-suspect.exe" || IsFlavourOf(L"victory-suspect-", name)) return Host::Suspect;
    if (name == L"suspect-classic.exe" || IsFlavourOf(L"suspect-classic-", name)) return Host::Suspect;
    if (name == kSuspectNativeExe) return Host::Suspect;
    // The game's process; Coroq.exe and Kelvaroq.exe are their launchers.
    // victory-bogdy's edition for NVIDIA cards is made from CoroQ, not from larp.
    if (name == L"bogdy-engine.exe" || IsFlavourOf(L"bogdy-engine-", name)) return Host::BogdyNvidia;
    if (name == L"coroq-engine.exe" || IsFlavourOf(L"coroq-engine-", name)) return Host::Coroq;
    if (name == L"kelvaroq-engine.exe" || IsFlavourOf(L"kelvaroq-engine-", name)) return Host::Kelvaroq;
    // With its usual engine, and with its native one.
    if (name == L"leonida.exe" || name == L"leonida-native-game.exe") return Host::Mandy;
    return Host::Unknown;
}

inline const char* HostName(Host host) {
    switch (host) {
        case Host::Darner: return "darner";
        case Host::Larp: return "larp";
        case Host::Vodka: return "VODKA";
        case Host::Tequila: return "Tequila";
        case Host::DarlingLucia: return "DarlingLucia";
        case Host::Bogdy: return "victory-bogdy";
        case Host::BogdyNvidia: return "victory-bogdy (NVIDIA)";
        case Host::Suspect: return "Suspect";
        case Host::Coroq: return "CoroQ";
        case Host::Kelvaroq: return "Kelvaroq";
        case Host::Mandy: return "Mandy";
        case Host::Unknown: break;
    }
    return "an unknown host";
}

// Whether the pad is held on the host's own XInputGetState import. darner has
// its page for that. larp, Suspect Classic and Mandy have one too, off unless
// they were told otherwise (`trainerPage`, TrainerPageOn), and the other hosts
// made from larp have none; nor has a native engine (`native`).
inline bool HoldsPadOnImport(Host host, bool trainerPage, bool native = false) {
    if (native) return true;
    switch (host) {
        case Host::Larp:
        case Host::Suspect:
        case Host::Mandy: return !trainerPage;
        case Host::Vodka:
        case Host::Tequila:
        case Host::DarlingLucia:
        case Host::Bogdy:
        case Host::BogdyNvidia:
        case Host::Coroq:
        case Host::Kelvaroq: return true;
        case Host::Darner:
        case Host::Unknown: break;
    }
    return false;
}

// The key a setting of the menu's starts with on a host that has keys of its own
// there. Mandy's are F1, F3, F4 and F7, with F5, F6 and F8 for its controls: its
// trainer menu (F4) and frame rate (F3) would open with ViceX's menu and wheel.
inline const char* HostDefaultKey(Host host, const std::string& setting) {
    if (host != Host::Mandy) return "";
    if (setting == "menu.open_key") return "F9";
    if (setting == "menu.wheel_key") return "F11";
    return "";
}

// Whether larp, Suspect Classic or Mandy was told to share its controller page.
inline bool TrainerPageOn(Host host) {
    const auto on = [](const wchar_t* name) {
        wchar_t value[8] = {};
        const DWORD length = GetEnvironmentVariableW(name, value, 8);
        return length == 1 && value[0] == L'1';
    };
    switch (host) {
        case Host::Larp: return on(L"LARP_TRAINER");
        case Host::Suspect: return on(L"SUSPECT_TRAINER");
        // Mandy listens to darner's switch too, which its players may have set for good.
        case Host::Mandy: return on(L"LEONIDA_TRAINER") || on(L"DARNER_TRAINER");
        default: return false;
    }
}

// Whether the host may look XInputGetStateEx up itself and keep it, instead of
// importing it (XInputPadHold.h).
inline bool KeepsXInputGetStateEx(Host host) {
    return host == Host::Coroq || host == Host::Kelvaroq || host == Host::BogdyNvidia;
}

// The program this process is, with its folder: its exe's path, or in Suspect
// Native and vodka-continued's native renderer their own name in that folder,
// whatever name the exe has.
// Empty when Windows doesn't say.
inline std::wstring HostProgram() {
    std::wstring path(32768, L'\0');
    const DWORD length = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    path.resize(length < path.size() ? length : 0);
    const wchar_t* const own = GetModuleHandleW(L"suspect_native.dll") != nullptr ? kSuspectNativeExe
                               : GetModuleHandleW(L"hustler_game.dll") != nullptr ? kVodkaNativeExe
                                                                                  : nullptr;
    if (!path.empty() && own != nullptr) {
        path.resize(path.find_last_of(L"\\/") + 1);  // npos + 1 is 0: a name alone
        path += own;
    }
    return path;
}

// The host this process is.
inline Host CurrentHost() {
    const std::wstring path = HostProgram();
    return HostFromExeName(std::wstring_view(path).substr(path.find_last_of(L"\\/") + 1));
}

}  // namespace vicex::gta6
