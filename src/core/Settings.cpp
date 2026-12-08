#include "core/Settings.h"

#include <cctype>
#include <cstdlib>

namespace vicex {

namespace {

std::string Trim(const std::string& text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin]))) ++begin;
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) --end;
    return text.substr(begin, end - begin);
}

std::string Lower(std::string text) {
    for (char& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return text;
}

}  // namespace

Settings Settings::Parse(const std::string& text) {
    Settings settings;
    std::size_t start = 0;
    while (start <= text.size()) {
        std::size_t end = text.find('\n', start);
        if (end == std::string::npos) end = text.size();
        const std::string line = Trim(text.substr(start, end - start));
        start = end + 1;

        if (line.empty() || line[0] == '#' || line[0] == ';') continue;
        const std::size_t equals = line.find('=');
        if (equals == std::string::npos) continue;
        const std::string key = Trim(line.substr(0, equals));
        if (!key.empty()) settings.values_[key] = Trim(line.substr(equals + 1));
    }
    return settings;
}

std::string Settings::Serialize() const {
    std::string text = "# ViceX settings. You can edit this file while the game is closed.\n";
    for (const auto& [key, value] : values_) text += key + "=" + value + "\n";
    return text;
}

std::string Settings::GetString(const std::string& key, const std::string& fallback) const {
    const auto it = values_.find(key);
    return it == values_.end() ? fallback : it->second;
}

bool Settings::GetBool(const std::string& key, bool fallback) const {
    const std::string value = Lower(GetString(key, ""));
    if (value == "1" || value == "true" || value == "yes" || value == "on") return true;
    if (value == "0" || value == "false" || value == "no" || value == "off") return false;
    return fallback;
}

int Settings::GetInt(const std::string& key, int fallback) const {
    const std::string value = GetString(key, "");
    if (value.empty()) return fallback;
    char* end = nullptr;
    const long number = std::strtol(value.c_str(), &end, 10);
    if (end == value.c_str() || *end != '\0') return fallback;
    return static_cast<int>(number);
}

void Settings::SetString(const std::string& key, const std::string& value) { values_[key] = value; }

void Settings::SetBool(const std::string& key, bool value) { values_[key] = value ? "true" : "false"; }

void Settings::SetInt(const std::string& key, int value) { values_[key] = std::to_string(value); }

}  // namespace vicex
