// Which game host ViceX runs in: darner, larp or VODKA (skuza's fork of
// larp, github.com/skuza-oss/vodka), told by the process's exe. All three
// map GTA VI the same way (darner-image-*.dll, or larp-image-*.dll for larp
// and VODKA), so most of ViceX doesn't need to know; what differs is how a
// trainer keeps the controller from the game while its menu is open:
// darner and larp share a page for it (DARNER_TRAINER=1, LARP_TRAINER=1,
// DarnerPadHold.h), VODKA has none (XInputPadHold.h).
#pragma once

#include <windows.h>

#include <cwctype>
#include <string>
#include <string_view>

namespace vicex::gta6 {

enum class Host { Unknown, Darner, Larp, Vodka };

// From the exe's file name, any case: "vodka.exe" -> Vodka.
inline Host HostFromExeName(std::wstring_view fileName) {
    std::wstring name(fileName);
    for (wchar_t& c : name) c = static_cast<wchar_t>(std::towlower(c));
    if (name == L"darner.exe") return Host::Darner;
    if (name == L"larp.exe") return Host::Larp;
    if (name == L"vodka.exe") return Host::Vodka;
    return Host::Unknown;
}

inline const char* HostName(Host host) {
    switch (host) {
        case Host::Darner: return "darner";
        case Host::Larp: return "larp";
        case Host::Vodka: return "VODKA";
        case Host::Unknown: break;
    }
    return "an unknown host";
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
