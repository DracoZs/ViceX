// The native engines (Darner's, Mandy's, LarpMoreBetter's, Tequila's, Suspect's, vodka-continued's): the game is the process's own exe
// and darner_native.dll, leonida_native.dll, larp_runtime.dll, tequila_native.dll, suspect_native.dll or hustler_game.dll stands for the host. Here this test is the "game" and
// darner_fake_native.cpp the library.
//
// Run from build\: native_test native\darner_native.dll, and again with a
// copy of it called leonida_native.dll, larp_runtime.dll, tequila_native.dll, suspect_native.dll and hustler_game.dll. The last two also
// from a copy of this test called darner.exe, which is how Suspect Native shows itself to the mods it loads, and
// larp.exe, the name vodka-continued gives the game.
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
    Check(NativeHost() == nullptr && !FindGameImage(kSmall, image), "without a native engine's library, the exe isn't taken for the game");
    const std::vector<UINT> all{WM_KEYDOWN, WM_KEYUP, WM_KEYDOWN}, held{WM_NULL, WM_KEYUP, WM_KEYDOWN};
    const HWND window = CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, nullptr, nullptr);
    Check(window != nullptr, "a window that stays hidden");
    {
        MenuKeyBlock elsewhere;
        elsewhere.MenuOpenThisFrame(window);
        Check(!elsewhere.WatchingMessages(), "in the other hosts the window's messages aren't touched");
    }

    const HMODULE library = LoadLibraryW(std::filesystem::absolute(argv[1]).c_str());
    Check(library != nullptr && NativeHost() == library, "the stand-in library loads");
    if (library == nullptr) return 1;
    {
        const auto name = std::filesystem::path(argv[1]).filename();
        const bool suspect = name == L"suspect_native.dll", vodka = name == L"hustler_game.dll";
        std::wstring self(32768, L'\0');
        self.resize(GetModuleFileNameW(nullptr, self.data(), static_cast<DWORD>(self.size())));
        const std::filesystem::path exe(self), program(HostProgram());
        Check(program.parent_path() == exe.parent_path() && program.filename() == (suspect ? L"suspect-native.exe" : vodka ? L"vodka-native.exe" : exe.filename().wstring()),
              "the host's program: this exe, or Suspect Native's or vodka-continued's whatever this one is called");
        Check(CurrentHost() == (suspect ? Host::Suspect : vodka ? Host::Vodka : HostFromExeName(exe.filename().wstring())), "and the host told by it");
    }
    const auto cells = reinterpret_cast<CellsFn>(reinterpret_cast<void*>(GetProcAddress(library, "fake_cells")));
    const auto lookUp = reinterpret_cast<PlainFn>(reinterpret_cast<void*>(GetProcAddress(library, "fake_look_up")));
    const auto now = [&] {
        Cells c;
        cells(&c.import, &c.kept, &c.pad);
        return c;
    };

    Check(FindGameImage(kSmall, image) && image.program && image.base == reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)),
          "with it, the game is the process's exe");
    if (image.base == 0) return 1;  // the rest reads it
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
        const bool found = FindGameImage(kSmall, smaller);
        if (!found) std::printf("not found, Windows error %lu\n", GetLastError());
        Check(found && smaller.size == sections.back().rva && ReadSections(smaller).size() == sections.size() - 1,
              "sections behind the size in the header are left out");
        *size = whole;
        VirtualProtect(size, sizeof(*size), before, &before);
    }
    Check(!FindGameImage(1u << 30, image) && image.base == 0, "an exe too small for the game isn't it");
    Check(HoldsPadOnImport(Host::Darner, false, true) && !HoldsPadOnImport(Host::Darner, false), "Darner's pad is held on the import only in Native");

    // Whose code a jump in the game may lead to: the library's or its bridge's, not the exe's, which is the game.
    const auto inside = [](HMODULE module) { return InHostModule(reinterpret_cast<std::uintptr_t>(module) + 0x1000); };
    Check(inside(library) && !inside(GetModuleHandleW(nullptr)) && !inside(GetModuleHandleW(L"kernel32.dll")), "the library's code is the host's, the exe's isn't");
    {
        const auto bridgePath = folder / kNativeBridge;
        std::filesystem::copy_file(std::filesystem::absolute(argv[1]), bridgePath, std::filesystem::copy_options::overwrite_existing);
        const HMODULE bridge = LoadLibraryW(bridgePath.c_str());
        Check(bridge != nullptr && inside(bridge) && NativeHost() == library, "and so is its bridge's");
        if (bridge != nullptr) FreeLibrary(bridge);
        std::filesystem::remove(bridgePath);
    }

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
