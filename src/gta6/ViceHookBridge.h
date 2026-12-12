#pragma once

// When ViceHook (github.com/0x000NULL/vicehook, MIT) already owns the start of
// PLAYER_PED_ID's handler, ViceX's own script hook can't go there. Then ViceX
// asks ViceHook for one script of its own instead: ViceHook runs it as a fiber
// in one of the game's script threads once a frame, and ViceX does there what
// its own hook does (GameActions::OnScript). ViceX never ships or installs
// ViceHook; it only uses it when the host already loaded it.

#include <windows.h>

#include <atomic>
#include <cstdint>

namespace vicex::gta6 {

// Which way ViceX's work reaches a script thread of the game.
enum class ScriptPath { None, Own, ViceHook };

// ViceX's own hook when it went in. Otherwise ViceHook's, but only when the
// handler starts with a jmp (someone detoured it) and ViceHook's script calls
// are there: a handler that's just different stays without either.
inline ScriptPath ChooseScriptPath(bool ownHookIn, std::uint8_t handlerFirstByte, bool viceHookThere) {
    if (ownHookIn) return ScriptPath::Own;
    if (handlerFirstByte == 0xE9 && viceHookThere) return ScriptPath::ViceHook;
    return ScriptPath::None;
}

class ViceHookBridge {
public:
    // ViceHook's script calls, from ViceHook.dll if the host loaded it.
    bool Find();
    std::uint32_t Version() const { return version_; }
    // One script of ViceX's, `work` called each time it runs.
    bool Start(void (*work)());
    // Asks ViceHook to drop ViceX's script and waits (up to `waitMs`) until
    // it isn't running ViceX's code.
    void Stop(unsigned waitMs);
    bool On() const { return on_; }

private:
    static void Main();

    using RegisterFn = void (*)(HMODULE, void (*)());
    using UnregisterFn = void (*)(HMODULE);
    using WaitFn = void (*)(DWORD);
    using VersionFn = std::uint32_t (*)();

    RegisterFn register_ = nullptr;
    UnregisterFn unregister_ = nullptr;
    WaitFn wait_ = nullptr;
    std::uint32_t version_ = 0;
    HMODULE self_ = nullptr;
    bool on_ = false;
};

}  // namespace vicex::gta6
