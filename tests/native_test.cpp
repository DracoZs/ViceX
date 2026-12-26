// Darner Native: the game is the process's own exe and darner_native.dll
// stands for the host. Here this test is the "game" and
// darner_fake_native.cpp the library.
//
// Run from build\: native_test native\darner_native.dll
#include "gta6/GameMemory.h"
#include "gta6/Host.h"
#include "gta6/ImportSlots.h"
#include "gta6/Log.h"
#include "gta6/MenuKeyBlock.h"
#include "gta6/XInputPadHold.h"

#include <windows.h>

#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>

namespace {

int g_failed = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failed;
}

struct Cells {
    void* import = nullptr;
    void* kept = nullptr;
    void* pad = nullptr;
    bool operator==(const Cells& o) const { return import == o.import && kept == o.kept && pad == o.pad; }
};

using CellsFn = void (*)(void**, void**, void**);
using PlainFn = void (*)();

// What the window's thread takes of the messages posted to it.
std::vector<UINT> Taken(HWND window) {
    std::vector<UINT> got;
    for (MSG msg; PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE);) {
        if (msg.hwnd == window) got.push_back(msg.message);
    }
    return got;
}

void PostKeys(HWND window) {
    PostMessageW(window, WM_KEYDOWN, VK_UP, 1);
    PostMessageW(window, WM_KEYUP, VK_UP, 1);
    PostMessageW(window, WM_KEYDOWN, 'W', 1);
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc < 2) {
        std::printf("usage: native_test <darner_native.dll>\n");
        return 2;
    }
    using namespace vicex::gta6;
    const auto folder = std::filesystem::temp_directory_path() / ("vicex-native-test-" + std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(folder);
    vicex::log::Open(folder);

    constexpr std::uint32_t kSmall = 0x1000;
    GameImage image;
    Check(DarnerNative() == nullptr && !FindGameImage(kSmall, image), "without Darner Native's library, the exe isn't taken for the game");
    const std::vector<UINT> all{WM_KEYDOWN, WM_KEYUP, WM_KEYDOWN}, held{WM_NULL, WM_KEYUP, WM_KEYDOWN};
    const HWND window = CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, nullptr, nullptr);
    Check(window != nullptr, "a window that stays hidden");
    {
        MenuKeyBlock elsewhere;
        elsewhere.MenuOpenThisFrame(window);
        Check(!elsewhere.WatchingMessages(), "in the other hosts the window's messages aren't touched");
    }

    const HMODULE library = LoadLibraryW(std::filesystem::absolute(argv[1]).c_str());
    Check(library != nullptr && DarnerNative() == library, "the stand-in library loads");
    if (library == nullptr) return 1;
    const auto cells = reinterpret_cast<CellsFn>(reinterpret_cast<void*>(GetProcAddress(library, "fake_cells")));
    const auto lookUp = reinterpret_cast<PlainFn>(reinterpret_cast<void*>(GetProcAddress(library, "fake_look_up")));
    const auto now = [&] {
        Cells c;
        cells(&c.import, &c.kept, &c.pad);
        return c;
    };

    Check(FindGameImage(kSmall, image) && image.program && image.base == reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)),
          "with it, the game is the process's exe");
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image.base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(image.base + static_cast<std::uint32_t>(dos->e_lfanew));
    Check(image.size == nt->OptionalHeader.SizeOfImage && !ReadSections(image).empty(), "as big as its header says, and its sections are read");
    // Darner Native writes the game's own size there; what stands behind it isn't the game's.
    {
        auto* size = const_cast<DWORD*>(&nt->OptionalHeader.SizeOfImage);
        const DWORD whole = *size;
        const auto sections = ReadSections(image);
        DWORD before = 0;
        VirtualProtect(size, sizeof(*size), PAGE_READWRITE, &before);
        *size = sections.back().rva;
        GameImage smaller;
        Check(FindGameImage(kSmall, smaller) && smaller.size == sections.back().rva && ReadSections(smaller).size() == sections.size() - 1,
              "sections behind the size in the header are left out");
        *size = whole;
        VirtualProtect(size, sizeof(*size), before, &before);
    }
    Check(!FindGameImage(1u << 30, image) && image.base == 0, "an exe too small for the game isn't it");
    Check(HoldsPadOnImport(Host::Darner, false, true) && !HoldsPadOnImport(Host::Darner, false), "Darner's pad is held on the import only in Native");

    const Cells before = now();
    {
        MenuKeyBlock keys;
        Check(now().import != before.import, "the library's GetAsyncKeyState import is hooked");
        PostKeys(window);
        Check(Taken(window) == all, "with the menu shut every key message arrives");

        keys.MenuOpenThisFrame(window);
        Check(keys.WatchingMessages(), "the menu opens: the window's messages are watched");
        PostKeys(window);
        Check(Taken(window) == held, "a menu key's press is emptied; its release and other keys arrive");

        // TrueKeys looks its function up on its first key in play.
        lookUp();
        void* const real = now().kept;
        keys.MenuOpenThisFrame(window);
        Check(now().kept == real, "found when the menu opens, not in every frame of it");
        Sleep(350);
        PostKeys(window);
        Check(Taken(window) == all, "a third of a second after the last ask every key arrives");
        keys.BeginFrame();
        Check(!keys.WatchingMessages(), "and the messages aren't watched any more");
        keys.MenuOpenThisFrame(window);
        Check(now().kept == now().import && now().kept != real, "the next opening hooks the address the library kept");
        keys.BeginFrame();
        Check(keys.WatchingMessages(), "while the menu is open the messages stay watched");
    }
    lookUp();  // the same address the cell was given back
    const Cells after = now();
    Check(after.import == before.import, "ViceX stopping gives the import back");
    {
        MenuKeyBlock keys;
        keys.MenuOpenThisFrame(window);
        Check(now().kept != after.kept, "a later ViceX in the same game hooks the kept address again");
    }
    Check(now() == after, "and gives everything back");
    PostKeys(window);
    Check(Taken(window) == all, "with no hook on the messages left behind");
    {
        XInputPadHold pad(true);
        Check(pad.Installed() && now().pad != before.pad, "the library's XInputGetState import is hooked");
    }
    Check(now().pad == before.pad, "and given back");

    DestroyWindow(window);
    std::printf(g_failed == 0 ? "native tests passed\n" : "%d native test(s) FAILED\n", g_failed);
    return g_failed == 0 ? 0 : 1;
}
