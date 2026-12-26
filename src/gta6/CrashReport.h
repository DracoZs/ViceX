// What happened when the last game crashed, told when ViceX next starts.
//
// While a game runs, vicex\session.txt holds what a report needs: versions,
// the other mods loaded and the options used, each written before it runs.
// The hosts (VODKA, larp, darner) write their own record of a crash, with
// the process it happened in, to crashes.log beside the saves folder. A
// session whose process has a record there crashed; what ViceX says comes
// from both. Without a record it only says a game ended early when it ended
// before two minutes of play (SafeStart.h), and never that it crashed.
//
// The report (vicex\last-crash.txt) has names of files, never their folders,
// and nothing about the player. Nothing is sent anywhere.
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace vicex::gta6::crash {

constexpr const char* kSessionFile = "session.txt";
constexpr const char* kReportFile = "last-crash.txt";

// After the host's name in a session where the game was the process's exe
// (Darner Native).
constexpr const char* kNativeMark = " (Native)";

struct Session {
    unsigned long process = 0;
    long long started = 0;     // unix time
    long long playing = 0;     // seconds of play, as last written
    std::string vicex, host;
    std::vector<std::string> mods;  // file names of the other mods loaded
    std::vector<std::string> used;  // the last options used, oldest first
    std::vector<std::string> on;    // options left on in settings.ini
};

// A record in the host's crashes.log.
struct Record {
    long long at = 0;
    unsigned long process = 0;
    std::string what;                 // "unhandled exception 0xc0000005 at x.dll+0x1 (read 0x0...)"
    std::vector<std::string> frames;  // "x.dll+0x1", the innermost first
};

enum class Where { Game, ViceX, OtherMod, Graphics, Host, Windows, Unknown };

struct Verdict {
    Where where = Where::Unknown;
    std::string module;    // the file it happened in
    bool viceXUnder = false;  // ViceX's code was running it
};

struct Report {
    Session session;
    bool recorded = false;  // the host wrote what happened
    Record record;
    Verdict verdict;
    std::string Notice() const;  // one line for the player
    std::string Text() const;    // the report
};

Session ReadSession(const std::string& text);
// The last record of that process, not older than the session.
bool FindRecord(const std::string& crashesLog, unsigned long process, long long since, Record& record);
// `native`: the game ran as the process's exe, so what is in it is the game's.
Verdict Judge(const Record& record, const std::vector<std::string>& mods, bool native = false);

// The session file of the running game.
class Keeper {
public:
    // Reads what the last session left, and starts this one's file. True when
    // the last one crashed or, with `endedEarly`, ended before it was stable.
    bool Begin(const std::filesystem::path& folder, const std::filesystem::path& crashesLog, const Session& now,
               bool endedEarly, Report& last);
    void Mods(const std::vector<std::string>& mods);
    void Used(const std::string& option);
    void Playing(long long seconds);

private:
    void Add(const std::string& line);
    std::filesystem::path file_;
    std::size_t lines_ = 0;
};

// The file names of the mods this process has loaded from the folder `mods`, ViceX's own aside.
std::vector<std::string> LoadedMods(const std::filesystem::path& mods);

}  // namespace vicex::gta6::crash
