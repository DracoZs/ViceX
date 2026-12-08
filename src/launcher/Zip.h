// Takes one file out of a zip archive held in memory: enough for the launcher
// to unpack ScriptHookV.dll from the zip its author publishes. It reads the
// entries every zip tool writes (stored and deflated) and checks each against
// its CRC-32. No Windows code, so it's tested anywhere (tests/launcher_tests.cpp).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace vicex::launcher {

using Bytes = std::vector<std::uint8_t>;

enum class ZipResult {
    Found,
    NotAZip,      // no zip directory at the end: not a zip, or cut short
    NotInZip,     // no entry with that name
    Unsupported,  // encrypted, Zip64, or packed with something other than deflate
    Damaged,      // the entry doesn't unpack, or doesn't match its CRC-32
    TooBig,       // bigger than kMaxUnpackedSize
};

// The biggest file ExtractFromZip unpacks, so a broken or hostile zip can't
// make the launcher allocate without limit.
constexpr std::size_t kMaxUnpackedSize = 64u * 1024u * 1024u;

// Finds the first entry whose file name, without its folders, is `fileName`
// (ignoring ASCII case) and unpacks it into `out`.
ZipResult ExtractFromZip(const Bytes& zip, const std::string& fileName, Bytes& out);

// One file inside a zip, with its full path (folders included, '/' separators).
struct ZipEntry {
    std::string path;
    Bytes data;
};

enum class ZipAllResult {
    Ok,
    NotAZip,    // no zip directory at the end
    Damaged,    // the directory or an entry doesn't unpack, or fails its CRC-32
    BadPath,    // an entry name isn't a safe relative path
    TooBig,     // an entry or the whole archive is over the limits
    TooMany,    // more entries than kMaxZipEntries
};

// The most entries ExtractZipAll unpacks.
constexpr std::size_t kMaxZipEntries = 4096;
// The most bytes ExtractZipAll unpacks in total.
constexpr std::uint64_t kMaxZipTotalSize = 512ull * 1024ull * 1024ull;

// Unpacks every file entry of the zip into `out`, keeping folder structure.
// Folder entries (names ending in '/') are skipped. Entry names must be safe
// relative paths: no '..', no drive or root, no empty parts.
ZipAllResult ExtractZipAll(const Bytes& zip, std::vector<ZipEntry>& out);

// Unpacks raw deflate data (RFC 1951) that must come to exactly
// `expectedSize` bytes. False if the data is damaged or the size differs.
bool Inflate(const std::uint8_t* data, std::size_t size, std::size_t expectedSize, Bytes& out);

std::uint32_t Crc32(const std::uint8_t* data, std::size_t size);

}  // namespace vicex::launcher
