#include "launcher/Json.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace vicex::launcher {

Json Json::Bool(bool value) {
    Json j;
    j.type_ = Type::Bool;
    j.bool_ = value;
    return j;
}

Json Json::Number(double value) {
    Json j;
    j.type_ = Type::Number;
    j.number_ = value;
    return j;
}

Json Json::String(std::string value) {
    Json j;
    j.type_ = Type::String;
    j.string_ = std::move(value);
    return j;
}

Json Json::Array() {
    Json j;
    j.type_ = Type::Array;
    return j;
}

Json Json::Object() {
    Json j;
    j.type_ = Type::Object;
    return j;
}

const std::string& Json::AsString() const {
    static const std::string empty;
    return type_ == Type::String ? string_ : empty;
}

void Json::Push(Json value) {
    if (type_ != Type::Array) *this = Array();
    items_.push_back(std::move(value));
}

const Json& Json::Get(const std::string& key) const {
    static const Json null;
    if (type_ != Type::Object) return null;
    const auto found = members_.find(key);
    return found == members_.end() ? null : found->second;
}

void Json::Set(const std::string& key, Json value) {
    if (type_ != Type::Object) *this = Object();
    members_[key] = std::move(value);
}

namespace {

void DumpString(const std::string& s, std::string& out) {
    out += '"';
    for (unsigned char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            default:
                if (c < 0x20) {
                    char hex[8];
                    std::snprintf(hex, sizeof(hex), "\\u%04x", c);
                    out += hex;
                } else {
                    out += static_cast<char>(c);
                }
        }
    }
    out += '"';
}

void DumpValue(const Json& j, std::string& out) {
    switch (j.type()) {
        case Json::Type::Null: out += "null"; break;
        case Json::Type::Bool: out += j.AsBool() ? "true" : "false"; break;
        case Json::Type::Number: {
            const double v = j.AsNumber();
            if (!std::isfinite(v)) {
                out += "null";
            } else if (v == std::floor(v) && std::fabs(v) < 9e15) {
                out += std::to_string(static_cast<long long>(v));
            } else {
                char text[40];
                std::snprintf(text, sizeof(text), "%.17g", v);
                out += text;
            }
            break;
        }
        case Json::Type::String: DumpString(j.AsString(), out); break;
        case Json::Type::Array: {
            out += '[';
            bool first = true;
            for (const Json& item : j.Items()) {
                if (!first) out += ',';
                first = false;
                DumpValue(item, out);
            }
            out += ']';
            break;
        }
        case Json::Type::Object: {
            out += '{';
            bool first = true;
            for (const auto& [key, value] : j.Members()) {
                if (!first) out += ',';
                first = false;
                DumpString(key, out);
                out += ':';
                DumpValue(value, out);
            }
            out += '}';
            break;
        }
    }
}

class Parser {
public:
    explicit Parser(const std::string& text) : s_(text) {}

    std::optional<Json> Run(std::string* error) {
        Json value;
        if (!Value(value, 0)) return Fail(error);
        Space();
        if (at_ != s_.size()) {
            why_ = "text after the value";
            return Fail(error);
        }
        return value;
    }

private:
    std::optional<Json> Fail(std::string* error) {
        if (error != nullptr) *error = why_ + " at " + std::to_string(at_);
        return std::nullopt;
    }

    void Space() {
        while (at_ < s_.size() && (s_[at_] == ' ' || s_[at_] == '\t' || s_[at_] == '\n' || s_[at_] == '\r')) ++at_;
    }

    bool Literal(const char* word) {
        std::size_t i = 0;
        while (word[i] != '\0') {
            if (at_ + i >= s_.size() || s_[at_ + i] != word[i]) return false;
            ++i;
        }
        at_ += i;
        return true;
    }

    bool Value(Json& out, int depth) {
        if (depth > kMaxJsonDepth) {
            why_ = "nested too deep";
            return false;
        }
        Space();
        if (at_ >= s_.size()) {
            why_ = "unexpected end";
            return false;
        }
        const char c = s_[at_];
        if (c == '{') return ObjectValue(out, depth);
        if (c == '[') return ArrayValue(out, depth);
        if (c == '"') {
            std::string text;
            if (!StringValue(text)) return false;
            out = Json::String(std::move(text));
            return true;
        }
        if (c == 't' && Literal("true")) {
            out = Json::Bool(true);
            return true;
        }
        if (c == 'f' && Literal("false")) {
            out = Json::Bool(false);
            return true;
        }
        if (c == 'n' && Literal("null")) {
            out = Json();
            return true;
        }
        if (c == '-' || (c >= '0' && c <= '9')) return NumberValue(out);
        why_ = "unexpected character";
        return false;
    }

    bool NumberValue(Json& out) {
        const std::size_t start = at_;
        if (s_[at_] == '-') ++at_;
        if (at_ >= s_.size()) {
            why_ = "bad number";
            return false;
        }
        if (s_[at_] == '0') {
            ++at_;
        } else if (s_[at_] >= '1' && s_[at_] <= '9') {
            while (at_ < s_.size() && std::isdigit(static_cast<unsigned char>(s_[at_]))) ++at_;
        } else {
            why_ = "bad number";
            return false;
        }
        if (at_ < s_.size() && s_[at_] == '.') {
            ++at_;
            if (at_ >= s_.size() || !std::isdigit(static_cast<unsigned char>(s_[at_]))) {
                why_ = "bad number";
                return false;
            }
            while (at_ < s_.size() && std::isdigit(static_cast<unsigned char>(s_[at_]))) ++at_;
        }
        if (at_ < s_.size() && (s_[at_] == 'e' || s_[at_] == 'E')) {
            ++at_;
            if (at_ < s_.size() && (s_[at_] == '+' || s_[at_] == '-')) ++at_;
            if (at_ >= s_.size() || !std::isdigit(static_cast<unsigned char>(s_[at_]))) {
                why_ = "bad number";
                return false;
            }
            while (at_ < s_.size() && std::isdigit(static_cast<unsigned char>(s_[at_]))) ++at_;
        }
        out = Json::Number(std::strtod(s_.substr(start, at_ - start).c_str(), nullptr));
        return true;
    }

