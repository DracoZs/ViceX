#include "pengvin/Fonts.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace vicex::pengvin {

namespace {

void* OpenLibrary(const std::filesystem::path& path) {
#ifdef _WIN32
    return LoadLibraryW(path.c_str());
#else
    return dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
#endif
}

void* Symbol(void* library, const char* name) {
#ifdef _WIN32
    return reinterpret_cast<void*>(GetProcAddress(static_cast<HMODULE>(library), name));
#else
    return dlsym(library, name);
#endif
}

void CloseLibrary(void* library) {
#ifdef _WIN32
    FreeLibrary(static_cast<HMODULE>(library));
#else
    dlclose(library);
#endif
}

template <typename F> bool Get(void* library, const char* name, F& function) {
    function = reinterpret_cast<F>(Symbol(library, name));
    return function != nullptr;
}

// The start of FreeType's public records (freetype.h, ftimage.h), up to what's
// read here. They haven't changed since FreeType 2.0.
struct FtGeneric {
    void* data;
    void (*finalizer)(void*);
};
struct FtBitmap {
    unsigned rows, width;
    int pitch;
    unsigned char* buffer;
    unsigned short grays;
    unsigned char mode, paletteMode;
    void* palette;
};
struct FtSlot {
    void *library, *face, *next;
    unsigned glyph;
    FtGeneric generic;
    long metrics[8], linearAdvance[2], advance[2];
    int format;
    FtBitmap bitmap;
    int left, top;
};
struct FtFace {
    long faces, index, flags, style, glyphs;
    char *family, *styleName;
    int sizes;
    void* availableSizes;
    int charmaps;
    void* charmapList;
    FtGeneric generic;
    long box[4];
    unsigned short unitsPerEm;
    short ascender, descender, height, maxAdvanceWidth, maxAdvanceHeight, underlinePosition, underlineThickness;
    FtSlot* slot;
};
#ifndef _WIN32
static_assert(offsetof(FtFace, unitsPerEm) == 136 && offsetof(FtFace, slot) == 152, "as FreeType lays them out on 64-bit Linux");
static_assert(offsetof(FtSlot, bitmap) == 152 && offsetof(FtSlot, left) == 192, "as FreeType lays them out on 64-bit Linux");
#endif

constexpr long kScalable = 1;                    // FT_FACE_FLAG_SCALABLE
constexpr int kNoScale = 1, kRender = 1 << 2, kNoBitmap = 1 << 3;
constexpr int kLight = 1 << 16;                  // FT_LOAD_TARGET_LIGHT: letters keep their widths
constexpr unsigned char kGray = 2;               // FT_PIXEL_MODE_GRAY
constexpr int kLargest = 256;                    // pixels: nothing in the menu comes near

// Fontconfig's language names: its Chinese is by region.
std::string FontLanguage(std::string code) {
    std::transform(code.begin(), code.end(), code.begin(), [](unsigned char c) { return c == '_' ? '-' : static_cast<char>(std::tolower(c)); });
    if (code == "zh") return "zh-cn";
    return code;
}

}  // namespace

FontSource g_fontSource;

// ---------- Fontconfig ----------

