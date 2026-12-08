// Builds zips in memory for the launcher's tests: stored (not deflated)
// entries, which every zip reader accepts.
#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "launcher/Zip.h"

namespace vicex::launcher::testing {

inline void Put16(Bytes& bytes, std::size_t at, std::uint32_t value) {
    bytes[at] = static_cast<std::uint8_t>(value);
    bytes[at + 1] = static_cast<std::uint8_t>(value >> 8);
}

inline void Put32(Bytes& bytes, std::size_t at, std::uint32_t value) {
    Put16(bytes, at, value & 0xFFFFu);
    Put16(bytes, at + 2, value >> 16);
}

// A zip with stored entries, written here.
inline Bytes StoredZip(const std::vector<std::pair<std::string, Bytes>>& entries, std::uint32_t flags = 0) {
    Bytes zip;
    Bytes directory;
    for (const auto& [name, data] : entries) {
        const std::uint32_t crc = Crc32(data.data(), data.size());
        const auto offset = static_cast<std::uint32_t>(zip.size());
        Bytes local(30);
        Put32(local, 0, 0x04034B50u);
        Put16(local, 6, flags);
        Put32(local, 14, crc);
        Put32(local, 18, static_cast<std::uint32_t>(data.size()));
        Put32(local, 22, static_cast<std::uint32_t>(data.size()));
        Put16(local, 26, static_cast<std::uint32_t>(name.size()));
        zip.insert(zip.end(), local.begin(), local.end());
        zip.insert(zip.end(), name.begin(), name.end());
        zip.insert(zip.end(), data.begin(), data.end());

        Bytes central(46);
        Put32(central, 0, 0x02014B50u);
        Put16(central, 8, flags);
        Put32(central, 16, crc);
        Put32(central, 20, static_cast<std::uint32_t>(data.size()));
        Put32(central, 24, static_cast<std::uint32_t>(data.size()));
        Put16(central, 28, static_cast<std::uint32_t>(name.size()));
        Put32(central, 42, offset);
        directory.insert(directory.end(), central.begin(), central.end());
        directory.insert(directory.end(), name.begin(), name.end());
    }
    const auto start = static_cast<std::uint32_t>(zip.size());
    zip.insert(zip.end(), directory.begin(), directory.end());
    Bytes end(22);
    Put32(end, 0, 0x06054B50u);
    Put16(end, 8, static_cast<std::uint32_t>(entries.size()));
    Put16(end, 10, static_cast<std::uint32_t>(entries.size()));
    Put32(end, 12, static_cast<std::uint32_t>(directory.size()));
    Put32(end, 16, start);
    zip.insert(zip.end(), end.begin(), end.end());
    return zip;
}

}  // namespace vicex::launcher::testing
