// The frame rate the host measures, which it adds to the game window's
// title: darner writes "Americas | Darner v2026.12.03.01 35 fps ..." (or
// " | darner " in its post-merge builds), larp writes " | larp 35 fps ...".
// The hosts made from larp put their own name there or none: " | DarlingLucia
// 60 fps 16.6 ms/frame ...", Tequila's " | 60 fps 16.6 ms/frame ...".
// victory-bogdy writes a rate only when told to (BOGDY_TITLE_COUNTERS=1).
// Suspect Classic's ends in " | 26.2 Real FPS", the frames without frame
// generation's, and "--" for the number until it has one. CoroQ and Kelvaroq write
// none. Mandy's: " | Mandy 2.2.1 60 fps 16.6 ms/frame ...".
// With frame generation, "... 35 fps (frame gen 70 fps) ...".
#pragma once

#include <cwchar>
#include <string>

namespace vicex::gta6 {

namespace detail {
// The number that ends just before `at` (digits and a point), or -1.
inline float NumberBefore(const std::wstring& text, std::size_t at) {
    std::size_t start = at;
    while (start > 0 && (iswdigit(text[start - 1]) || text[start - 1] == L'.')) --start;
    if (start == at) return -1.0f;
    return static_cast<float>(std::wcstod(text.c_str() + start, nullptr));
}

inline std::size_t FindHostTag(const std::wstring& title) {
    std::size_t found = std::wstring::npos;
    for (const wchar_t* tag : {L" | Darner ", L" | darner ", L" | larp "}) {
        const std::size_t at = title.find(tag);
        if (at != std::wstring::npos && (found == std::wstring::npos || at < found)) found = at;
    }
    if (found != std::wstring::npos) return found;
    // Another host's: after a " | ", a rate and then the time of a frame.
    for (std::size_t at = title.find(L" | "); at != std::wstring::npos; at = title.find(L" | ", at + 1)) {
        const std::size_t rate = title.find(L" fps", at);
        if (rate == std::wstring::npos) break;
        if (title.find(L" ms/frame", rate) != std::wstring::npos && title.find(L" | ", at + 1) > rate) return at;
    }
    return found;
}
}  // namespace detail

// The frames per second shown on screen (frame generation's when it's on),
// or -1 when the title has no rate from the host.
inline float FpsFromDarnerTitle(const std::wstring& title) {
    constexpr wchar_t kReal[] = L" Real FPS";
    constexpr std::size_t kRealLength = sizeof(kReal) / sizeof(wchar_t) - 1;
    if (title.size() > kRealLength && title.compare(title.size() - kRealLength, kRealLength, kReal) == 0) {
        const std::size_t bar = title.rfind(L" | ");
        if (bar != std::wstring::npos) return detail::NumberBefore(title, title.size() - kRealLength);
    }
    const std::size_t host = detail::FindHostTag(title);
    if (host == std::wstring::npos) return -1.0f;
    const std::size_t rendered = title.find(L" fps", host);
    if (rendered == std::wstring::npos) return -1.0f;
    const std::wstring gen = L"(frame gen ";
    const std::size_t shown = title.find(gen, rendered);
    if (shown != std::wstring::npos) {
        const std::size_t end = title.find(L" fps", shown);
        if (end != std::wstring::npos) {
            const float value = detail::NumberBefore(title, end);
            if (value >= 0.0f) return value;
        }
    }
    return detail::NumberBefore(title, rendered);
}

}  // namespace vicex::gta6
