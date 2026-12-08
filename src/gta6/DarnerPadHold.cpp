#include "gta6/DarnerPadHold.h"

#include <windows.h>

#include "gta6/GameMemory.h"
#include "gta6/Log.h"

namespace vicex::gta6 {

namespace {

// Words of the host's shared page (darner or larp), 32 bits each.
constexpr int kMagicWord = 0;
constexpr int kVersionWord = 1;
constexpr int kOpenWord = 3;
constexpr int kHeartbeatWord = 4;

}  // namespace

DarnerPadHold::~DarnerPadHold() {
    if (open_) SetOpen(false);
}

bool DarnerPadHold::Attach() {
    if (page_ != nullptr) return true;
    // The host maps the page when it first reads the pads: look again now and then.
    const unsigned long long now = GetTickCount64();
    if (now < nextTry_) return false;
    nextTry_ = now + 2000;
    MEMORY_BASIC_INFORMATION info{};
    if (VirtualQuery(reinterpret_cast<const void*>(address_), &info, sizeof(info)) == 0) return false;
    if (info.State != MEM_COMMIT || info.Protect != PAGE_READWRITE) return false;
    std::uint32_t head[2] = {};
    if (ReadMemory(address_, head, sizeof(head)) != sizeof(head)) return false;
    if (head[kMagicWord] != kMagic || head[kVersionWord] < 1) return false;
    page_ = reinterpret_cast<volatile long*>(address_);
    log::Write("the host's menu page (DARNER_TRAINER=1 or LARP_TRAINER=1) found: the controller's menu buttons "
               "stay out of the game while the menu is open");
    return true;
}

void DarnerPadHold::SetOpen(bool open) {
    InterlockedExchange(page_ + kOpenWord, open ? 1 : 0);
    open_ = open;
}

void DarnerPadHold::BeginFrame() {
    if (open_ && !askedThisFrame_) SetOpen(false);
    askedThisFrame_ = false;
}

void DarnerPadHold::MenuOpenThisFrame() {
    askedThisFrame_ = true;
    if (!Attach()) return;
    InterlockedIncrement(page_ + kHeartbeatWord);
    if (!open_) SetOpen(true);
}

}  // namespace vicex::gta6
