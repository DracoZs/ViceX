#include "gta6/Log.h"

#include <cstdint>
#include <ctime>
#include <fstream>
#include <mutex>

namespace vicex::log {

namespace {

constexpr std::uintmax_t kMaxBytes = 256 * 1024;  // then rotate to vicex.log.1

std::mutex g_mutex;
std::filesystem::path g_file;

std::string Timestamp() {
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    char text[32];
    std::strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", &local);
    return text;
}

}  // namespace

void Open(const std::filesystem::path& folder) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (folder.empty()) return;
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    g_file = folder / "vicex.log";
    if (std::filesystem::exists(g_file, error) && std::filesystem::file_size(g_file, error) > kMaxBytes) {
        const auto old = folder / "vicex.log.1";
        std::filesystem::remove(old, error);
        std::filesystem::rename(g_file, old, error);
    }
}

void Write(const std::string& line) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_file.empty()) return;
    std::ofstream file(g_file, std::ios::binary | std::ios::app);
    if (file) file << Timestamp() << "  " << line << "\r\n";
}

}  // namespace vicex::log
