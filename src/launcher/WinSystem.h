// The launcher's System on Windows: processes, windows, services, files and
// loading a DLL into the game. Loading uses the standard Windows loader
// (LoadLibraryW in a thread started in the game), with nothing hidden: the DLL
// appears in the game's module list, like one the game loaded itself.
#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "launcher/Flow.h"
#include "launcher/resource.h"

namespace vicex::launcher {

class WinSystem final : public System {
public:
    bool FileExists(const std::filesystem::path& file) override;
    std::optional<GameProcess> FindProcess(const std::vector<std::string>& exeNames,
                                           const std::vector<std::string>& modulePrefixes = {}) override;
    bool IsRunning(unsigned long processId) override;
    bool HasWindow(unsigned long processId) override;
    std::string RunningAntiCheat(const GameProfile& game) override;
    bool HasModule(unsigned long processId, const std::string& fileName) override;
    bool HasModulePrefix(unsigned long processId, const std::vector<std::string>& prefixes) override;
    LoadResult LoadModule(unsigned long processId, const std::filesystem::path& file) override;

    std::filesystem::path DownloadsFolder() override;
    std::filesystem::path UserFolder() override;
    bool LoadPayload(Bytes& zip) override;
    std::vector<FileEntry> ListFiles(const std::filesystem::path& folder) override;
    bool LoadBytes(const std::filesystem::path& file, Bytes& bytes) override;
    bool SaveBytes(const std::filesystem::path& file, const Bytes& bytes) override;
    void CopyDownloadMark(const std::filesystem::path& from, const std::filesystem::path& to) override;
};

// Opens a host's start script, or its exe, in `folder`, with `vars` added to
// the environment of what it starts and of nothing else. False when Windows
// refused.
bool StartScript(const std::filesystem::path& script, const std::filesystem::path& folder,
                 const std::vector<std::pair<std::string, std::string>>& vars);

// The folder ViceX.exe is in.
std::filesystem::path ExecutableFolder();

// The time now, on FileEntry::createdMs's clock.
std::int64_t UnixNowMs();

}  // namespace vicex::launcher
