// The launcher's only connection to the internet: reading GTA Hub's release
// lists and downloading release files. Behind an interface so the update
// logic is tested with a fake (tests/update_tests.cpp) and the real one
// against a local server (tests/update_integration_test.cpp).
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>

namespace vicex::launcher {

struct HttpResponse {
    int status = 0;        // 200, 404...; 0 when there was no answer
    std::string body;
    bool offline = false;  // no connection at all (DNS, no route, refused)
    std::string error;     // for the log, when status is 0
};

struct DownloadResult {
    bool ok = false;
    bool cancelled = false;
    bool offline = false;
    int status = 0;
    std::string error;
};

// Called with bytes so far and the total (0 if unknown). Return false to
// cancel the download.
using Progress = std::function<bool(std::uint64_t done, std::uint64_t total)>;

class Http {
public:
    virtual ~Http() = default;
    // GET, keeping at most `limit` bytes of the body (more: an error).
    virtual HttpResponse Get(const std::string& url, std::uint64_t limit) = 0;
    // Downloads `url` into `file`. Writes `file`.part as it goes and resumes
    // from it when the server allows; renames it to `file` only once all of
    // it arrived. Refuses bodies over `limit`.
    virtual DownloadResult Download(const std::string& url, const std::filesystem::path& file, std::uint64_t limit,
                                    const Progress& progress) = 0;
};

}  // namespace vicex::launcher
