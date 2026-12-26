// Which game host ViceX runs in, told by the process's exe: darner, larp, or
// one of the hosts made from larp: VODKA (github.com/skuza-oss/vodka),
// Tequila (github.com/neon-agi/tequila), DarlingLucia
// (github.com/Praisser/DarlingLucia) and victory-bogdy (on Radicle).
// LarpMoreBetter is larp too, under its own exe names.
//
// They all map GTA VI the same way (<host>-image-<hash>.dll, GameMemory.h),
// so most of ViceX doesn't need to know; what differs is how a trainer keeps
// the controller from the game while its menu is open: darner and larp share
// a page for it (DARNER_TRAINER=1, LARP_TRAINER=1, DarnerPadHold.h), the
// others have none (XInputPadHold.h).
//
// Darner Native is darner without that image: the game itself is the process's
// exe, and darner_native.dll stands for the host (ImportSlots.h). It has no
// page for trainers either.
#pragma once

#include <windows.h>

#include <cwctype>
#include <string>
#include <string_view>

namespace vicex::gta6 {

enum class Host { Unknown, Darner, Larp, Vodka, Tequila, DarlingLucia, Bogdy };

// A program that comes with a host and doesn't run the game.
inline bool IsHelperName(std::wstring_view name) {
    for (std::wstring_view other : {L"launcher", L"setup", L"install", L"update"}) {
        if (name.find(other) != std::wstring_view::npos) return true;
    }
    return false;
}

// larp's builds for one kind of processor, from any of the projects made from
// it: larp-v3.exe, larp-zen4.exe, larp-znver5.exe, larp-alderlake.exe... In
// lower case. Its launcher isn't one: it doesn't run the game.
inline bool IsLarpFlavour(std::wstring_view name) {
    constexpr std::wstring_view kStart = L"larp-", kEnd = L".exe";
    if (name.size() <= kStart.size() + kEnd.size() || name.substr(0, kStart.size()) != kStart ||
        name.substr(name.size() - kEnd.size()) != kEnd) {
        return false;
    }
    return !IsHelperName(name);
}

// VODKA under another name, such as vodka-continued.exe; not its launcher.
inline bool IsVodkaFlavour(std::wstring_view name) {
    constexpr std::wstring_view kStart = L"vodka-", kEnd = L".exe";
    if (name.size() <= kStart.size() + kEnd.size() || name.substr(0, kStart.size()) != kStart ||
        name.substr(name.size() - kEnd.size()) != kEnd) {
        return false;
    }
    return !IsHelperName(name);
}

// From the exe's file name, any case: "vodka.exe" -> Vodka.
inline Host HostFromExeName(std::wstring_view fileName) {
    std::wstring name(fileName);
    for (wchar_t& c : name) c = static_cast<wchar_t>(std::towlower(c));
    if (name == L"darner.exe") return Host::Darner;
    if (name == L"larp.exe" || IsLarpFlavour(name)) return Host::Larp;
    // Made from larp too, and it maps the game the same way.
    if (name == L"minixs.exe") return Host::Larp;
    if (name == L"vodka.exe" || IsVodkaFlavour(name)) return Host::Vodka;
    if (name == L"tequila.exe") return Host::Tequila;
    // Its launcher starts the game under a second name, victory.exe.
    if (name == L"darlinglucia.exe" || name == L"victory.exe") return Host::DarlingLucia;
    if (name == L"victory-amd.exe" || name == L"bogdy.exe") return Host::Bogdy;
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
        case Host::Unknown: break;
    }
    return "an unknown host";
}

// Whether the pad is held on the host's own XInputGetState import. darner has
// its page for that. larp has one too, off unless LARP_TRAINER says otherwise
// (`trainerPage`), and the hosts made from it have none; nor has Darner Native
// (`native`).
inline bool HoldsPadOnImport(Host host, bool trainerPage, bool native = false) {
    if (native) return true;
    switch (host) {
        case Host::Larp: return !trainerPage;
        case Host::Vodka:
        case Host::Tequila:
        case Host::DarlingLucia:
        case Host::Bogdy: return true;
        case Host::Darner:
        case Host::Unknown: break;
    }
    return false;
}

// Whether larp was told to share its controller page.
inline bool LarpTrainerPageOn() {
    wchar_t value[8] = {};
    const DWORD length = GetEnvironmentVariableW(L"LARP_TRAINER", value, 8);
    return length == 1 && value[0] == L'1';
}

// The host this process is: its exe's file name.
inline Host CurrentHost() {
    wchar_t path[MAX_PATH] = {};
    const DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return Host::Unknown;
    std::wstring_view full(path, length);
    const std::size_t slash = full.find_last_of(L"\\/");
    return HostFromExeName(slash == std::wstring_view::npos ? full : full.substr(slash + 1));
}

}  // namespace vicex::gta6
