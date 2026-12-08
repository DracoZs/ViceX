#include "launcher/PeFile.h"

#include <cstdint>
#include <set>

namespace vicex::launcher {

namespace {

class Reader {
public:
    explicit Reader(const Bytes& bytes) : bytes_(bytes) {}

    bool Fits(std::uint64_t at, std::uint64_t count) const {
        return at <= bytes_.size() && count <= bytes_.size() - at;
    }
    std::uint32_t U16(std::uint64_t at) const {
        return static_cast<std::uint32_t>(bytes_[at]) | (static_cast<std::uint32_t>(bytes_[at + 1]) << 8);
    }
    std::uint32_t U32(std::uint64_t at) const { return U16(at) | (U16(at + 2) << 16); }

    // A text ending in a zero byte, or false if the file ends first.
    bool Text(std::uint64_t at, std::string& text) const {
        text.clear();
        for (std::uint64_t i = at; i < bytes_.size(); ++i) {
            if (bytes_[i] == 0) return true;
            text.push_back(static_cast<char>(bytes_[i]));
        }
        return false;
    }

private:
    const Bytes& bytes_;
};

// The section table of a PE32+ file, to turn addresses into file offsets.
struct Pe {
    bool ok = false;
    bool dll = false;
    std::uint64_t optional = 0;
    std::uint32_t optionalSize = 0;
    std::uint64_t sectionTable = 0;
    std::uint32_t sections = 0;