    static void PutUtf8(std::uint32_t cp, std::string& out) {
        if (cp < 0x80) {
            out += static_cast<char>(cp);
        } else if (cp < 0x800) {
            out += static_cast<char>(0xC0 | (cp >> 6));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else if (cp < 0x10000) {
            out += static_cast<char>(0xE0 | (cp >> 12));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else {
            out += static_cast<char>(0xF0 | (cp >> 18));
            out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }

    bool Hex4(std::uint32_t& out) {
        if (at_ + 4 > s_.size()) return false;
        out = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = s_[at_++];
            out <<= 4;
            if (c >= '0' && c <= '9') {
                out |= static_cast<std::uint32_t>(c - '0');
            } else if (c >= 'a' && c <= 'f') {
                out |= static_cast<std::uint32_t>(c - 'a' + 10);
            } else if (c >= 'A' && c <= 'F') {
                out |= static_cast<std::uint32_t>(c - 'A' + 10);
            } else {
                return false;
            }
        }
        return true;
    }

    bool StringValue(std::string& out) {
        ++at_;  // the opening quote
        while (true) {
            if (at_ >= s_.size()) {
                why_ = "unterminated string";
                return false;
            }
            const unsigned char c = static_cast<unsigned char>(s_[at_++]);
            if (c == '"') return true;
            if (c < 0x20) {
                why_ = "control character in string";
                return false;
            }
            if (c != '\\') {
                out += static_cast<char>(c);
                continue;
            }
            if (at_ >= s_.size()) {
                why_ = "unterminated escape";
                return false;
            }
            const char e = s_[at_++];
            switch (e) {
                case '"': out += '"'; break;
                case '\\': out += '\\'; break;
                case '/': out += '/'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                case 'u': {
                    std::uint32_t cp = 0;
                    if (!Hex4(cp)) {
                        why_ = "bad \\u escape";
                        return false;
                    }
                    if (cp >= 0xD800 && cp <= 0xDBFF) {
                        std::uint32_t low = 0;
                        if (at_ + 2 <= s_.size() && s_[at_] == '\\' && s_[at_ + 1] == 'u') {
                            at_ += 2;
                            if (!Hex4(low) || low < 0xDC00 || low > 0xDFFF) {
                                why_ = "bad surrogate pair";
                                return false;
                            }
                            cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);
                        } else {
                            cp = 0xFFFD;
                        }
                    } else if (cp >= 0xDC00 && cp <= 0xDFFF) {
                        cp = 0xFFFD;
                    }
                    PutUtf8(cp, out);
                    break;
                }
                default: why_ = "bad escape"; return false;
            }
        }
    }

    bool ArrayValue(Json& out, int depth) {
        ++at_;
        out = Json::Array();
        Space();
        if (at_ < s_.size() && s_[at_] == ']') {
            ++at_;
            return true;
        }
        while (true) {
            Json item;
            if (!Value(item, depth + 1)) return false;
            out.Push(std::move(item));
            Space();
            if (at_ >= s_.size()) {
                why_ = "unterminated array";
                return false;
            }
            if (s_[at_] == ',') {
                ++at_;
                continue;
            }
            if (s_[at_] == ']') {
                ++at_;
                return true;
            }
            why_ = "expected , or ]";
            return false;
        }
    }

    bool ObjectValue(Json& out, int depth) {
        ++at_;
        out = Json::Object();
        Space();
        if (at_ < s_.size() && s_[at_] == '}') {
            ++at_;
            return true;
        }
        while (true) {
            Space();
            if (at_ >= s_.size() || s_[at_] != '"') {
                why_ = "expected a key";
                return false;
            }
            std::string key;
            if (!StringValue(key)) return false;
            Space();
            if (at_ >= s_.size() || s_[at_] != ':') {
                why_ = "expected :";
                return false;
            }
            ++at_;
            Json value;
            if (!Value(value, depth + 1)) return false;
            out.Set(key, std::move(value));
            Space();
            if (at_ >= s_.size()) {
                why_ = "unterminated object";
                return false;
            }
            if (s_[at_] == ',') {
                ++at_;
                continue;
            }
            if (s_[at_] == '}') {
                ++at_;
                return true;
            }
            why_ = "expected , or }";
            return false;
        }
    }

    const std::string& s_;
    std::size_t at_ = 0;
    std::string why_;
};

}  // namespace

std::string Json::Dump() const {
    std::string out;
    DumpValue(*this, out);
    return out;
}

std::optional<Json> ParseJson(const std::string& text, std::string* error) {
    if (text.size() > kMaxJsonSize) {
        if (error != nullptr) *error = "too big";
        return std::nullopt;
    }
    std::string body = text;
    if (body.size() >= 3 && static_cast<unsigned char>(body[0]) == 0xEF && static_cast<unsigned char>(body[1]) == 0xBB &&
        static_cast<unsigned char>(body[2]) == 0xBF) {
        body.erase(0, 3);
    }
    return Parser(body).Run(error);
}

}  // namespace vicex::launcher