FontLists FindFonts(const std::vector<std::string>& languages, std::string& why) {
    FontLists lists;
#ifdef _WIN32
    (void)languages;
    why = "there's no Fontconfig on Windows";
#else
    void* const library = OpenLibrary("libfontconfig.so.1");
    if (library == nullptr) {
        why = "libfontconfig.so.1 isn't here";
        return lists;
    }
    struct Set {  // FcFontSet
        int count, room;
        void** fonts;
    };
    using Text = const unsigned char*;
    void* (*load)();
    void (*destroyConfig)(void*);
    void* (*create)();
    void (*destroy)(void*);
    int (*addString)(void*, const char*, Text);
    int (*addInteger)(void*, const char*, int);
    int (*substitute)(void*, void*, int);
    void (*defaults)(void*);
    Set* (*sort)(void*, void*, int, void**, int*);
    void (*destroySet)(Set*);
    int (*getString)(const void*, const char*, int, unsigned char**);
    int (*getInteger)(const void*, const char*, int, int*);
    int (*getBool)(const void*, const char*, int, int*);
    int (*getCharSet)(const void*, const char*, int, void**);
    void* (*newCharSet)();
    void (*destroyCharSet)(void*);
    int (*isSubset)(const void*, const void*);
    void* (*unite)(const void*, const void*);
    const bool all =
        Get(library, "FcInitLoadConfigAndFonts", load) && Get(library, "FcConfigDestroy", destroyConfig) &&
        Get(library, "FcPatternCreate", create) && Get(library, "FcPatternDestroy", destroy) &&
        Get(library, "FcPatternAddString", addString) && Get(library, "FcPatternAddInteger", addInteger) &&
        Get(library, "FcConfigSubstitute", substitute) && Get(library, "FcDefaultSubstitute", defaults) &&
        Get(library, "FcFontSort", sort) && Get(library, "FcFontSetDestroy", destroySet) &&
        Get(library, "FcPatternGetString", getString) && Get(library, "FcPatternGetInteger", getInteger) &&
        Get(library, "FcPatternGetBool", getBool) && Get(library, "FcPatternGetCharSet", getCharSet) &&
        Get(library, "FcCharSetCreate", newCharSet) && Get(library, "FcCharSetDestroy", destroyCharSet) &&
        Get(library, "FcCharSetIsSubset", isSubset) && Get(library, "FcCharSetUnion", unite);
    // It stays open: closing it would pull it from under another mod's use.
    void* const config = all ? load() : nullptr;
    if (config == nullptr) {
        why = all ? "Fontconfig has no fonts to offer" : "libfontconfig.so.1 lacks a function ViceX needs";
        return lists;
    }
    const auto text = [](const std::string& s) { return reinterpret_cast<Text>(s.c_str()); };
    for (const std::string& language : languages) {
        void* const wanted = create();
        if (wanted == nullptr) break;
        const std::string family = "sans-serif", code = FontLanguage(language);
        addString(wanted, "family", text(family));
        addString(wanted, "lang", text(code));
        addInteger(wanted, "weight", 80);  // regular
        substitute(config, wanted, 0);     // FcMatchPattern
        defaults(wanted);
        int result = 0;
        Set* const found = sort(config, wanted, 0, nullptr, &result);
        destroy(wanted);
        if (found == nullptr) continue;
        std::vector<FontFile>& list = lists[language];
        void* covered = newCharSet();
        for (int i = 0; i < found->count && covered != nullptr && list.size() < 64; ++i) {
            const void* const font = found->fonts[i];
            unsigned char* file = nullptr;
            int index = 0, yes = 0;
            void* letters = nullptr;
            // Its fixed weights are listed one by one too: "variable" is the
            // same font at whatever weight it starts at, often a thin one.
            if (getBool(font, "variable", 0, &yes) == 0 && yes != 0) continue;
            if (getBool(font, "color", 0, &yes) == 0 && yes != 0) continue;
            if (getBool(font, "scalable", 0, &yes) != 0 || yes == 0) continue;
            if (getString(font, "file", 0, &file) != 0 || file == nullptr || getCharSet(font, "charset", 0, &letters) != 0) continue;
            getInteger(font, "index", 0, &index);
            if (isSubset(letters, covered) != 0) continue;  // nothing the ones before lack
            void* const more = unite(covered, letters);
            destroyCharSet(covered);
            covered = more;
            list.push_back({reinterpret_cast<const char*>(file), index});
        }
        if (covered != nullptr) destroyCharSet(covered);
        destroySet(found);
    }
    destroyConfig(config);
    if (lists.empty()) why = "Fontconfig found no fonts";
#endif
    return lists;
}

// ---------- FreeType ----------

struct Fonts::FreeType {
    void* library = nullptr;
    void* instance = nullptr;
    int (*start)(void**) = nullptr;
    int (*finish)(void*) = nullptr;
    int (*open)(void*, const char*, long, FtFace**) = nullptr;
    int (*close)(FtFace*) = nullptr;
    int (*size)(FtFace*, long, long, unsigned, unsigned) = nullptr;
    unsigned (*index)(FtFace*, unsigned long) = nullptr;
    int (*load)(FtFace*, unsigned, std::int32_t) = nullptr;
    std::vector<FtFace*> faces;
    std::vector<long> sizes;  // each face's, in 64ths of a pixel

    ~FreeType() {
        for (FtFace* face : faces) close(face);
        if (instance != nullptr) finish(instance);
        if (library != nullptr) CloseLibrary(library);
    }
};

