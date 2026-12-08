// A small log file, vicex\vicex.log, for support. One line per event, with
// the time. It never records paths, names or anything else about the player.
#pragma once

#include <filesystem>
#include <string>

namespace vicex::log {

// Starts the log in this folder. When the file grows past a limit, the old
// one is kept as vicex.log.1 and a new one starts.
void Open(const std::filesystem::path& folder);
void Write(const std::string& line);

}  // namespace vicex::log
