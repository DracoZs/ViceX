#include "gta6/CrashReport.h"

#include <windows.h>

#include <psapi.h>

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iterator>
#include <sstream>
#include <system_error>

#include "gta6/Host.h"

namespace vicex::gta6::crash {
namespace {

// Settings of the menu itself, not options that do something in the game.
bool LooksOnly(const std::string& line) {
    for (const char* page : {"settings.", "menu.", "hologram.", "display.help"}) {
        if (line.rfind(page, 0) == 0) return true;
    }
    return false;
}

namespace fs = std::filesystem;

constexpr std::size_t kKeptUsed = 12;
constexpr std::size_t kMostLines = 4000;             // of session.txt, then no more are added
constexpr std::uintmax_t kMostRead = 4u << 20;       // of crashes.log, from its end

std::string Lower(std::string text) {
    for (char& c : text) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
    }
    return text;
}

bool Starts(const std::string& text, const std::string& with) { return text.rfind(with, 0) == 0; }

std::string ReadEnd(const fs::path& path, std::uintmax_t most) {
    std::error_code error;
    const auto size = fs::file_size(path, error);
    if (error) return {};
    std::ifstream in(path, std::ios::binary);
    if (size > most) in.seekg(static_cast<std::streamoff>(size - most));
    return std::string(std::istreambuf_iterator<char>(in), {});
}

// "x.dll+0x1": the file's name.
std::string ModuleOf(const std::string& frame) { return Lower(frame.substr(0, frame.find('+'))); }

// ViceX's core runs from a copy named core-<process>-<n>.dll (Loader.cpp).
bool IsViceX(const std::string& module) {
    return module == "vicex.dll" || module == "vicex_core.dll" || (Starts(module, "core-") && module.size() > 9);
}

// The game's own code: each host maps it from a file named <host>-image-<hash>.dll.
bool IsGame(const std::string& module) { return module.find("-image-") != std::string::npos; }

// The programs that run the game (Host.h; the module names here are in lower case).
bool IsHost(const std::string& module) {
    return HostFromExeName(std::wstring(module.begin(), module.end())) != Host::Unknown;
}

bool IsGraphics(const std::string& module) {
    for (const char* name : {"nvwgf2um", "nvoglv", "nvlddmkm", "nvngx", "nvapi", "amdxx", "amdxc", "atidxx", "atiumd", "igd", "igc",
                             "d3d12", "d3d11", "dxgi", "sl.", "_nvngx", "libxess", "amd_fidelityfx"}) {
        if (Starts(module, name)) return true;
    }
    return false;
}

std::string Clock(long long at) {
    const std::time_t time = static_cast<std::time_t>(at);
    std::tm local{};
    if (at <= 0 || localtime_s(&local, &time) != 0) return "?";
    char text[32];
    std::strftime(text, sizeof(text), "%Y-%m-%d %H:%M", &local);
    return text;
}

}  // namespace

