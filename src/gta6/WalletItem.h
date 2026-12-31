#pragma once

// Where the cash in hand is kept in a character's inventory, to set it lower:
// the game's own payment only adds. The inventory's table (as ViceX 1.1 read
// the bank's, the way menyoo-dx12 does, MIT) has one item for each kind of
// money: its meta names the currency, its slot says which one it is, and the
// balance is in whole dollars. The wallet's is the one that isn't the bank or
// the safe and holds exactly what the game says you carry; when none or more
// than one does, there's no answer and nothing is written. That a wallet
// written this way still pays in shops is Kerosene's finding in the game
// (method only); the bank's doesn't, so ViceX never writes that one.

#include <cstdint>
#include <cstring>

namespace vicex::gta6::wallet {

constexpr std::uint32_t kCurrency = 0x7C407083;
constexpr std::uint32_t kBankSlot = 0x3CC9BCDC, kBankBucket = 0x545AA73A, kSafeSlot = 0xA1768710;
constexpr std::uint32_t kGroup = 0x190, kBalanceAt = 0x18;

// `read(at, out, size)`: false when it can't. Gives the item's address, 0: none.
template <typename Read>
std::uintptr_t FindCash(Read&& read, std::uintptr_t inventory, std::int64_t held) {
    std::uintptr_t inner = 0, table = 0;
    std::uint32_t groups = 0;
    if (inventory == 0 || held < 1 || !read(inventory + 0x10, &inner, sizeof(inner)) || inner == 0 ||
        !read(inner + 0x60, &groups, sizeof(groups)) || !read(inner + 0x68, &table, sizeof(table)) || table == 0 ||
        groups == 0 || groups > 4096) {
        return 0;
    }
    std::uintptr_t found = 0;
    for (std::uint32_t group = 0; group < groups; ++group) {
        std::uint8_t raw[kGroup];
        if (!read(table + static_cast<std::uintptr_t>(group) * kGroup, raw, sizeof(raw))) return 0;
        for (int slot = 0; slot < 16; ++slot) {
            if ((raw[slot] & 0x80) != 0) continue;  // empty
            std::uintptr_t item = 0, meta = 0;
            std::uint32_t currency = 0, kind = 0;
            std::int64_t balance = 0;
            std::memcpy(&item, raw + 0x10 + slot * 0x18 + 0x10, sizeof(item));
            if (item == 0 || !read(item + 0x38, &meta, sizeof(meta)) || meta == 0 || !read(meta + 8, &currency, sizeof(currency)) ||
                currency != kCurrency || !read(item + 0x40, &kind, sizeof(kind)) || !read(item + kBalanceAt, &balance, sizeof(balance))) {
                continue;
            }
            if (kind == kBankSlot || kind == kBankBucket || kind == kSafeSlot || balance != held) continue;
            if (found != 0) return 0;
            found = item;
        }
    }
    return found;
}

// The last payment into an account: the game books it up to a few seconds
// later, and until then the balance is still the one before.
struct Payment {
    std::int64_t from = -1;
    unsigned long long until = 0;  // GetTickCount64
    bool Waits(std::int64_t balance, unsigned long long now) const { return balance >= 0 && balance == from && now < until; }
};

// What Set cash does next to have `asked` in hand, holding `now` (-1: unread).
// Twice each way at most, then it says so.
enum class SetStep { Wait, Pay, Lower, Done, Unread, Refused };
inline SetStep NextSetStep(std::int64_t now, std::int64_t asked, int payments, int lowered, const Payment& last, unsigned long long ms) {
    if (now < 0) return SetStep::Unread;
    if (last.Waits(now, ms)) return SetStep::Wait;
    if (now == asked) return SetStep::Done;
    if (now > asked) return lowered < 2 ? SetStep::Lower : SetStep::Refused;
    return payments < 2 ? SetStep::Pay : SetStep::Refused;
}

// Where the wallet is written on the way down: a dollar short, and the game's
// own payment brings that one. The game only redraws the figure on screen when
// it moves the money itself; written straight to the amount, the old figure
// stayed there until the next purchase. Never to 0: then the figure waits.
inline std::int64_t LowerTo(std::int64_t asked) { return asked > 1 ? asked - 1 : asked; }

}  // namespace vicex::gta6::wallet
