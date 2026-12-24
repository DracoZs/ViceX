// The menu's language. Everything is written in English in the code (and the
// settings keep English names); the menu translates what it shows as it draws
// it, from the tables in LangData.cpp and the files in vicex\lang. Text with
// no translation shows as is.
#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace vicex::lang {

enum class Language { English, French, Spanish, Russian, Chinese, German };
inline constexpr int kLanguageCount = 6;  // the languages built into ViceX

// Each language's name in itself, in the order of Language: English first,
// then the languages added by files (LoadFolder).
const std::vector<std::string>& Names();
int Count();  // kLanguageCount plus the languages added by files

// Translation files, one a language, named by its code: fr.txt, es.txt,
// ru.txt, zh.txt, de.txt fix or add to the built-in ones; any other code
// (it.txt, pt.txt...) adds a language. A file is UTF-8 text:
//   # a comment
//   language: Italiano
//   God mode = Modalità dio
//   {} spawned = {} generato
// "language:" names a new language. Each other line is the English text, " = "
// and its translation; "{}" holes must match. Call before the menu is built.
// Returns what to log: each file loaded and each line skipped.
std::vector<std::string> LoadFolder(const std::filesystem::path& folder);
std::vector<std::string> LoadFile(const std::string& code, const std::string& text);
// A language's code (its file's name), and the language with a code or -1:
// what the settings keep, as another file added moves the numbers.
const char* Code(int language);
int Find(const std::string& code);
void ClearLoaded();  // back to the built-in languages only (for the tests)

void Set(int language);  // out of range: English
int Current();

// The text in the current language. A whole match first; then the tables'
// patterns, where "{}" stands for a part that's translated on its own (like
// "{} spawned" or "Teleported to {}").
std::string Tr(const std::string& english);

// How many entries the tables have for a language (for the tests).
std::size_t EntryCount(int language);

}  // namespace vicex::lang
