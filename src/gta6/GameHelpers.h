// Small helpers the game-thread files share: a native's argument slots and
// careful reads of the game's memory. Only for GameActions*.cpp and the
// files beside them.
#pragma once

#include <windows.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "gta6/GameMemory.h"

namespace vicex::gta6::help {

inline std::uint64_t Bits(float f) {
    std::uint32_t u = 0;
    std::memcpy(&u, &f, sizeof(u));
    return u;
}
inline std::uint64_t PackXy(float x, float y) { return Bits(x) | Bits(y) << 32; }
inline float FloatOf(std::uint64_t slot, int half = 0) {
    const auto u = static_cast<std::uint32_t>(slot >> (half * 32));
    float f = 0.0f;
    std::memcpy(&f, &u, sizeof(f));
    return f;
}
// An int or a float's bits (health is either); -1 when it's neither.
inline float NumberOf(std::uint64_t slot) {
    const auto i = static_cast<std::int32_t>(slot);
    if (i >= 0 && i <= 1000000) return static_cast<float>(i);
    const float f = FloatOf(slot);
    return std::isfinite(f) && f >= 0.0f && f <= 1000000.0f ? f : -1.0f;
}
inline bool Heap(std::uintptr_t p) { return p >= 0x10000 && p < 0x7FFFFFFF0000ull && (p & 3) == 0; }
template <typename T>
bool Get(std::uintptr_t at, T& out) {
    return at >= 0x10000 && ReadMemory(at, &out, sizeof(T)) == sizeof(T);
}
inline bool Finite(const float at[3]) { return std::isfinite(at[0]) && std::isfinite(at[1]) && std::isfinite(at[2]); }

// Runs `fn(context)`; false when it faulted. No C++ objects here, for __try.
inline bool Safely(void (*fn)(void*), void* context) {
    __try {
        fn(context);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return false;
    }
}

}  // namespace vicex::gta6::help
