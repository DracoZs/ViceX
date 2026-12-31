#include "gta6/SaveGuard.h"

#include <windows.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <set>
#include <system_error>

#include "core/Version.h"
#include "gta6/Host.h"

namespace vicex::gta6::saves {
namespace {

namespace fs = std::filesystem;

constexpr const wchar_t* kTitle = L"7952987A";  // the game's folder in every host's data
constexpr unsigned long long kMostBytes = 512ull << 20;  // the saves are about 2 MB: more than this isn't them

bool Folder(const fs::path& path) {
    std::error_code error;
    return fs::is_directory(path, error);
}

std::string Lower(std::wstring text) {
    std::string out;
    for (wchar_t c : text) out += c < 128 ? static_cast<char>(c >= L'A' && c <= L'Z' ? c + 32 : c) : '?';
    return out;
}

std::string Stamp(std::time_t now) {
    std::tm local{};
    localtime_s(&local, &now);
    char text[32];
    std::strftime(text, sizeof(text), "%Y-%m-%d_%H%M%S", &local);
    return text;
}

bool BeingWritten(const fs::path& relative) {
    for (const auto& part : relative) {
        if (part.extension() == L".new") return true;
    }
    return false;
}

std::string NoteValue(const fs::path& folder, const std::string& key) {
    std::ifstream in(folder / kNoteFile, std::ios::binary);
    for (std::string line; std::getline(in, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.rfind(key + "=", 0) == 0) return line.substr(key.size() + 1);
    }
    return {};
}

// "2026-12-22_153000-start": the day, or nothing when the name isn't a copy's.
std::string DayOf(const std::string& name) {
    static const char kShape[] = "dddd-dd-dd_dddddd-";
    if (name.size() < sizeof(kShape)) return {};
    for (std::size_t i = 0; i + 1 < sizeof(kShape); ++i) {
        const bool digit = name[i] >= '0' && name[i] <= '9';
        if (kShape[i] == 'd' ? !digit : name[i] != kShape[i]) return {};
    }
    return name.substr(0, 10);
}

bool Automatic(const std::string& name) {
    const auto ends = [&](const std::string& tag) {
        return name.size() > tag.size() && name.compare(name.size() - tag.size(), tag.size(), tag) == 0;
    };
    return ends(std::string("-") + WhyTag(Why::Start)) || ends(std::string("-") + WhyTag(Why::BeforeChange));
}

std::wstring GameEnv(const wchar_t* name) {
    const DWORD size = GetEnvironmentVariableW(name, nullptr, 0);
    if (size == 0) return {};
    std::wstring value(size, L'\0');
    value.resize(GetEnvironmentVariableW(name, value.data(), size));
    return value;
}

}  // namespace

const char* WhyTag(Why why) {
    switch (why) {
        case Why::Start: return "start";
        case Why::BeforeChange: return "before-change";
        case Why::Asked: return "yours";
    }
    return "other";
}

std::string HostOf(const fs::path& exe) {
    const std::string name = Lower(exe.filename().wstring());
    switch (HostFromExeName(exe.filename().wstring())) {
        case Host::DarlingLucia: return "darlinglucia";
        case Host::Bogdy: return "bogdy";
        case Host::BogdyNvidia: return "bogdy-nvidia";
        case Host::Suspect: return name == "suspect-native.exe" ? "suspect-native" : "suspect";
        case Host::Coroq: return "coroq";
        case Host::Kelvaroq: return "kelvaroq";
        case Host::Mandy: return "mandy";
        case Host::Tequila: return "tequila";  // MERLIN too, so the copies made before the new name stay in sight
        default: break;
    }
    for (const char* host : {"vodka", "larp", "darner", "tequila"}) {
        if (name.find(host) != std::string::npos) return host;
    }
    return "other";
}

fs::path FindSaves(const fs::path& exe, const Env& env) {
    std::vector<fs::path> roots;
    const auto add = [&](const std::wstring& base, const fs::path& below = {}) {
        if (!base.empty()) roots.push_back(below.empty() ? fs::path(base) : fs::path(base) / below);
    };
    // Suspect's own folder: the one it was told, else today's name and the one up to 2.4, which its launcher renames.
    const auto addSuspect = [&](const fs::path& below) {
        add(env(L"SUSPECT_HOME"), below);
        add(env(L"VICTORY_SUSPECT_HOME"), below);
        add(env(L"LOCALAPPDATA"), "Suspect" / below);
        add(env(L"LOCALAPPDATA"), "VIctorySuspect" / below);
    };
    // What the host was told, then where each keeps its data when it wasn't told.
    const std::string host = HostOf(exe);
    if (host == "darner") {
        add(env(L"DARNER_DATA_DIR"));
        add(env(L"DARNER_HOME"), "data");
        add(exe.parent_path().wstring(), "data");  // beside the program, when that folder is there (Darner Native)
        add(env(L"LOCALAPPDATA"), "darner\\data");
    } else if (host == "tequila") {
        // Its launcher names the folder in larp's variable, and tequila.exe passes it on to its native game.
        // As MERLIN it has a variable of its own.
        add(env(L"MERLIN_DATA_DIR"));
        add(env(L"LARP_DATA_DIR"));
        add(env(L"TEQUILA_DATA_DIR"));
        add(exe.parent_path().wstring(), "data");                // <Tequila>\tequila.exe, from 0.8 on
        add(exe.parent_path().parent_path().wstring(), "data");  // <Tequila>\native\tequila.exe, or <runner>\bin\tequila.exe
        if (Lower(exe.filename().wstring()) == "merlin.exe") add(env(L"LOCALAPPDATA"), "xbox\\data");  // without its launcher
        add(env(L"LOCALAPPDATA"), "larp\\data");                 // the same, as Tequila
        add(env(L"LOCALAPPDATA"), "tequila\\data");
        add(env(L"APPDATA"), "app.tequila.launcher\\data");      // the launcher's own
    } else if (host == "bogdy") {
        add(env(L"BOGDY_DATA_DIR"));
        add(exe.parent_path().wstring(), "data");
        add(env(L"LOCALAPPDATA"), "VIctoryBogdy\\data");  // its launcher's
        add(env(L"LOCALAPPDATA"), "bogdy\\data");
    } else if (host == "bogdy-nvidia") {
        add(env(L"BOGDY_DATA_DIR"));
        add(env(L"LOCALAPPDATA"), "Bogdy\\data");
    } else if (host == "suspect") {
        add(env(L"SUSPECT_DATA_DIR"));
        addSuspect("data");
    } else if (host == "suspect-native") {
        // Darner's switches under its own name; its launcher gives it <Suspect's folder>\native\home.
        add(env(L"SUSPECT_NATIVE_DATA_DIR"));
        add(env(L"SUSPECT_NATIVE_HOME"), "data");
        add(exe.parent_path().wstring(), "home\\data");                // <Suspect's folder>\native, as mods see it
        add(exe.parent_path().parent_path().wstring(), "home\\data");  // the game's program, a folder below
        addSuspect("native\\home\\data");
    } else if (host == "coroq") {
        add(env(L"COROQ_DATA_DIR"));
        add(env(L"LOCALAPPDATA"), "Coroq\\data");
    } else if (host == "kelvaroq") {
        add(env(L"KELVAROQ_DATA_DIR"));
        add(env(L"LOCALAPPDATA"), "Kelvaroq\\data");
    } else if (host == "mandy") {
        // Its launcher names the folder; the native engine is told in a variable of its own.
        add(env(L"LEONIDA_DATA_DIR"));
        add(env(L"LEONIDA_NATIVE_DATA_DIR"));
        add(env(L"LOCALAPPDATA"), "leonida\\data");
    } else {
        add(env(L"LARP_DATA_DIR"));
        if (host == "darlinglucia") add(env(L"LOCALAPPDATA"), "DarlingLucia\\data");
        if (host == "vodka") {
            // Its launcher names the folder. Started without it, the game uses a data folder beside the exe when
            // there is one, else larp's; the launcher's own comes last.
            add(exe.parent_path().wstring(), "data");
            add(env(L"LOCALAPPDATA"), "larp\\data");
            add(env(L"APPDATA"), "app.skuza.vodka\\data");
        }
        if (host == "larp") {
            add(exe.parent_path().parent_path().wstring(), "data");  // <root>\bin\larp.exe
            add(exe.parent_path().wstring(), "data");
        }
    }
    for (const fs::path& root : roots) {
        for (const fs::path& saves : {root / kTitle / "saves", root / "data" / kTitle / "saves", root / "saves"}) {
            if (Folder(saves)) return saves;
        }
    }
    return {};
}

fs::path CopiesFolder(const std::string& host, const Env& env) {
    // The self-test's games keep theirs apart: only the newest copies stay, and a run would push out the player's.
    const std::wstring apart = env(L"VICEX_INSTALLER_HOME");  // restore-save.bat's own variable for its tests
    if (!apart.empty()) return fs::path(apart) / "save-copies" / host;
    const std::wstring local = env(L"LOCALAPPDATA");
    return local.empty() ? fs::path() : fs::path(local) / "ViceX" / "save-copies" / host;
}

Listing List(const fs::path& saves) {
    Listing list;
    std::error_code error;
    fs::recursive_directory_iterator at(saves, fs::directory_options::skip_permission_denied, error), end;
    std::vector<std::pair<std::wstring, std::string>> facts;
    for (; !error && at != end; at.increment(error)) {
        std::error_code ignored;
        if (!at->is_regular_file(ignored)) continue;
        const fs::path relative = at->path().lexically_relative(saves);
        if (BeingWritten(relative)) continue;
        const auto size = at->file_size(ignored);
        const auto time = at->last_write_time(ignored).time_since_epoch().count();
        if (ignored) continue;
        list.files.push_back(relative);
        list.bytes += size;
        facts.emplace_back(relative.wstring(), std::to_string(size) + "/" + std::to_string(time));
    }
    if (error) return {};
    std::sort(list.files.begin(), list.files.end());
    std::sort(facts.begin(), facts.end());
    std::uint64_t hash = 14695981039346656037ull;  // FNV-1a
    const auto mix = [&](unsigned value) { hash = (hash ^ value) * 1099511628211ull; };
    for (const auto& [name, fact] : facts) {
        for (wchar_t c : name) mix(static_cast<unsigned>(c));
        for (char c : fact) mix(static_cast<unsigned char>(c));
        mix(0);
    }
    char text[24];
    std::snprintf(text, sizeof(text), "%016llx", static_cast<unsigned long long>(hash));
    list.mark = facts.empty() ? std::string() : text;
    return list;
}

std::vector<std::string> Copies(const fs::path& copies) {
    std::vector<std::string> names;
    std::error_code error;
    for (fs::directory_iterator at(copies, error), end; !error && at != end; at.increment(error)) {
        const std::string name = Lower(at->path().filename().wstring());
        // Only whole copies: the note is written last, and a half-made one is named .part.
        if (!DayOf(name).empty() && at->path().extension() != L".part" && fs::exists(at->path() / kNoteFile)) names.push_back(name);
    }
    std::sort(names.rbegin(), names.rend());
    return names;
}

std::vector<std::string> TooOld(const std::vector<std::string>& newestFirst) {
    std::vector<std::string> old;
    std::set<std::string> days;
    std::size_t automatic = 0;
    for (const std::string& name : newestFirst) {
        const std::string day = DayOf(name);
        if (day.empty() || !Automatic(name)) continue;  // the player's own copies are never deleted
        const bool newestOfDay = days.insert(day).second;
        if (automatic++ < kKeepNewest) continue;
        if (newestOfDay && days.size() <= static_cast<std::size_t>(kKeepDays)) continue;
        old.push_back(name);
    }
    return old;
}

Made Copy(const fs::path& saves, const fs::path& copies, Why why, std::time_t now) {
    Made made;
    if (saves.empty() || !Folder(saves)) {
        made.how = Made::How::NoSaves;
        return made;
    }
    if (copies.empty()) {
        made.error = "no folder for the copies";
        return made;
    }
    // The game may save while this reads: then it's done again.
    for (int tries = 0; tries < 4; ++tries) {
        if (tries > 0) Sleep(700);
        const Listing before = List(saves);
        if (before.files.empty()) {
            made.how = Made::How::NoSaves;
            continue;
        }
        made.how = Made::How::Failed;
        if (before.bytes > kMostBytes) {
            made.error = "the saves folder holds over 512 MB, so it isn't copied";
            return made;
        }
        if (why != Why::Asked) {
            const auto there = Copies(copies);
            if (!there.empty() && NoteValue(copies / there.front(), "mark") == before.mark) {
                made.how = Made::How::Same;
                made.name = there.front();
                return made;
            }
        }
        std::error_code error;
        fs::create_directories(copies, error);
        const auto space = fs::space(copies, error);
        if (!error && space.available < before.bytes * 2 + (64ull << 20)) {
            made.error = "not enough free space on the disk";
            return made;
        }
        std::string name = Stamp(now) + "-" + WhyTag(why);
        for (int n = 2; fs::exists(copies / name, error); ++n) name = Stamp(now + n - 1) + "-" + WhyTag(why);
        const fs::path part = copies / (name + ".part");
        fs::remove_all(part, error);
        error.clear();
        for (const fs::path& file : before.files) {
            const fs::path to = part / "saves" / file;
            fs::create_directories(to.parent_path(), error);
            if (!error) fs::copy_file(saves / file, to, error);
            if (error) break;
        }
        const Listing after = List(saves);
        const Listing copied = List(part / "saves");
        if (error || after.mark != before.mark || copied.files != before.files || copied.bytes != before.bytes) {
            made.error = error ? "Windows error " + std::to_string(error.value()) : "the game was saving; it kept changing";
            std::error_code ignored;
            fs::remove_all(part, ignored);
            continue;
        }
        {
            std::ofstream note(part / kNoteFile, std::ios::binary | std::ios::trunc);
            note << "made=" << Stamp(now) << "\r\nwhy=" << WhyTag(why) << "\r\nvicex=" << kVersion << "\r\nfiles="
                 << before.files.size() << "\r\nbytes=" << before.bytes << "\r\nmark=" << before.mark << "\r\nfrom="
                 << saves.u8string() << "\r\n";
            if (!note.flush()) error = std::make_error_code(std::errc::io_error);
        }
        if (!error) fs::rename(part, copies / name, error);
        if (error) {
            made.error = "Windows error " + std::to_string(error.value());
            std::error_code ignored;
            fs::remove_all(part, ignored);
            continue;
        }
        made.how = Made::How::Copied;
        made.name = name;
        made.files = before.files.size();
        made.bytes = before.bytes;
        made.error.clear();
        for (const std::string& old : TooOld(Copies(copies))) fs::remove_all(copies / old, error);
        return made;
    }
    return made;
}

// ---------- The running game's ----------

Guard::~Guard() {
    {
        std::lock_guard<std::mutex> hold(lock_);
        stop_ = true;
    }
    wake_.notify_all();
    if (thread_.joinable()) thread_.join();
}

void Guard::Start(bool automatic) {
    if (thread_.joinable()) return;
    automatic_ = automatic;
    if (automatic) asked_.push_back(Why::Start);
    thread_ = std::thread([this] { Run(); });
}

void Guard::SetAutomatic(bool on) {
    std::lock_guard<std::mutex> hold(lock_);
    automatic_ = on;
}

void Guard::Ask(Why why) {
    {
        std::lock_guard<std::mutex> hold(lock_);
        if (!thread_.joinable() || (why != Why::Asked && !automatic_)) return;
        if (std::find(asked_.begin(), asked_.end(), why) != asked_.end()) return;
        asked_.push_back(why);
    }
    wake_.notify_all();
}

void Guard::BeforeChange() { Ask(Why::BeforeChange); }
void Guard::CopyNow() { Ask(Why::Asked); }

void Guard::Take(std::vector<std::string>& log, std::vector<std::string>& notices) {
    std::unique_lock<std::mutex> hold(lock_, std::try_to_lock);  // never waits: the next frame asks again
    if (!hold.owns_lock()) return;
    log.insert(log.end(), log_.begin(), log_.end());
    notices.insert(notices.end(), notices_.begin(), notices_.end());
    log_.clear();
    notices_.clear();
}

std::string Guard::Summary() {
    std::lock_guard<std::mutex> hold(lock_);
    if (!looked_) return "Still looking for your saves: try again in a moment";
    if (saves_.empty()) return "ViceX didn't find this game's saves, so there are no copies";
    if (count_ == 0) return "No copies yet: the game hasn't saved, or copies are off";
    // 2026-12-22_153000-start
    return "Copies kept: " + std::to_string(count_) + "; the last: " + newest_.substr(0, 10) + " " + newest_.substr(11, 2) + ":" +
           newest_.substr(13, 2);
}

void Guard::Run() {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    const std::wstring exe = HostProgram();
    const std::string host = HostOf(exe);
    const fs::path copies = CopiesFolder(host, GameEnv);
    std::unique_lock<std::mutex> hold(lock_);
    for (;;) {
        // Looked for each time until found: a new player's game makes the folder later.
        if (saves_.empty()) {
            hold.unlock();
            fs::path found;
            std::vector<std::string> there;
            try {
                found = FindSaves(exe, GameEnv);
                there = Copies(copies);
            } catch (const std::exception&) {
            }
            hold.lock();
            saves_ = found;
            copies_ = copies;
            count_ = there.size();
            newest_ = there.empty() ? std::string() : there.front();
            if (!looked_) log_.push_back(found.empty() ? "Save copies: this game's saves weren't found" : "Save copies: the saves are found (" + host + ")");
            looked_ = true;
        }
        wake_.wait(hold, [this] { return stop_ || !asked_.empty(); });
        if (stop_) return;
        const Why why = asked_.front();
        asked_.erase(asked_.begin());
        const fs::path saves = saves_;
        hold.unlock();
        Made made;
        std::vector<std::string> there;
        try {
            made = Copy(saves, copies, why, std::time(nullptr));
            there = Copies(copies);
        } catch (const std::exception&) {
            made.error = "the folder couldn't be read";
        }
        hold.lock();
        count_ = there.size();
        newest_ = there.empty() ? std::string() : there.front();
        const std::string about = std::string("Save copies (") + WhyTag(why) + "): ";
        switch (made.how) {
            case Made::How::Copied:
                log_.push_back(about + made.name + ", " + std::to_string(made.files) + " files, " + std::to_string(made.bytes / 1024) + " KB");
                if (why == Why::Asked) notices_.push_back("Your saves are copied");
                break;
            case Made::How::Same: log_.push_back(about + "nothing new since " + made.name); break;
            case Made::How::NoSaves:
                log_.push_back(about + "no saves to copy yet");
                if (why == Why::Asked) notices_.push_back("There are no saves to copy yet");
                break;
            case Made::How::Failed:
                log_.push_back(about + "not made: " + made.error);
                notices_.push_back("Your saves couldn't be copied: the reason is in vicex.log");
                break;
        }
    }
}

}  // namespace vicex::gta6::saves
