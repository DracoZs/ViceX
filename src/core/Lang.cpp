#include "core/Lang.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <unordered_map>

#include "core/LangData.h"

namespace vicex::lang {

namespace {

struct Pattern {
    std::string english;
    std::vector<std::string> parts;  // the English text around each "{}"
    std::string translated;          // with a "{}" for each, in the same order
    std::size_t fixed = 0;           // how many letters the parts have
};

std::vector<std::string> SplitHoles(const std::string& text) {
    std::vector<std::string> parts;
    std::size_t start = 0;
    for (std::size_t hole = text.find("{}"); hole != std::string::npos; hole = text.find("{}", start)) {
        parts.push_back(text.substr(start, hole - start));
        start = hole + 2;
    }
    parts.push_back(text.substr(start));
    return parts;
}

struct Table {
    bool built = false;
    std::unordered_map<std::string, std::string> exact;
    std::vector<Pattern> patterns;
    std::unordered_map<std::string, std::string> cache;  // what Tr gave before
};

constexpr std::size_t kCacheLimit = 4096;  // dynamic text (counts, names) shouldn't grow it for ever
constexpr int kMaxDepth = 3;

constexpr const char* kCodes[kLanguageCount] = {"en", "fr", "es", "ru", "zh", "de"};
constexpr int kMostLanguages = 32;

struct Loaded {
    std::string code;
    std::vector<std::pair<std::string, std::string>> entries;  // English, translation
};

int g_language = 0;
std::vector<std::string> g_names = {"English", "Français", "Español", "Русский", "中文", "Deutsch"};
std::vector<Loaded> g_loaded = std::vector<Loaded>(kLanguageCount);  // one per language in g_names
std::vector<Table> g_tables = std::vector<Table>(kLanguageCount);

std::size_t Holes(const std::string& text) {
    std::size_t count = 0;
    for (std::size_t at = text.find("{}"); at != std::string::npos; at = text.find("{}", at + 2)) ++count;
    return count;
}

void Add(Table& table, const std::string& en, const std::string& translated) {
    if (en.find("{}") == std::string::npos) {
        table.exact[en] = translated;
        return;
    }
    Pattern pattern{en, SplitHoles(en), translated, 0};
    for (const auto& part : pattern.parts) pattern.fixed += part.size();
    for (auto& old : table.patterns) {
        if (old.english == en) {
            old = std::move(pattern);
            return;
        }
    }
    table.patterns.push_back(std::move(pattern));
}

Table& TableFor(int language) {
    Table& table = g_tables[static_cast<std::size_t>(language)];
    if (table.built) return table;
    table.built = true;
    for (std::size_t i = 0; language < kLanguageCount && i < data::kRowCount; ++i) {
        const char* english = data::kRows[i].text[0];
        const char* translated = data::kRows[i].text[language];
        if (english == nullptr || translated == nullptr || *translated == '\0') continue;
        Add(table, english, translated);
    }
    for (const auto& [en, translated] : g_loaded[static_cast<std::size_t>(language)].entries) {
        Add(table, en, translated);
    }
    return table;
}

std::string Trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

// The parts of text that fill the pattern's holes, or nothing if it doesn't fit.
bool Match(const Pattern& pattern, const std::string& text, std::vector<std::string>& holes) {
    const auto& parts = pattern.parts;
    const std::string& first = parts.front();
    const std::string& last = parts.back();
    if (text.size() <= pattern.fixed) return false;
    if (text.compare(0, first.size(), first) != 0) return false;
    if (text.compare(text.size() - last.size(), last.size(), last) != 0) return false;
    holes.clear();
    std::size_t at = first.size();
    const std::size_t end = text.size() - last.size();
    for (std::size_t i = 1; i + 1 < parts.size(); ++i) {
        const std::size_t found = text.find(parts[i], at + 1);  // each hole holds something
        if (found == std::string::npos || found + parts[i].size() > end) return false;
        holes.push_back(text.substr(at, found - at));
        at = found + parts[i].size();
    }
    if (end <= at) return false;
    holes.push_back(text.substr(at, end - at));
    return true;
}

std::string Lookup(Table& table, const std::string& text, int depth) {
    if (const auto it = table.exact.find(text); it != table.exact.end()) return it->second;
    if (depth >= kMaxDepth) return text;
    const Pattern* best = nullptr;
    std::vector<std::string> holes, bestHoles;
    for (const auto& pattern : table.patterns) {
        if (best != nullptr && pattern.fixed <= best->fixed) continue;
        if (!Match(pattern, text, holes)) continue;
        best = &pattern;
        bestHoles = holes;
    }
    if (best == nullptr) return text;
    std::string result;
    std::size_t start = 0, used = 0;
    for (std::size_t hole = best->translated.find("{}"); hole != std::string::npos;
         hole = best->translated.find("{}", start)) {
        result += best->translated.substr(start, hole - start);
        if (used < bestHoles.size()) result += Lookup(table, bestHoles[used++], depth + 1);
        start = hole + 2;
    }
    result += best->translated.substr(start);
    return result;
}

}  // namespace

const std::vector<std::string>& Names() { return g_names; }

int Count() { return static_cast<int>(g_names.size()); }

const char* Code(int language) {
    if (language < 0 || language >= Count()) return kCodes[0];
    return language < kLanguageCount ? kCodes[language] : g_loaded[static_cast<std::size_t>(language)].code.c_str();
}

int Find(const std::string& code) {
    for (int i = 0; i < Count(); ++i) {
        if (code == Code(i)) return i;
    }
    return -1;
}

std::vector<std::string> LoadFile(const std::string& rawCode, const std::string& text) {
    std::vector<std::string> notes;
    std::string code = rawCode;
    std::transform(code.begin(), code.end(), code.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (code == "en" || code == "template") return notes;  // English needs no translation
    int language = Find(code);
    Loaded file{code, {}};
    std::string name;
    std::istringstream lines(text.compare(0, 3, "\xEF\xBB\xBF") == 0 ? text.substr(3) : text);
    std::string line;
    for (int number = 1; std::getline(lines, line); ++number) {
        line = Trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (line.rfind("language:", 0) == 0) {
            name = Trim(line.substr(9));
            continue;
        }
        if (line.size() >= 2 && line.compare(line.size() - 2, 2, " =") == 0) continue;  // not translated yet
        const auto split = line.find(" = ");
        if (split == std::string::npos) {
            notes.push_back("lang\\" + code + ".txt line " + std::to_string(number) + ": no \" = \", skipped");
            continue;
        }
        const std::string en = Trim(line.substr(0, split));
        const std::string translated = Trim(line.substr(split + 3));
        if (en.empty() || translated.empty()) continue;  // not translated yet
        if (Holes(en) != Holes(translated)) {
            notes.push_back("lang\\" + code + ".txt line " + std::to_string(number) + ": its {} don't match, skipped");
            continue;
        }
        file.entries.emplace_back(en, translated);
    }
    if (language < 0) {
        if (Count() >= kMostLanguages) {
            notes.push_back("lang\\" + code + ".txt: too many languages, skipped");
            return notes;
        }
        language = Count();
        g_names.push_back(name.empty() ? code : name);
        g_loaded.push_back({code, {}});
        g_tables.emplace_back();
    }
    auto& loaded = g_loaded[static_cast<std::size_t>(language)];
    loaded.entries.insert(loaded.entries.end(), file.entries.begin(), file.entries.end());
    g_tables[static_cast<std::size_t>(language)] = Table{};  // rebuilt with the file next time
    notes.push_back("Language " + g_names[static_cast<std::size_t>(language)] + " (lang\\" + code + ".txt): " +
                    std::to_string(file.entries.size()) + " texts");
    return notes;
}

std::vector<std::string> LoadFolder(const std::filesystem::path& folder) {
    std::vector<std::string> notes;
    std::error_code error;
    if (!std::filesystem::is_directory(folder, error)) return notes;
    std::vector<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(folder, error)) {
        if (entry.is_regular_file(error) && entry.path().extension() == ".txt") files.push_back(entry.path());
    }
    std::sort(files.begin(), files.end());  // the same order on every start
    for (const auto& path : files) {
        std::ifstream file(path, std::ios::binary);
        std::ostringstream text;
        text << file.rdbuf();
        for (auto& note : LoadFile(path.stem().string(), text.str())) notes.push_back(std::move(note));
    }
    return notes;
}

void ClearLoaded() {
    g_names.resize(kLanguageCount);
    g_loaded.assign(kLanguageCount, Loaded{});
    g_tables.assign(kLanguageCount, Table{});
    if (g_language >= kLanguageCount) g_language = 0;
}

void Set(int language) { g_language = language >= 0 && language < Count() ? language : 0; }

int Current() { return g_language; }

std::string Tr(const std::string& english) {
    if (g_language == 0 || english.empty()) return english;
    Table& table = TableFor(g_language);
    if (const auto it = table.cache.find(english); it != table.cache.end()) return it->second;
    std::string result = Lookup(table, english, 0);
    if (table.cache.size() >= kCacheLimit) table.cache.clear();
    table.cache.emplace(english, result);
    return result;
}

std::size_t EntryCount(int language) {
    if (language <= 0 || language >= Count()) return 0;
    const Table& table = TableFor(language);
    return table.exact.size() + table.patterns.size();
}

}  // namespace vicex::lang