Fonts::Fonts() = default;
Fonts::~Fonts() = default;

bool Fonts::Open(const std::filesystem::path& library, std::string& why) {
    auto ft = std::make_unique<FreeType>();
    ft->library = OpenLibrary(library);
    if (ft->library == nullptr) {
        why = library.u8string() + " isn't here";
        return false;
    }
    if (!Get(ft->library, "FT_Init_FreeType", ft->start) || !Get(ft->library, "FT_Done_FreeType", ft->finish) ||
        !Get(ft->library, "FT_New_Face", ft->open) || !Get(ft->library, "FT_Done_Face", ft->close) ||
        !Get(ft->library, "FT_Set_Char_Size", ft->size) || !Get(ft->library, "FT_Get_Char_Index", ft->index) ||
        !Get(ft->library, "FT_Load_Glyph", ft->load) || ft->start(&ft->instance) != 0) {
        ft->instance = nullptr;
        why = "FreeType didn't start";
        return false;
    }
    freetype_ = std::move(ft);
    return true;
}

void Fonts::Use(std::vector<FontFile> files) {
    files_ = std::move(files);
    letters_.clear();
}

int Fonts::Face(const FontFile& file) {
    if (const auto it = opened_.find(file); it != opened_.end()) return it->second;
    FtFace* face = nullptr;
    int number = -1;
    if (freetype_->open(freetype_->instance, file.path.c_str(), file.index, &face) == 0 && face != nullptr) {
        if ((face->flags & kScalable) != 0 && face->unitsPerEm != 0) {
            number = static_cast<int>(freetype_->faces.size());
            freetype_->faces.push_back(face);
            freetype_->sizes.push_back(0);
        } else {
            freetype_->close(face);
        }
    }
    return opened_[file] = number;
}

const Letter& Fonts::Find(char32_t c) {
    if (const auto it = letters_.find(c); it != letters_.end()) return it->second;
    Letter letter;
    if (freetype_ != nullptr) {
        for (const FontFile& file : files_) {
            const int number = Face(file);
            if (number < 0) continue;
            FtFace* const face = freetype_->faces[static_cast<std::size_t>(number)];
            const unsigned glyph = freetype_->index(face, c);
            if (glyph == 0 || freetype_->load(face, glyph, kNoScale | kNoBitmap) != 0) continue;
            letter = {number, glyph, static_cast<float>(face->slot->metrics[4]) / static_cast<float>(face->unitsPerEm)};
            break;
        }
    }
    return letters_[c] = letter;
}

bool Fonts::Render(const Letter& letter, float pixels, Bitmap& out) {
    out = {};
    if (letter.face < 0 || freetype_ == nullptr) return false;
    FtFace* const face = freetype_->faces[static_cast<std::size_t>(letter.face)];
    long& size = freetype_->sizes[static_cast<std::size_t>(letter.face)];
    const long wanted = std::lround(std::clamp(pixels, 4.0f, static_cast<float>(kLargest)) * 64.0f);
    if (size != wanted) {
        if (freetype_->size(face, 0, wanted, 72, 72) != 0) return false;
        size = wanted;
    }
    if (freetype_->load(face, letter.glyph, kRender | kNoBitmap | kLight) != 0) return false;
    const FtSlot& slot = *face->slot;
    const FtBitmap& bitmap = slot.bitmap;
    if (bitmap.rows == 0 || bitmap.width == 0) return true;  // a space
    if (bitmap.mode != kGray || bitmap.buffer == nullptr || bitmap.rows > kLargest * 4 || bitmap.width > kLargest * 4) return false;
    out.width = static_cast<int>(bitmap.width);
    out.height = static_cast<int>(bitmap.rows);
    out.left = slot.left;
    out.top = slot.top;
    out.coverage.resize(static_cast<std::size_t>(out.width) * static_cast<std::size_t>(out.height));
    for (int y = 0; y < out.height; ++y) {
        // A negative pitch goes up from the last row.
        const std::ptrdiff_t row = bitmap.pitch >= 0 ? y : y - (out.height - 1);
        std::copy_n(bitmap.buffer + row * bitmap.pitch, out.width, out.coverage.begin() + static_cast<std::ptrdiff_t>(y) * out.width);
    }
    return true;
}

}  // namespace vicex::pengvin
