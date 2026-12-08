// Player settings as plain "key=value" lines, so the file is easy to read and
// edit by hand. Missing or broken values fall back to defaults.
#pragma once

#include <map>
#include <string>

namespace vicex {

class Settings {
public:
    static Settings Parse(const std::string& text);
    std::string Serialize() const;

    bool Has(const std::string& key) const { return values_.count(key) != 0; }
    std::string GetString(const std::string& key, const std::string& fallback) const;
    bool GetBool(const std::string& key, bool fallback) const;
    int GetInt(const std::string& key, int fallback) const;

    void SetString(const std::string& key, const std::string& value);
    void SetBool(const std::string& key, bool value);
    void SetInt(const std::string& key, int value);

private:
    std::map<std::string, std::string> values_;
};

}  // namespace vicex
