// How the game turns a name into a number. Nothing here depends on Windows.
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace vicex::gta6 {

// The game's 32-bit name hash (Jenkins one-at-a-time, lower-cased).
inline std::uint32_t Joaat(const std::string& name) {
    std::uint32_t h = 0;
    for (unsigned char c : name) {
        if (c >= 'A' && c <= 'Z') c = static_cast<unsigned char>(c - 'A' + 'a');
        h += c;
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    return h + (h << 15);
}

namespace detail {
inline std::uint64_t Rotl(std::uint64_t x, int r) { return (x << r) | (x >> (64 - r)); }
inline std::uint64_t Mix(std::uint64_t k) {
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}
}  // namespace detail

// A model's key: the low 64 bits of MurmurHash3_x64_128 (seed 0) of its
// lower-cased name.
inline std::uint64_t ModelKey(const std::string& name) {
    using detail::Mix;
    using detail::Rotl;
    std::string data = name;
    for (char& c : data) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    constexpr std::uint64_t c1 = 0x87C37B91114253D5ull, c2 = 0x4CF5AD432745937Full;
    std::uint64_t h1 = 0, h2 = 0;
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(data.data());
    const std::size_t blocks = data.size() / 16;
    for (std::size_t i = 0; i < blocks; ++i) {
        std::uint64_t k1 = 0, k2 = 0;
        std::memcpy(&k1, bytes + i * 16, 8);
        std::memcpy(&k2, bytes + i * 16 + 8, 8);
        k1 *= c1;
        k1 = Rotl(k1, 31);
        k1 *= c2;
        h1 ^= k1;
        h1 = Rotl(h1, 27);
        h1 += h2;
        h1 = h1 * 5 + 0x52DCE729;
        k2 *= c2;
        k2 = Rotl(k2, 33);
        k2 *= c1;
        h2 ^= k2;
        h2 = Rotl(h2, 31);
        h2 += h1;
        h2 = h2 * 5 + 0x38495AB5;
    }
    const std::uint8_t* tail = bytes + blocks * 16;
    const std::size_t rest = data.size() & 15;
    std::uint64_t k1 = 0, k2 = 0;
    for (std::size_t i = rest; i > 8; --i) k2 ^= static_cast<std::uint64_t>(tail[i - 1]) << ((i - 9) * 8);
    if (rest > 8) {
        k2 *= c2;
        k2 = Rotl(k2, 33);
        k2 *= c1;
        h2 ^= k2;
    }
    for (std::size_t i = std::min<std::size_t>(rest, 8); i > 0; --i) k1 ^= static_cast<std::uint64_t>(tail[i - 1]) << ((i - 1) * 8);
    if (rest > 0) {
        k1 *= c1;
        k1 = Rotl(k1, 31);
        k1 *= c2;
        h1 ^= k1;
    }
    h1 ^= data.size();
    h2 ^= data.size();
    h1 += h2;
    h2 += h1;
    h1 = Mix(h1);
    h2 = Mix(h2);
    return h1 + h2;
}

}  // namespace vicex::gta6
