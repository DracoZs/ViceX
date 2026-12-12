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
std::uintmax_t g_bytes = 0;  // vicex.log's size, as written since Open

std::string Timestamp() {
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    char text[32];
    std::strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", &local);
    return text;
}

// The current file becomes vicex.log.1 (the one before goes). Under g_mutex.
void Rotate() {
    std::error_code error;
    auto old = g_file;
    old += ".1";
    std::filesystem::remove(old, error);
    std::filesystem::rename(g_file, old, error);
    g_bytes = 0;
}

}  // namespace

void Open(const std::filesystem::path& folder) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (folder.empty()) return;
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    g_file = folder / "vicex.log";
    g_bytes = std::filesystem::exists(g_file, error) ? std::filesystem::file_size(g_file, error) : 0;
    if (error) g_bytes = 0;
    if (g_bytes > kMaxBytes) Rotate();
}

void Write(const std::string& line) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_file.empty()) return;
    // A long session rotates too, so the file never grows far past the limit.
    if (g_bytes > 2 * kMaxBytes) Rotate();
    const std::string text = Timestamp() + "  " + line + "\r\n";
    std::ofstream file(g_file, std::ios::binary | std::ios::app);
    if (file && file.write(text.data(), static_cast<std::streamsize>(text.size()))) g_bytes += text.size();
}

}  // namespace vicex::log
