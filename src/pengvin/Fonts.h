// The fonts of the player's own Linux, for what PengVIn's font can't write: it
// has English letters and a few signs, and puts a "?" in place of any other.
//
// Fontconfig says which fonts there are for each language and FreeType draws
// their letters. Every desktop Linux has both, so ViceX brings neither: it
// opens them when it starts, and without them the menu stays in English.
#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace vicex::pengvin {

struct FontFile {
    std::string path;
    long index = 0;  // which font of the file, as Fontconfig and FreeType count them
    bool operator<(const FontFile& o) const { return path != o.path ? path < o.path : index < o.index; }
};

// For each language code, its fonts: the best first, then the ones that add letters.
using FontLists = std::map<std::string, std::vector<FontFile>>;

// Asks Fontconfig. It can take a moment, so it isn't for the game's threads.
// Empty when there's no Fontconfig; `why` then says so.
FontLists FindFonts(const std::vector<std::string>& languages, std::string& why);

// Where the fonts and FreeType come from. The tests, on Windows, put others.
struct FontSource {
    std::filesystem::path freetype = "libfreetype.so.6";
    FontLists (*find)(const std::vector<std::string>&, std::string&) = FindFonts;
};
extern FontSource g_fontSource;

struct Letter {
    int face = -1;  // no font has it
    unsigned glyph = 0;
    float advance = 0.0f;  // in heights of the text
};

struct Bitmap {
    int width = 0, height = 0, left = 0, top = 0;  // `top` above the baseline
    std::vector<std::uint8_t> coverage;
};

class Fonts {
public:
    Fonts();
    ~Fonts();
    Fonts(const Fonts&) = delete;
    Fonts& operator=(const Fonts&) = delete;

    bool Open(const std::filesystem::path& library, std::string& why);
    void Use(std::vector<FontFile> files);  // from here on, these, in this order
    const Letter& Find(char32_t c);
    bool Render(const Letter& letter, float pixels, Bitmap& out);

private:
    struct FreeType;
    int Face(const FontFile& file);

    std::unique_ptr<FreeType> freetype_;
    std::vector<FontFile> files_;
    std::map<FontFile, int> opened_;  // -1: it wouldn't open
    std::unordered_map<char32_t, Letter> letters_;
};

}  // namespace vicex::pengvin
