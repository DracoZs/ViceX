// For ViceX's developer tools only (tools/dev/vicex-inject.cpp, tested by tests/inject_test.cpp): finds a game
// build's running process and loads a DLL into it with the standard Windows loader (LoadLibraryW in a thread
// started in the game), with nothing hidden: the DLL appears in the game's module list, like one the game
// loaded itself. Players don't get this: they install ViceX as a mod with installer\install.bat, and the
// build loads it from its mods folder.
#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace vicex::dev {

enum class LoadResult {
    Loaded,
    AccessDenied,  // the game runs with more rights than the tool
    Failed,        // Windows couldn't load it, or it unloaded itself
};

struct GameProcess {
    unsigned long id = 0;
    std::filesystem::path exe;  // full path of the game's .exe
};

// A game build: its process names and the prefix of the game module it maps once the game is in.
struct Build {
    const char* key;
    std::vector<std::string> exeNames;
    std::vector<std::string> modulePrefixes;
};
// darner, larp or vodka; nullptr for anything else.
const Build* BuildByKey(const std::string& key);

// The milliseconds the game's window has to be up before loading into it: the game starts its systems right
// after it shows.
constexpr unsigned long kSettleMs = 3000;

// A running process named one of `exeNames` (case-insensitive). When `modulePrefixes` isn't empty, one that
// already maps a module starting with one of them wins (the host's own window before the game starts, say).
std::optional<GameProcess> FindProcess(const std::vector<std::string>& exeNames,
                                       const std::vector<std::string>& modulePrefixes = {});
bool IsRunning(unsigned long processId);
// Whether the process shows a visible top-level window.
bool HasWindow(unsigned long processId);
bool HasModule(unsigned long processId, const std::string& fileName);
bool HasModulePrefix(unsigned long processId, const std::vector<std::string>& prefixes);
LoadResult LoadModule(unsigned long processId, const std::filesystem::path& file);

// The player's own folder (%USERPROFILE%).
std::filesystem::path UserFolder();
// The folder this program is in.
std::filesystem::path ExecutableFolder();

}  // namespace vicex::dev
