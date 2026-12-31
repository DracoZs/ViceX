// Copies of the game's saves, made before ViceX can change anything in them:
// when ViceX starts, before the first option that changes the save once it
// was saved again, and whenever the player asks. They go in
// %LOCALAPPDATA%\ViceX\save-copies\<host>, outside the mods folder, so
// updating or removing ViceX leaves them alone. Putting one back is
// installer\restore-save.bat's job, with the game closed: the running game
// would write over it. The game's own files are only ever read here.
#pragma once

#include <condition_variable>
#include <ctime>
#include <filesystem>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace vicex::gta6::saves {

constexpr const char* kNoteFile = "copy.txt";  // inside each copy: where it's from, when and why
constexpr std::size_t kKeepNewest = 6;         // automatic copies kept, whatever their day
constexpr int kKeepDays = 7;                   // and the newest of each of the last days

enum class Why { Start, BeforeChange, Asked };
const char* WhyTag(Why why);

using Env = std::function<std::wstring(const wchar_t*)>;  // a variable's value, empty when it isn't set

// "vodka", "larp", "darner" or "other", from the name of the game's exe (HostProgram, Host.h). Two engines or
// editions with saves of their own have two names: "bogdy-nvidia", "suspect-native".
std::string HostOf(const std::filesystem::path& exe);
// The folder the host keeps the game's saves in; empty when there's none yet.
std::filesystem::path FindSaves(const std::filesystem::path& exe, const Env& env);
// Where the copies of that host's saves go.
std::filesystem::path CopiesFolder(const std::string& host, const Env& env);

// What a save folder holds: names, sizes and times. The same text, the same saves.
// `<name>.new` folders are left out: the game is still writing those.
struct Listing {
    std::vector<std::filesystem::path> files;  // relative
    unsigned long long bytes = 0;
    std::string mark;
};
Listing List(const std::filesystem::path& saves);

struct Made {
    enum class How { Copied, Same, NoSaves, Failed } how = How::Failed;
    std::string name;   // the copy's folder
    std::string error;  // Failed: what went wrong, with no paths in it
    std::size_t files = 0;
    unsigned long long bytes = 0;
};
// Copies `saves` to a new folder in `copies`. An automatic copy is skipped
// (Same) when the newest one already holds these saves.
Made Copy(const std::filesystem::path& saves, const std::filesystem::path& copies, Why why, std::time_t now);

// The copies there are, newest first.
std::vector<std::string> Copies(const std::filesystem::path& copies);
// Of those names, the automatic ones to delete now.
std::vector<std::string> TooOld(const std::vector<std::string>& newestFirst);

// The saves of the running game, copied on a thread of its own.
class Guard {
public:
    ~Guard();
    // Looks for the saves, and copies them when `automatic`.
    void Start(bool automatic);
    void SetAutomatic(bool on);
    void BeforeChange();  // an option that changes the save is about to run
    void CopyNow();
    // What was done since the last call: lines for the log and notices for the player.
    void Take(std::vector<std::string>& log, std::vector<std::string>& notices);
    std::string Summary();  // how many copies there are and when the last was made

private:
    void Run();
    void Ask(Why why);

    std::mutex lock_;
    std::condition_variable wake_;
    std::thread thread_;
    std::vector<Why> asked_;
    std::vector<std::string> log_, notices_;
    std::filesystem::path saves_, copies_;
    std::size_t count_ = 0;
    std::string newest_;
    bool automatic_ = true, stop_ = false, looked_ = false;
};

}  // namespace vicex::gta6::saves