Session ReadSession(const std::string& text) {
    Session session;
    std::istringstream in(text);
    for (std::string line; std::getline(in, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const auto equals = line.find('=');
        if (equals == std::string::npos) continue;
        const std::string key = line.substr(0, equals), value = line.substr(equals + 1);
        if (key == "process") session.process = std::strtoul(value.c_str(), nullptr, 10);
        if (key == "started") session.started = std::atoll(value.c_str());
        if (key == "playing") session.playing = std::atoll(value.c_str());
        if (key == "vicex") session.vicex = value;
        if (key == "host") session.host = value;
        if (key == "mod") session.mods.push_back(value);
        if (key == "used") session.used.push_back(value);
    }
    if (session.used.size() > kKeptUsed) session.used.erase(session.used.begin(), session.used.end() - kKeptUsed);
    return session;
}

bool FindRecord(const std::string& crashesLog, unsigned long process, long long since, Record& record) {
    if (process == 0) return false;
    bool found = false, inside = false;
    std::istringstream in(crashesLog);
    for (std::string line; std::getline(in, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        // "unix time 1797020265, process 26096" and, in darner, its version after it.
        if (Starts(line, "unix time ")) {
            const long long at = std::atoll(line.c_str() + 10);
            const auto where = line.find("process ");
            const unsigned long id = where == std::string::npos ? 0 : std::strtoul(line.c_str() + where + 8, nullptr, 10);
            inside = id == process && at + 5 >= since;
            if (inside) {
                record = {};
                record.at = at;
                record.process = id;
                found = true;
            }
            continue;
        }
        if (!inside) continue;
        if (record.what.empty()) {
            if (const auto what = line.find("unhandled exception "); what != std::string::npos) record.what = line.substr(what);
            continue;
        }
        // "  #0  nvwgf2umx.dll+0x1f5412"
        const auto hash = line.find_first_not_of(' ');
        if (hash == std::string::npos || line[hash] != '#') continue;
        const auto space = line.find(' ', hash);
        const auto name = space == std::string::npos ? space : line.find_first_not_of(' ', space);
        if (name != std::string::npos && record.frames.size() < 40) record.frames.push_back(line.substr(name));
    }
    return found;
}

Verdict Judge(const Record& record, const std::vector<std::string>& mods, bool native) {
    const auto isGame = [native](const std::string& module) { return IsGame(module) || (native && IsHost(module)); };
    const auto isHost = [native](const std::string& module) {
        if (!native) return IsHost(module);
        return Starts(module, "darner_native") || Starts(module, "leonida_native") || Starts(module, "larp_runtime") || Starts(module, "larp_hal") ||
               Starts(module, "tequila_native") || Starts(module, "suspect_native") || Starts(module, "hustler_game");
    };
    Verdict verdict;
    std::vector<std::string> modules;
    if (const auto at = record.what.find(" at "); at != std::string::npos) {
        const std::string rest = record.what.substr(at + 4);
        modules.push_back(ModuleOf(rest.substr(0, rest.find(' '))));
    }
    for (const auto& frame : record.frames) modules.push_back(ModuleOf(frame));
    const auto isMod = [&](const std::string& module) {
        return std::any_of(mods.begin(), mods.end(), [&](const std::string& mod) { return Lower(mod) == module; });
    };
    verdict.viceXUnder = std::any_of(modules.begin(), modules.end(), IsViceX);
    if (modules.empty()) return verdict;
    verdict.module = modules.front();
    if (IsViceX(verdict.module)) verdict.where = Where::ViceX;
    else if (isMod(verdict.module)) verdict.where = Where::OtherMod;
    else if (isGame(verdict.module)) verdict.where = Where::Game;
    else if (IsGraphics(verdict.module)) verdict.where = Where::Graphics;
    else if (isHost(verdict.module)) verdict.where = Where::Host;
    else if (Starts(verdict.module, "ntdll") || Starts(verdict.module, "kernel") || Starts(verdict.module, "ucrtbase") ||
             Starts(verdict.module, "vcruntime") || Starts(verdict.module, "msvcp") || Starts(verdict.module, "win32u")) {
        // Windows's own code fails on what it was given: whoever called it says more.
        verdict.where = Where::Windows;
        for (const auto& module : modules) {
            if (IsViceX(module)) verdict.where = Where::ViceX;
            else if (isMod(module)) verdict.where = Where::OtherMod;
            else if (IsGraphics(module)) verdict.where = Where::Graphics;
            else if (isGame(module)) verdict.where = Where::Game;
            else continue;
            verdict.module = module;
            break;
        }
    }
    return verdict;
}

std::string Report::Notice() const {
    if (!recorded) return "The last game ended early: Tools > Last crash has what is known";
    return "The last game crashed: Tools > Last crash has what is known";
}

std::string Report::Text() const {
    std::ostringstream out;
    out << "ViceX crash report\r\n\r\n";
    if (recorded) {
        const char* where = "not known";
        switch (verdict.where) {
            case Where::ViceX: where = "ViceX"; break;
            case Where::OtherMod: where = "another mod"; break;
            case Where::Graphics: where = "the graphics driver or DirectX"; break;
            case Where::Host: where = "the program that runs the game"; break;
            case Where::Game: where = "the game's own code"; break;
            case Where::Windows: where = "Windows's own code"; break;
            case Where::Unknown: break;
        }
        out << "Crashed: " << Clock(record.at) << "\r\nIn: " << where;
        if (!verdict.module.empty()) out << " (" << verdict.module << ")";
        out << "\r\nViceX in the calls that led to it: " << (verdict.viceXUnder ? "yes" : "no") << "\r\n";
    } else {
        out << "The game ended within 2 minutes of play and the host wrote no crash record. It may have crashed, or been closed by force.\r\n";
    }
    out << "\r\nViceX: " << session.vicex << "\r\nHost: " << session.host << "\r\nStarted: " << Clock(session.started)
        << "\r\nIn play: " << (session.playing >= 60 ? std::to_string(session.playing / 60) + " min" : "under a minute") << "\r\n";
    const auto list = [&](const char* title, const std::vector<std::string>& what) {
        out << "\r\n" << title << (what.empty() ? " none seen\r\n" : "\r\n");
        for (const auto& each : what) out << "  " << each << "\r\n";
    };
    list("Last options used (the last one at the end):", session.used);
    list("Options left on:", session.on);
    list("Other mods loaded:", session.mods);
    if (recorded) {
        out << "\r\nWhat the host recorded:\r\n  " << record.what << "\r\n";
        for (const auto& frame : record.frames) out << "  " << frame << "\r\n";
    }
    return out.str();
}

// ---------- The running game's ----------

bool Keeper::Begin(const fs::path& folder, const fs::path& crashesLog, const Session& now, bool endedEarly, Report& last) {
    file_ = folder / kSessionFile;
    last = {};
    last.session = ReadSession(ReadEnd(file_, kMostRead));
    const bool had = last.session.process != 0;
    if (had && !crashesLog.empty()) {
        last.recorded = FindRecord(ReadEnd(crashesLog, kMostRead), last.session.process, last.session.started, last.record);
    }
    if (last.recorded) last.verdict = Judge(last.record, last.session.mods, last.session.host.find(kNativeMark) != std::string::npos);
    const bool tell = had && (last.recorded || endedEarly);
    if (tell) {
        // The options that were on, from the settings file as that game left it: "player.god_mode=true".
        std::istringstream settings(ReadEnd(folder / "settings.ini", kMostRead));
        for (std::string line; std::getline(settings, line);) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            for (const char* on : {"=true"}) {
                const std::string end(on);
                if (line.size() > end.size() && !LooksOnly(line) && line.compare(line.size() - end.size(), end.size(), end) == 0 && last.session.on.size() < 80) {
                    last.session.on.push_back(line.substr(0, line.size() - end.size()));
                }
            }
        }
        std::ofstream(folder / kReportFile, std::ios::binary | std::ios::trunc) << last.Text();
    }
    std::ofstream(file_, std::ios::binary | std::ios::trunc) << "process=" << now.process << "\r\nstarted=" << now.started
                                                             << "\r\nvicex=" << now.vicex << "\r\nhost=" << now.host << "\r\n";
    lines_ = 4;
    return tell;
}

void Keeper::Add(const std::string& line) {
    if (file_.empty() || lines_ >= kMostLines) return;
    ++lines_;
    std::ofstream(file_, std::ios::binary | std::ios::app) << line << "\r\n";
}

void Keeper::Mods(const std::vector<std::string>& mods) {
    for (const auto& mod : mods) Add("mod=" + mod);
}
void Keeper::Used(const std::string& option) { Add("used=" + option); }
void Keeper::Playing(long long seconds) { Add("playing=" + std::to_string(seconds)); }

std::vector<std::string> LoadedMods(const fs::path& mods) {
    std::vector<std::string> names;
    std::vector<HMODULE> modules(1024);
    DWORD needed = 0;
    if (!K32EnumProcessModules(GetCurrentProcess(), modules.data(), static_cast<DWORD>(modules.size() * sizeof(HMODULE)), &needed)) return names;
    modules.resize(std::min<std::size_t>(modules.size(), needed / sizeof(HMODULE)));
    const auto lower = [](std::wstring text) {
        CharLowerBuffW(text.data(), static_cast<DWORD>(text.size()));
        return text;
    };
    const std::wstring folder = lower(mods.wstring());
    for (HMODULE module : modules) {
        wchar_t path[1024];
        const DWORD length = GetModuleFileNameW(module, path, 1024);
        if (length == 0 || length >= 1024) continue;
        const fs::path file(std::wstring(path, length));
        const std::wstring full = lower(file.wstring());
        // From the mods folder, or an .asi from anywhere.
        if (full.rfind(folder + L"\\", 0) != 0 && lower(file.extension().wstring()) != L".asi") continue;
        const std::string name = file.filename().u8string();
        if (!IsViceX(Lower(name))) names.push_back(name);
    }
    std::sort(names.begin(), names.end());
    names.erase(std::unique(names.begin(), names.end()), names.end());
    return names;
}

}  // namespace vicex::gta6::crash
