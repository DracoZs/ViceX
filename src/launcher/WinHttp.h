// Http on Windows, through WinHTTP (part of Windows): HTTPS with Windows'
// own certificate checks and proxy settings, no secrets, a plain
// ViceX-Launcher/<version> user agent and nothing about the player.
#pragma once

#include "launcher/Net.h"

namespace vicex::launcher {

class WinHttp final : public Http {
public:
    explicit WinHttp(std::string userAgent);
    ~WinHttp() override;
    WinHttp(const WinHttp&) = delete;
    WinHttp& operator=(const WinHttp&) = delete;

    HttpResponse Get(const std::string& url, std::uint64_t limit) override;
    DownloadResult Download(const std::string& url, const std::filesystem::path& file, std::uint64_t limit,
                            const Progress& progress) override;

private:
    void* session_ = nullptr;
};

}  // namespace vicex::launcher
