// SHA-256 (FIPS 180-4), to check a download against the SHA256SUMS.txt a
// GTA Hub release carries and a payload's files against the list inside it.
// Streaming, so a large file is hashed as it's read. No Windows code.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace vicex::launcher {

class Sha256 {
public:
    Sha256();
    void Add(const void* data, std::size_t size);
    std::array<std::uint8_t, 32> Finish();
    // Lowercase hex of the whole of `data`.
    static std::string Hex(const std::vector<std::uint8_t>& data);
    static std::string ToHex(const std::array<std::uint8_t, 32>& digest);

private:
    void Block(const std::uint8_t* block);
    std::array<std::uint32_t, 8> h_{};
    std::array<std::uint8_t, 64> buffer_{};
    std::size_t used_ = 0;
    std::uint64_t length_ = 0;
};

// The lines of a SHA256SUMS.txt ("<64 hex>  <name>", or "<hex> *<name>"):
// file name -> lowercase hex. Lines that don't fit are skipped; a name that
// shows up twice with different sums makes the whole list invalid (empty).
std::map<std::string, std::string> ParseSha256Sums(const std::string& text);

}  // namespace vicex::launcher
