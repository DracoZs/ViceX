#pragma once

// An amount of money as it's typed: digits only, with a comma every three.

#include <cstddef>
#include <string>

namespace vicex::gta6::amount {

// The digits of `text`, without zeros in front ("$01,250" gives "1250").
inline std::wstring Digits(const std::wstring& text) {
    std::wstring digits;
    for (const wchar_t c : text) {
        if (c >= L'0' && c <= L'9' && !(digits.empty() && c == L'0')) digits += c;
    }
    return digits;
}

inline std::wstring Grouped(const std::wstring& digits) {
    std::wstring grouped;
    for (std::size_t i = 0; i < digits.size(); ++i) {
        if (i != 0 && (digits.size() - i) % 3 == 0) grouped += L',';
        grouped += digits[i];
    }
    return grouped;
}

// Where the caret goes in the grouped text: after as many digits, counted from
// the end, as it had after it before. So typing in the middle stays there.
inline std::size_t Caret(const std::wstring& before, std::size_t caret, const std::wstring& grouped) {
    std::size_t after = 0;
    for (std::size_t i = caret; i < before.size(); ++i) after += before[i] >= L'0' && before[i] <= L'9' ? 1 : 0;
    std::size_t at = grouped.size();
    while (at > 0 && after > 0) {
        --at;
        if (grouped[at] != L',') --after;
    }
    // Before a comma, not after it: Backspace there takes a digit, not the comma that comes straight back.
    if (at > 0 && grouped[at - 1] == L',') --at;
    return at;
}

// -1 with none, or with more than fit.
inline long long Value(const std::wstring& text) {
    const std::wstring digits = Digits(text);
    if (digits.empty() || digits.size() > 18) return -1;
    return std::stoll(digits);
}

inline std::wstring Dollars(long long value) { return L"$" + Grouped(value > 0 ? std::to_wstring(value) : L"0"); }

}  // namespace vicex::gta6::amount
