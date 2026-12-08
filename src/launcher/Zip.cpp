#include "launcher/Zip.h"

#include <array>
#include <cctype>
#include <utility>

namespace vicex::launcher {

namespace {

std::uint32_t Read16(const Bytes& bytes, std::size_t at) {
    return static_cast<std::uint32_t>(bytes[at]) | (static_cast<std::uint32_t>(bytes[at + 1]) << 8);
}

std::uint32_t Read32(const Bytes& bytes, std::size_t at) {
    return Read16(bytes, at) | (Read16(bytes, at + 2) << 16);
}

// True if `count` bytes from `at` are inside `bytes`, without overflowing.
bool Fits(const Bytes& bytes, std::uint64_t at, std::uint64_t count) {
    return at <= bytes.size() && count <= bytes.size() - at;
}

bool SameName(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

std::string BaseName(const std::string& path) {
    const std::size_t slash = path.find_last_of("/\\");
    return slash == std::string::npos ? path : path.substr(slash + 1);
}

// --- Inflate, after Mark Adler's puff.c: canonical Huffman codes, decoded a
// bit at a time. Slow next to zlib, but small, and fast enough for a DLL. ---

constexpr int kMaxBits = 15;

class BitReader {
public:
    BitReader(const std::uint8_t* data, std::size_t size) : data_(data), size_(size) {}

    // The next `count` bits (0 to 16), first bit lowest. False at the end of the data.
    bool Bits(int count, std::uint32_t& value) {
        std::uint32_t buffer = buffer_;
        while (available_ < count) {
            if (position_ == size_) return false;
            buffer |= static_cast<std::uint32_t>(data_[position_++]) << available_;
            available_ += 8;
        }
        buffer_ = buffer >> count;
        available_ -= count;
        value = buffer & ((1u << count) - 1u);
        return true;
    }

    // Stored blocks start on a byte boundary.
    void SkipToByte() {
        buffer_ = 0;
        available_ = 0;
    }

    bool Byte(std::uint8_t& value) {
        if (position_ == size_) return false;
        value = data_[position_++];
        return true;
    }

private:
    const std::uint8_t* data_;
    std::size_t size_;
    std::size_t position_ = 0;
    std::uint32_t buffer_ = 0;
    int available_ = 0;
};

struct Huffman {
    std::array<std::uint16_t, kMaxBits + 1> count{};  // how many codes of each length
    std::array<std::uint16_t, 288> symbol{};          // the symbols, in code order
};

// Builds a code from the bit length of each symbol. False if the lengths ask
// for more codes than fit; a code with unused room is allowed, and decoding
// fails only if the data uses it.
bool Build(Huffman& code, const std::uint8_t* lengths, int symbols) {
    code.count.fill(0);
    for (int i = 0; i < symbols; ++i) ++code.count[lengths[i]];
    if (code.count[0] == symbols) return true;  // no codes: Decode always fails
    int left = 1;
    for (int length = 1; length <= kMaxBits; ++length) {
        left <<= 1;
        left -= code.count[static_cast<std::size_t>(length)];
        if (left < 0) return false;
    }
    std::array<std::uint16_t, kMaxBits + 1> offsets{};
    for (int length = 1; length < kMaxBits; ++length) {
        offsets[static_cast<std::size_t>(length) + 1] =
            static_cast<std::uint16_t>(offsets[static_cast<std::size_t>(length)] + code.count[static_cast<std::size_t>(length)]);
    }
    for (int i = 0; i < symbols; ++i) {
        if (lengths[i] != 0) code.symbol[offsets[lengths[i]]++] = static_cast<std::uint16_t>(i);
    }
    return true;
}

// The next symbol, or -1 if the data ends or uses a code that doesn't exist.
int Decode(BitReader& in, const Huffman& code) {
    int bits = 0;   // the bits read so far
    int first = 0;  // the first code of the current length
    int index = 0;  // where that length's symbols start
    for (int length = 1; length <= kMaxBits; ++length) {
        std::uint32_t bit = 0;
        if (!in.Bits(1, bit)) return -1;
        bits |= static_cast<int>(bit);
        const int count = code.count[static_cast<std::size_t>(length)];
        if (bits - count < first) return code.symbol[static_cast<std::size_t>(index + (bits - first))];
        index += count;
        first = (first + count) << 1;
        bits <<= 1;
    }
    return -1;
}

constexpr std::array<std::uint16_t, 29> kLengthBase = {3,  4,  5,  6,  7,  8,  9,  10, 11,  13,  15,  17,  19,  23, 27,
                                                       31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
constexpr std::array<std::uint8_t, 29> kLengthExtra = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2,
                                                       2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
constexpr std::array<std::uint16_t, 30> kDistanceBase = {1,    2,    3,    4,    5,    7,     9,     13,    17,  25,
                                                         33,   49,   65,   97,   129,  193,   257,   385,   513, 769,
                                                         1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
constexpr std::array<std::uint8_t, 30> kDistanceExtra = {0, 0, 0, 0, 1, 1, 2, 2,  3,  3,  4,  4,  5,  5,  6,
                                                         6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

// The literals, lengths and distances of one Huffman-coded block.
bool Codes(BitReader& in, const Huffman& lengths, const Huffman& distances, std::size_t limit, Bytes& out) {
    for (;;) {
        int symbol = Decode(in, lengths);
        if (symbol < 0) return false;
        if (symbol < 256) {
            if (out.size() == limit) return false;
            out.push_back(static_cast<std::uint8_t>(symbol));
            continue;
        }
        if (symbol == 256) return true;  // end of block
        symbol -= 257;
        if (symbol >= 29) return false;
        std::uint32_t extra = 0;
        if (!in.Bits(kLengthExtra[static_cast<std::size_t>(symbol)], extra)) return false;
        const std::size_t length = kLengthBase[static_cast<std::size_t>(symbol)] + extra;

        symbol = Decode(in, distances);
        if (symbol < 0 || symbol >= 30) return false;
        if (!in.Bits(kDistanceExtra[static_cast<std::size_t>(symbol)], extra)) return false;
        const std::size_t distance = kDistanceBase[static_cast<std::size_t>(symbol)] + extra;

        if (distance > out.size() || length > limit - out.size()) return false;
        const std::size_t from = out.size() - distance;
        for (std::size_t i = 0; i < length; ++i) out.push_back(out[from + i]);  // may overlap what it writes
    }
}

bool Stored(BitReader& in, std::size_t limit, Bytes& out) {
    in.SkipToByte();
    std::array<std::uint8_t, 4> header{};
    for (auto& byte : header) {
        if (!in.Byte(byte)) return false;
    }
    const std::size_t length = header[0] | (header[1] << 8);
    const std::size_t check = header[2] | (header[3] << 8);
    if (length != (~check & 0xFFFFu) || length > limit - out.size()) return false;
    for (std::size_t i = 0; i < length; ++i) {
        std::uint8_t byte = 0;
        if (!in.Byte(byte)) return false;
        out.push_back(byte);
    }
    return true;
}

bool Fixed(BitReader& in, std::size_t limit, Bytes& out) {
    static const auto codes = [] {
        std::array<std::uint8_t, 288> lengths{};
        for (std::size_t i = 0; i < 288; ++i) lengths[i] = static_cast<std::uint8_t>(i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8);
        std::array<std::uint8_t, 30> distanceLengths{};
        distanceLengths.fill(5);
        std::array<Huffman, 2> built;
        Build(built[0], lengths.data(), 288);
        Build(built[1], distanceLengths.data(), 30);
        return built;
    }();
    return Codes(in, codes[0], codes[1], limit, out);
}

bool Dynamic(BitReader& in, std::size_t limit, Bytes& out) {
    std::uint32_t literalCount = 0;
    std::uint32_t distanceCount = 0;
    std::uint32_t codeCount = 0;
    if (!in.Bits(5, literalCount) || !in.Bits(5, distanceCount) || !in.Bits(4, codeCount)) return false;
    literalCount += 257;
    distanceCount += 1;
    codeCount += 4;
    if (literalCount > 286 || distanceCount > 30) return false;

    // The code that the code lengths themselves are written with.
    static constexpr std::array<std::uint8_t, 19> kOrder = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
    std::array<std::uint8_t, 320> lengths{};
    for (std::uint32_t i = 0; i < codeCount; ++i) {
        std::uint32_t length = 0;
        if (!in.Bits(3, length)) return false;
        lengths[kOrder[i]] = static_cast<std::uint8_t>(length);
    }
    Huffman lengthCode;
    if (!Build(lengthCode, lengths.data(), 19)) return false;

    const std::uint32_t total = literalCount + distanceCount;
    std::uint32_t index = 0;
    lengths.fill(0);
    while (index < total) {
        const int symbol = Decode(in, lengthCode);
        if (symbol < 0) return false;
        if (symbol < 16) {
            lengths[index++] = static_cast<std::uint8_t>(symbol);
            continue;
        }
        std::uint8_t repeat = 0;
        std::uint32_t times = 0;
        if (symbol == 16) {
            if (index == 0) return false;
            repeat = lengths[index - 1];
            if (!in.Bits(2, times)) return false;
            times += 3;
        } else if (symbol == 17) {
            if (!in.Bits(3, times)) return false;
            times += 3;
        } else {
            if (!in.Bits(7, times)) return false;
            times += 11;
        }
        if (index + times > total) return false;
        while (times-- > 0) lengths[index++] = repeat;
    }
    if (lengths[256] == 0) return false;  // no end-of-block code

    Huffman literals;
    Huffman distances;
    if (!Build(literals, lengths.data(), static_cast<int>(literalCount)) ||
        !Build(distances, lengths.data() + literalCount, static_cast<int>(distanceCount))) {
        return false;
    }
    return Codes(in, literals, distances, limit, out);
}

}  // namespace

std::uint32_t Crc32(const std::uint8_t* data, std::size_t size) {
    static const auto table = [] {
        std::array<std::uint32_t, 256> built{};
        for (std::uint32_t i = 0; i < 256; ++i) {
            std::uint32_t value = i;
            for (int bit = 0; bit < 8; ++bit) value = (value & 1u) ? 0xEDB88320u ^ (value >> 1) : value >> 1;
            built[i] = value;
        }
        return built;
    }();
    std::uint32_t crc = 0xFFFFFFFFu;
    for (std::size_t i = 0; i < size; ++i) crc = table[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
    return crc ^ 0xFFFFFFFFu;
}

bool Inflate(const std::uint8_t* data, std::size_t size, std::size_t expectedSize, Bytes& out) {
    out.clear();
    if (expectedSize > kMaxUnpackedSize) return false;
    out.reserve(expectedSize);
    BitReader in(data, size);
    std::uint32_t last = 0;
    do {
        std::uint32_t type = 0;
        if (!in.Bits(1, last) || !in.Bits(2, type)) return false;
        bool ok = false;
        switch (type) {
            case 0: ok = Stored(in, expectedSize, out); break;
            case 1: ok = Fixed(in, expectedSize, out); break;
            case 2: ok = Dynamic(in, expectedSize, out); break;
            default: return false;
        }
        if (!ok) return false;
    } while (last == 0);
    return out.size() == expectedSize;
}

namespace {

// One entry of the central directory, with everything needed to unpack it.
struct CentralEntry {
    std::string name;  // as stored: '/' or '\\' separators, folders included
    std::uint32_t flags;
    std::uint32_t method;
    std::uint32_t crc;
    std::uint32_t packedSize;
    std::uint32_t size;
    std::uint32_t local;  // offset of the local header
};

// Reads every entry of the central directory. Found when the listing is
// complete; the entries themselves are checked when they're unpacked.
ZipResult ListEntries(const Bytes& zip, std::vector<CentralEntry>& out) {
    // The end-of-directory record: 22 bytes, then a comment of up to 64 KB.
    constexpr std::size_t kEndSize = 22;
    if (zip.size() < kEndSize) return ZipResult::NotAZip;
    const std::size_t lowest = zip.size() - kEndSize > 0xFFFFu ? zip.size() - kEndSize - 0xFFFFu : 0;
    std::size_t end = zip.size() - kEndSize;
    while (Read32(zip, end) != 0x06054B50u) {
        if (end == lowest) return ZipResult::NotAZip;
        --end;
    }
    const std::uint32_t entries = Read16(zip, end + 10);
    const std::uint32_t directorySize = Read32(zip, end + 12);
    const std::uint32_t directory = Read32(zip, end + 16);
    if (entries == 0xFFFFu || directory == 0xFFFFFFFFu) return ZipResult::Unsupported;  // Zip64
    if (static_cast<std::uint64_t>(directory) + directorySize > end) return ZipResult::Damaged;

    std::size_t at = directory;
    for (std::uint32_t i = 0; i < entries; ++i) {
        if (!Fits(zip, at, 46) || Read32(zip, at) != 0x02014B50u) return ZipResult::Damaged;
        CentralEntry entry;
        entry.flags = Read16(zip, at + 8);
        entry.method = Read16(zip, at + 10);
        entry.crc = Read32(zip, at + 16);
        entry.packedSize = Read32(zip, at + 20);
        entry.size = Read32(zip, at + 24);
        const std::uint32_t nameLength = Read16(zip, at + 28);
        const std::uint32_t extraLength = Read16(zip, at + 30);
        const std::uint32_t commentLength = Read16(zip, at + 32);
        entry.local = Read32(zip, at + 42);
        if (!Fits(zip, at + 46, nameLength)) return ZipResult::Damaged;
        entry.name.assign(reinterpret_cast<const char*>(zip.data() + at + 46), nameLength);
        at += 46 + nameLength + extraLength + commentLength;
        out.push_back(std::move(entry));
    }
    return ZipResult::Found;
}

// Unpacks one central-directory entry into `out`.
ZipResult UnpackEntry(const Bytes& zip, const CentralEntry& entry, Bytes& out) {
    if ((entry.flags & 1u) != 0) return ZipResult::Unsupported;  // encrypted
    if (entry.method != 0 && entry.method != 8) return ZipResult::Unsupported;
    if (entry.packedSize == 0xFFFFFFFFu || entry.size == 0xFFFFFFFFu) return ZipResult::Unsupported;
    if (entry.size > kMaxUnpackedSize) return ZipResult::TooBig;
    if (!Fits(zip, entry.local, 30) || Read32(zip, entry.local) != 0x04034B50u) return ZipResult::Damaged;
    const std::uint64_t start =
        static_cast<std::uint64_t>(entry.local) + 30 + Read16(zip, entry.local + 26) + Read16(zip, entry.local + 28);
    if (!Fits(zip, start, entry.packedSize)) return ZipResult::Damaged;

    Bytes data;
    const std::uint8_t* packed = zip.data() + start;
    if (entry.method == 0) {
        if (entry.packedSize != entry.size) return ZipResult::Damaged;
        data.assign(packed, packed + entry.size);
    } else if (!Inflate(packed, entry.packedSize, entry.size, data)) {
        return ZipResult::Damaged;
    }
    if (Crc32(data.data(), data.size()) != entry.crc) return ZipResult::Damaged;
    out = std::move(data);
    return ZipResult::Found;
}

// A zip entry name as a safe relative path with '/' separators, or false.
// Folder entries (ending in '/') are reported through `isFolder` instead.
bool SafeZipPath(const std::string& name, bool& isFolder, std::string& out) {
    isFolder = !name.empty() && name.back() == '/';
    if (name.empty() || isFolder) return false;
    out = name;
    for (char& c : out) {
        if (c == '\\') c = '/';
    }
    if (out.front() == '/' || out.find(':') != std::string::npos) return false;
    std::size_t start = 0;
    for (;;) {
        const std::size_t slash = out.find('/', start);
        const std::string part = out.substr(start, slash == std::string::npos ? slash : slash - start);
        if (part.empty() || part == "." || part == "..") return false;
        if (slash == std::string::npos) break;
        start = slash + 1;
    }
    return true;
}

}  // namespace

ZipResult ExtractFromZip(const Bytes& zip, const std::string& fileName, Bytes& out) {
    std::vector<CentralEntry> entries;
    const ZipResult listed = ListEntries(zip, entries);
    if (listed != ZipResult::Found) return listed;
    for (const CentralEntry& entry : entries) {
        if (!SameName(BaseName(entry.name), fileName)) continue;
        return UnpackEntry(zip, entry, out);
    }
    return ZipResult::NotInZip;
}

ZipAllResult ExtractZipAll(const Bytes& zip, std::vector<ZipEntry>& out) {
    out.clear();
    std::vector<CentralEntry> entries;
    const ZipResult listed = ListEntries(zip, entries);
    if (listed != ZipResult::Found) {
        return listed == ZipResult::NotAZip ? ZipAllResult::NotAZip : ZipAllResult::Damaged;
    }
    if (entries.size() > kMaxZipEntries) return ZipAllResult::TooMany;

    std::uint64_t total = 0;
    for (const CentralEntry& entry : entries) {
        bool isFolder = false;
        std::string path;
        if (!SafeZipPath(entry.name, isFolder, path)) {
            if (isFolder) continue;
            return ZipAllResult::BadPath;
        }
        Bytes data;
        const ZipResult unpacked = UnpackEntry(zip, entry, data);
        if (unpacked == ZipResult::TooBig) return ZipAllResult::TooBig;
        if (unpacked != ZipResult::Found) return ZipAllResult::Damaged;
        total += data.size();
        if (total > kMaxZipTotalSize) return ZipAllResult::TooBig;
        out.push_back({std::move(path), std::move(data)});
    }
    return ZipAllResult::Ok;
}

}  // namespace vicex::launcher
