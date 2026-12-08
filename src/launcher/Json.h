// A small JSON reader and writer: enough for GTA Hub's release lists and the
// launcher's own state file. Strict (RFC 8259) and bounded: text over
// kMaxJsonSize or nested deeper than kMaxJsonDepth is refused, so a broken
// or hostile answer can't exhaust memory or the stack. No Windows code.
#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace vicex::launcher {

constexpr std::size_t kMaxJsonSize = 8u * 1024u * 1024u;
constexpr int kMaxJsonDepth = 64;

class Json {
public:
    enum class Type { Null, Bool, Number, String, Array, Object };

    Json() = default;
    static Json Bool(bool value);
    static Json Number(double value);
    static Json String(std::string value);
    static Json Array();
    static Json Object();

    Type type() const { return type_; }
    bool IsNull() const { return type_ == Type::Null; }
    bool IsObject() const { return type_ == Type::Object; }
    bool IsArray() const { return type_ == Type::Array; }
    bool IsString() const { return type_ == Type::String; }

    // Typed reads; a value of another type gives the fallback.
    bool AsBool(bool fallback = false) const { return type_ == Type::Bool ? bool_ : fallback; }
    double AsNumber(double fallback = 0.0) const { return type_ == Type::Number ? number_ : fallback; }
    const std::string& AsString() const;  // "" unless a string

    // Arrays.
    const std::vector<Json>& Items() const { return items_; }
    void Push(Json value);

    // Objects. Get gives a null Json when the key is missing.
    const Json& Get(const std::string& key) const;
    bool Has(const std::string& key) const { return members_.count(key) != 0; }
    void Set(const std::string& key, Json value);
    const std::map<std::string, Json>& Members() const { return members_; }

    // Compact JSON text, keys in sorted order.
    std::string Dump() const;

private:
    Type type_ = Type::Null;
    bool bool_ = false;
    double number_ = 0.0;
    std::string string_;
    std::vector<Json> items_;
    std::map<std::string, Json> members_;
};

// Parses `text`. Nothing if it isn't valid JSON or is over the limits;
// `error` then says where.
std::optional<Json> ParseJson(const std::string& text, std::string* error = nullptr);

}  // namespace vicex::launcher