    bool ToFile(const Reader& in, std::uint32_t rva, std::uint64_t& offset) const {
        for (std::uint32_t i = 0; i < sections; ++i) {
            const std::uint64_t header = sectionTable + static_cast<std::uint64_t>(i) * 40;
            const std::uint32_t virtualSize = in.U32(header + 8);
            const std::uint32_t address = in.U32(header + 12);
            const std::uint32_t rawSize = in.U32(header + 16);
            const std::uint32_t rawOffset = in.U32(header + 20);
            const std::uint32_t size = virtualSize > rawSize ? virtualSize : rawSize;
            if (rva >= address && rva - address < size) {
                if (rva - address >= rawSize) return false;
                offset = static_cast<std::uint64_t>(rawOffset) + (rva - address);
                return true;
            }
        }
        return false;
    }
    // Data directory `index` (2 = resources), as an address and size.
    bool Directory(const Reader& in, std::uint32_t index, std::uint32_t& rva, std::uint32_t& size) const {
        const std::uint32_t count = in.U32(optional + 108);
        if (index >= count || 112 + 8 * (index + 1) > optionalSize) return false;
        rva = in.U32(optional + 112 + 8 * index);
        size = in.U32(optional + 116 + 8 * index);
        return rva != 0;
    }
};

Pe OpenPe(const Bytes& file, const Reader& in) {
    Pe pe;
    if (!in.Fits(0, 64) || file[0] != 'M' || file[1] != 'Z') return pe;
    const std::uint64_t at = in.U32(0x3C);
    if (!in.Fits(at, 24) || in.U32(at) != 0x00004550u) return pe;
    if (in.U16(at + 4) != 0x8664) return pe;
    pe.sections = in.U16(at + 6);
    pe.optionalSize = in.U16(at + 20);
    pe.dll = (in.U16(at + 22) & 0x2000) != 0;
    pe.optional = at + 24;
    if (pe.optionalSize < 120 || !in.Fits(pe.optional, pe.optionalSize) || in.U16(pe.optional) != 0x20Bu) return pe;
    pe.sectionTable = pe.optional + pe.optionalSize;
    if (!in.Fits(pe.sectionTable, static_cast<std::uint64_t>(pe.sections) * 40)) return pe;
    pe.ok = true;
    return pe;
}

// Walks one level of the resource tree: the entry with numeric `id` (or the
// first entry when `id` is 0xFFFFFFFF). Gives the entry's offset field.
bool ResourceEntry(const Reader& in, std::uint64_t base, std::uint64_t directory, std::uint32_t id,
                   std::uint32_t& value) {
    if (!in.Fits(directory, 16)) return false;
    const std::uint32_t named = in.U16(directory + 12);
    const std::uint32_t numbered = in.U16(directory + 14);
    const std::uint32_t total = named + numbered;
    if (total > 4096 || !in.Fits(directory + 16, static_cast<std::uint64_t>(total) * 8)) return false;
    for (std::uint32_t i = 0; i < total; ++i) {
        const std::uint64_t entry = directory + 16 + static_cast<std::uint64_t>(i) * 8;
        const std::uint32_t name = in.U32(entry);
        if (id == 0xFFFFFFFFu || ((name & 0x80000000u) == 0 && name == id)) {
            value = in.U32(entry + 4);
            (void)base;
            return true;
        }
    }
    return false;
}

}  // namespace

ExeInfo ReadExeInfo(const Bytes& file) {
    ExeInfo info;
    const Reader in(file);
    const Pe pe = OpenPe(file, in);
    if (!pe.ok || pe.dll) return info;
    info.exe64 = true;
    Bytes version;
    if (FindPeResource(file, 16, 1, version) && version.size() >= 92) {
        // VS_VERSIONINFO: "VS_VERSION_INFO" in UTF-16, then VS_FIXEDFILEINFO,
        // which starts with its signature 0xFEEF04BD.
        for (std::size_t i = 0; i + 52 <= version.size(); i += 4) {
            const Reader v(version);
            if (v.U32(i) == 0xFEEF04BDu) {
                const std::uint32_t ms = v.U32(i + 8);
                const std::uint32_t ls = v.U32(i + 12);
                info.fileVersion = std::to_string(ms >> 16) + "." + std::to_string(ms & 0xFFFF) + "." +
                                   std::to_string(ls >> 16) + "." + std::to_string(ls & 0xFFFF);
                break;
            }
        }
    }
    return info;
}

bool FindPeResource(const Bytes& file, std::uint32_t type, std::uint32_t id, Bytes& out) {
    out.clear();
    const Reader in(file);
    const Pe pe = OpenPe(file, in);
    if (!pe.ok) return false;
    std::uint32_t rva = 0;
    std::uint32_t size = 0;
    if (!pe.Directory(in, 2, rva, size)) return false;
    std::uint64_t root = 0;
    if (!pe.ToFile(in, rva, root)) return false;
    // Type, then name or id, then language: three levels of directories.
    std::uint32_t value = 0;
    if (!ResourceEntry(in, root, root, type, value) || (value & 0x80000000u) == 0) return false;
    if (!ResourceEntry(in, root, root + (value & 0x7FFFFFFFu), id, value) || (value & 0x80000000u) == 0) return false;
    if (!ResourceEntry(in, root, root + (value & 0x7FFFFFFFu), 0xFFFFFFFFu, value) || (value & 0x80000000u) != 0) {
        return false;
    }
    const std::uint64_t dataEntry = root + value;
    if (!in.Fits(dataEntry, 16)) return false;
    const std::uint32_t dataRva = in.U32(dataEntry);
    const std::uint32_t dataSize = in.U32(dataEntry + 4);
    std::uint64_t at = 0;
    if (dataSize == 0 || dataSize > 256u * 1024u * 1024u || !pe.ToFile(in, dataRva, at) || !in.Fits(at, dataSize)) {
        return false;
    }
    out.assign(file.begin() + static_cast<std::ptrdiff_t>(at), file.begin() + static_cast<std::ptrdiff_t>(at + dataSize));
    return true;
}

DllCheck CheckDll64(const Bytes& file, const std::vector<std::string>& exports, std::string& missing) {
    missing.clear();
    const Reader in(file);

    // DOS header, then the PE header it points to.
    if (!in.Fits(0, 64) || file[0] != 'M' || file[1] != 'Z') return DllCheck::NotDll64;
    const std::uint64_t pe = in.U32(0x3C);
    if (!in.Fits(pe, 24) || in.U32(pe) != 0x00004550u) return DllCheck::NotDll64;  // "PE\0\0"
    const std::uint32_t machine = in.U16(pe + 4);
    const std::uint32_t sections = in.U16(pe + 6);
    const std::uint32_t optionalSize = in.U16(pe + 20);
    const std::uint32_t characteristics = in.U16(pe + 22);
    constexpr std::uint32_t kAmd64 = 0x8664;
    constexpr std::uint32_t kIsDll = 0x2000;
    if (machine != kAmd64 || (characteristics & kIsDll) == 0) return DllCheck::NotDll64;

    // The PE32+ optional header, and its first data directory: the exports.
    const std::uint64_t optional = pe + 24;
    if (optionalSize < 120 || !in.Fits(optional, optionalSize) || in.U16(optional) != 0x20Bu) {
        return DllCheck::NotDll64;
    }
    const std::uint32_t directories = in.U32(optional + 108);
    const std::uint32_t exportRva = directories > 0 ? in.U32(optional + 112) : 0;

    const std::uint64_t sectionTable = optional + optionalSize;
    if (!in.Fits(sectionTable, static_cast<std::uint64_t>(sections) * 40)) return DllCheck::NotDll64;
    // Where an address in the loaded DLL is in the file.
    auto toFile = [&](std::uint32_t rva, std::uint64_t& offset) {
        for (std::uint32_t i = 0; i < sections; ++i) {
            const std::uint64_t header = sectionTable + static_cast<std::uint64_t>(i) * 40;
            const std::uint32_t virtualSize = in.U32(header + 8);
            const std::uint32_t address = in.U32(header + 12);
            const std::uint32_t rawSize = in.U32(header + 16);
            const std::uint32_t rawOffset = in.U32(header + 20);
            const std::uint32_t size = virtualSize > rawSize ? virtualSize : rawSize;
            if (rva >= address && rva - address < size) {
                if (rva - address >= rawSize) return false;  // in memory only, not in the file
                offset = static_cast<std::uint64_t>(rawOffset) + (rva - address);
                return true;
            }
        }
        return false;
    };

    std::set<std::string> exported;
    if (exportRva != 0) {
        std::uint64_t directory = 0;
        if (!toFile(exportRva, directory) || !in.Fits(directory, 40)) return DllCheck::NotDll64;
        const std::uint32_t names = in.U32(directory + 24);
        const std::uint32_t namesRva = in.U32(directory + 32);
        std::uint64_t list = 0;
        if (names > 0 && (!toFile(namesRva, list) || !in.Fits(list, static_cast<std::uint64_t>(names) * 4))) {
            return DllCheck::NotDll64;
        }
        for (std::uint32_t i = 0; i < names; ++i) {
            std::uint64_t at = 0;
            std::string name;
            if (toFile(in.U32(list + static_cast<std::uint64_t>(i) * 4), at) && in.Text(at, name)) {
                exported.insert(name);
            }
        }
    }
    for (const auto& name : exports) {
        if (exported.count(name) == 0) {
            missing = name;
            return DllCheck::Missing;
        }
    }
    return DllCheck::Ok;
}

}  // namespace vicex::launcher
