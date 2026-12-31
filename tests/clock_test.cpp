// The clock (src/gta6/GameClock.cpp), darner's menu page
// (src/gta6/DarnerPadHold.cpp), and for the other hosts the host (src/gta6/Host.h)
// and the controller hold on the host's XInputGetState import
// (src/gta6/XInputPadHold.cpp), here on this test's own import.
//
//   clock_test <clock_fake_image.dll>
//   clock_test_delay <clock_fake_image.dll>
//
// The second is the same program linked as LarpMoreBetter is, with
// xinput1_4.dll among its delayed imports.
//
// Checks the code search on bytes, then a whole run against a stand-in for the
// game's image (tests/clock_fake_image.cpp), loaded under the kind of name
// darner gives the game: find the clock, wait for the story, set the time,
// stop and restart the clock. Then the menu page, on a page of our own.
#include <windows.h>
#include <xinput.h>

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#include "gta6/DarnerPadHold.h"
#include "gta6/DarnerTitle.h"
#include "gta6/GameClock.h"
#include "gta6/GameMemory.h"
#include "gta6/Host.h"
#include "gta6/Log.h"
#include "gta6/XInputPadHold.h"

#pragma comment(lib, "xinput.lib")

// This test's import slot for XInputGetState (xinput.h doesn't declare it
// dllimport, so &XInputGetState is the linker's jump stub, not the slot).
extern "C" void* __imp_XInputGetState;

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

using vicex::gta6::ClockSearch;

void PutRel(std::vector<std::uint8_t>& code, std::size_t at, std::size_t end, std::uint32_t codeRva,
            std::uint32_t target) {
    const auto rel = static_cast<std::int32_t>(static_cast<std::int64_t>(target) - (codeRva + end));
    std::memcpy(code.data() + at, &rel, 4);
}

// The three functions at 0x10, 0x40 and 0x80 of a block of int3s.
std::vector<std::uint8_t> Code(std::uint32_t codeRva, std::uint32_t hour, std::uint32_t minute, std::uint32_t pause,
                               std::uint32_t ms, std::uint32_t clockBefore = 16) {
    std::vector<std::uint8_t> code(0xC0, 0xCC);
    const std::uint8_t minutes[] = {0x6B, 0x05, 0, 0, 0, 0, 0x3C, 0x03, 0x05, 0, 0, 0, 0, 0xC3};
    const std::uint8_t paused[] = {0x8A, 0x05, 0, 0, 0, 0, 0x0A, 0x05, 0, 0, 0, 0, 0x24, 0x01, 0xC3, 0xCC,
                                   0x48, 0x83, 0xEC, 0x28, 0x48, 0x8D, 0x0D, 0, 0, 0, 0};
    const std::uint8_t length[] = {0x80, 0x3D, 0, 0, 0, 0, 0x00, 0x8B, 0x05, 0, 0, 0, 0, 0x75, 0x08,
                                   0xC5, 0xFA, 0x10, 0x05, 0, 0, 0, 0, 0xC3};
    std::memcpy(code.data() + 0x10, minutes, sizeof(minutes));
    std::memcpy(code.data() + 0x40, paused, sizeof(paused));
    std::memcpy(code.data() + 0x80, length, sizeof(length));
    PutRel(code, 0x12, 0x17, codeRva, hour);
    PutRel(code, 0x19, 0x1D, codeRva, minute);
    PutRel(code, 0x42, 0x46, codeRva, pause);
    PutRel(code, 0x48, 0x4C, codeRva, pause + 0x100);
    PutRel(code, 0x57, 0x5B, codeRva, hour - clockBefore);
    PutRel(code, 0x82, 0x87, codeRva, 0x9000);
    PutRel(code, 0x89, 0x8D, codeRva, ms);
    return code;
}

void SearchTests() {
    auto code = Code(0x1000, 0x50000, 0x50004, 0x60001, 0x70004);
    ClockSearch search;
    search.Scan(code.data(), code.size(), 0x1000);
    Check(search.Complete(), "the three functions are found in code");
    Check(search.layout.time == 0x50000 && search.layout.pause == 0x60001 && search.layout.msPerMinute == 0x70004,
          "their operands give the hour, the pause and the minute's length");

    ClockSearch twice;
    twice.Scan(code.data(), code.size(), 0x1000);
    twice.Scan(code.data(), code.size(), 0x1000);
    Check(twice.Complete(), "the same function seen twice (pieces that overlap) is still one");

    auto other = Code(0x1000, 0x58000, 0x58004, 0x60001, 0x70004);
    ClockSearch two;
    two.Scan(code.data(), code.size(), 0x1000);
    two.Scan(other.data(), other.size(), 0x1000);
    Check(!two.Complete() && two.conflict, "two clocks that disagree are no clock");

    auto apart = Code(0x1000, 0x50000, 0x50010, 0x60001, 0x70004);
    ClockSearch notTime;
    notTime.Scan(apart.data(), apart.size(), 0x1000);
    Check(notTime.layout.time == 0, "an hour and a minute that aren't side by side aren't the clock");

    auto elsewhere = Code(0x1000, 0x50000, 0x50004, 0x60001, 0x70004, 0x40);
    ClockSearch lookalike;
    lookalike.Scan(elsewhere.data(), elsewhere.size(), 0x1000);
    Check(!lookalike.Complete(), "a pause check followed by code about something else isn't the clock's");

    ClockSearch cut;
    cut.Scan(code.data(), 0x88, 0x1000);  // stops inside the last function
    Check(cut.layout.msPerMinute == 0 && cut.layout.time == 0x50000, "a function cut off at the end isn't read past it");
}

void PadHoldTests() {
    using vicex::gta6::DarnerPadHold;
    auto* page = static_cast<volatile long*>(VirtualAlloc(nullptr, 4096, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    auto* bare = static_cast<volatile long*>(VirtualAlloc(nullptr, 4096, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (page == nullptr || bare == nullptr) {
        Check(false, "test pages");
        return;
    }
    page[0] = static_cast<long>(DarnerPadHold::kMagic);
    page[1] = 1;
    {
        DarnerPadHold hold(reinterpret_cast<std::uintptr_t>(page));
        hold.BeginFrame();
        hold.MenuOpenThisFrame();
        Check(hold.Attached() && page[3] == 1 && page[4] == 1, "an open menu says so on darner's page, with a heartbeat");
        hold.BeginFrame();
        hold.MenuOpenThisFrame();
        Check(page[3] == 1 && page[4] == 2, "the heartbeat moves every frame the menu is open");
        hold.BeginFrame();
        hold.BeginFrame();
        Check(page[3] == 0, "a frame without the menu lets the buttons go");
        hold.MenuOpenThisFrame();
        Check(page[3] == 1, "opening it again holds them again");
    }
    Check(page[3] == 0, "ViceX stopping lets the buttons go");

    DarnerPadHold none(reinterpret_cast<std::uintptr_t>(bare));
    none.MenuOpenThisFrame();
    Check(!none.Attached() && bare[3] == 0 && bare[4] == 0, "without darner's magic number nothing is written");
    VirtualFree(const_cast<long*>(page), 0, MEM_RELEASE);
    VirtualFree(const_cast<long*>(bare), 0, MEM_RELEASE);
}

void HostTests() {
    using vicex::gta6::Host;
    using vicex::gta6::HostFromExeName;
    Check(HostFromExeName(L"darner.exe") == Host::Darner && HostFromExeName(L"larp.exe") == Host::Larp &&
              HostFromExeName(L"vodka.exe") == Host::Vodka,
          "darner.exe, larp.exe and vodka.exe are told apart");
    Check(HostFromExeName(L"larp-znver5.exe") == Host::Larp && HostFromExeName(L"larp-alderlake.exe") == Host::Larp,
          "LarpMoreBetter's builds for one processor are larp");
    Check(HostFromExeName(L"larp-v3.exe") == Host::Larp && HostFromExeName(L"Larp-Zen4.exe") == Host::Larp &&
              HostFromExeName(L"MiniXS.exe") == Host::Larp,
          "and those of the other projects made from larp, and MiniXS");
    Check(HostFromExeName(L"larp-.exe") == Host::Unknown && HostFromExeName(L"larp-setup.exe") == Host::Unknown &&
              HostFromExeName(L"larp-v3.dll") == Host::Unknown && HostFromExeName(L"xlarp-v3.exe") == Host::Unknown,
          "a name that only looks like one isn't");
    Check(HostFromExeName(L"MERLIN.exe") == Host::Tequila && HostFromExeName(L"merlin-setup.exe") == Host::Unknown,
          "MERLIN, Tequila's new name, is the same host; its setup is none");
    Check(HostFromExeName(L"tequila.exe") == Host::Tequila && HostFromExeName(L"DarlingLucia.exe") == Host::DarlingLucia &&
              HostFromExeName(L"victory.exe") == Host::DarlingLucia && HostFromExeName(L"victory-amd.exe") == Host::Bogdy &&
              HostFromExeName(L"bogdy.exe") == Host::Bogdy,
          "Tequila, DarlingLucia (its launcher starts victory.exe) and victory-bogdy too");
    Check(HostFromExeName(L"victory-suspect.exe") == Host::Suspect && HostFromExeName(L"victory-suspect-znver5.exe") == Host::Suspect &&
              HostFromExeName(L"coroq-engine.exe") == Host::Coroq && HostFromExeName(L"coroq-engine-znver4.exe") == Host::Coroq,
          "Suspect up to 2.4 and CoroQ, and their builds for one processor");
    Check(HostFromExeName(L"suspect-classic.exe") == Host::Suspect && HostFromExeName(L"Suspect-Classic-znver5.exe") == Host::Suspect &&
              HostFromExeName(L"suspect-native.exe") == Host::Suspect && HostFromExeName(L"suspect-native-maker.exe") == Host::Unknown &&
              HostFromExeName(L"Suspect-Launcher.exe") == Host::Unknown && HostFromExeName(L"suspect.exe") == Host::Unknown,
          "Suspect from 3.0 on: Classic and Native, not its launcher nor what prepares Native");
    Check(HostFromExeName(L"kelvaroq-engine.exe") == Host::Kelvaroq && HostFromExeName(L"Kelvaroq.exe") == Host::Unknown &&
              HostFromExeName(L"kelvaroq-cli.exe") == Host::Unknown && HostFromExeName(L"kelvaroq-watch.exe") == Host::Unknown,
          "Kelvaroq's game, not its launcher nor its helpers");
    Check(HostFromExeName(L"bogdy-engine.exe") == Host::BogdyNvidia && HostFromExeName(L"Bogdy-Engine-znver5.exe") == Host::BogdyNvidia &&
              HostFromExeName(L"bogdy-cli.exe") == Host::Unknown && HostFromExeName(L"bogdy-desktop.exe") == Host::Unknown &&
              HostFromExeName(L"bogdy-nvprofile.exe") == Host::Unknown && vicex::gta6::KeepsXInputGetStateEx(Host::BogdyNvidia) &&
              !vicex::gta6::KeepsXInputGetStateEx(Host::Bogdy) && vicex::gta6::HoldsPadOnImport(Host::BogdyNvidia, false),
          "victory-bogdy's edition for NVIDIA cards, not its helpers");
    Check(vicex::gta6::KeepsXInputGetStateEx(Host::Coroq) && vicex::gta6::KeepsXInputGetStateEx(Host::Kelvaroq) &&
              !vicex::gta6::KeepsXInputGetStateEx(Host::Vodka) && !vicex::gta6::KeepsXInputGetStateEx(Host::Suspect),
          "CoroQ and Kelvaroq may keep an XInputGetStateEx of their own");
    Check(HostFromExeName(L"leonida.exe") == Host::Mandy && HostFromExeName(L"Leonida-Native-Game.exe") == Host::Mandy &&
              HostFromExeName(L"leonida-native.exe") == Host::Unknown && HostFromExeName(L"mandy-launcher.exe") == Host::Unknown &&
              HostFromExeName(L"Mandy.exe") == Host::Unknown && !vicex::gta6::KeepsXInputGetStateEx(Host::Mandy),
          "Mandy's game with either engine, not its launcher nor what prepares the native one");
    Check(HostFromExeName(L"VIctory-Suspect-Launcher.exe") == Host::Unknown && HostFromExeName(L"suspect-launcher.exe") == Host::Unknown &&
              HostFromExeName(L"Coroq.exe") == Host::Unknown && HostFromExeName(L"coroq-cli.exe") == Host::Unknown,
          "their launchers aren't the game");
    Check(HostFromExeName(L"larp-launcher.exe") == Host::Unknown && HostFromExeName(L"DarlingLucia Launcher.exe") == Host::Unknown,
          "their launchers aren't");
    using vicex::gta6::HoldsPadOnImport;
    Check(HoldsPadOnImport(Host::Vodka, false) && HoldsPadOnImport(Host::Tequila, false) && HoldsPadOnImport(Host::DarlingLucia, false) &&
              HoldsPadOnImport(Host::Bogdy, false) && HoldsPadOnImport(Host::Larp, false) &&
              HoldsPadOnImport(Host::Suspect, false) && HoldsPadOnImport(Host::Coroq, false) && HoldsPadOnImport(Host::Kelvaroq, false) &&
              HoldsPadOnImport(Host::Mandy, false),
          "without a page for trainers, the pad is held on the host's import");
    Check(!HoldsPadOnImport(Host::Larp, true) && !HoldsPadOnImport(Host::Darner, false) && !HoldsPadOnImport(Host::Unknown, false),
          "larp with its page, darner and an unknown program are left alone");
    Check(!HoldsPadOnImport(Host::Suspect, true) && !HoldsPadOnImport(Host::Mandy, true), "so are Suspect Classic and Mandy with theirs");
    Check(HoldsPadOnImport(Host::Mandy, true, true), "but not Mandy's native engine, which has none");
    using vicex::gta6::TrainerPageOn;
    SetEnvironmentVariableW(L"SUSPECT_TRAINER", L"1");
    SetEnvironmentVariableW(L"LARP_TRAINER", nullptr);
    Check(TrainerPageOn(Host::Suspect) && !TrainerPageOn(Host::Larp) && !TrainerPageOn(Host::Coroq), "each host's own switch for the page");
    SetEnvironmentVariableW(L"SUSPECT_TRAINER", nullptr);
    Check(!TrainerPageOn(Host::Suspect), "and off without it");
    SetEnvironmentVariableW(L"LEONIDA_TRAINER", nullptr);
    SetEnvironmentVariableW(L"DARNER_TRAINER", nullptr);
    using vicex::gta6::HostDefaultKey;
    Check(std::string(HostDefaultKey(Host::Mandy, "menu.open_key")) == "F9" && std::string(HostDefaultKey(Host::Mandy, "menu.wheel_key")) == "F11" &&
              *HostDefaultKey(Host::Mandy, "menu.prompt_key") == 0 && *HostDefaultKey(Host::Vodka, "menu.open_key") == 0,
          "on Mandy, whose own are F1, F3, F4 and F7, the menu starts with F9 and the wheel with F11");
    Check(!TrainerPageOn(Host::Mandy), "Mandy's is off by default");
    SetEnvironmentVariableW(L"DARNER_TRAINER", L"1");
    Check(TrainerPageOn(Host::Mandy) && !TrainerPageOn(Host::Larp), "and on with darner's switch, which Mandy listens to");
    SetEnvironmentVariableW(L"DARNER_TRAINER", nullptr);
    SetEnvironmentVariableW(L"LEONIDA_TRAINER", L"1");
    Check(TrainerPageOn(Host::Mandy), "or its own");
    SetEnvironmentVariableW(L"LEONIDA_TRAINER", nullptr);
    Check(HostFromExeName(L"VODKA.EXE") == Host::Vodka, "in any case");
    Check(HostFromExeName(L"vodka-launcher.exe") == Host::Unknown && HostFromExeName(L"clock_test.exe") == Host::Unknown &&
              HostFromExeName(L"") == Host::Unknown,
          "VODKA's launcher and anything else aren't a host");
    Check(HostFromExeName(L"vodka-continued.exe") == Host::Vodka && HostFromExeName(L"Vodka-Continued.exe") == Host::Vodka &&
              HostFromExeName(L"vodka-.exe") == Host::Unknown && HostFromExeName(L"vodka-continued-launcher.exe") == Host::Unknown &&
              HostFromExeName(L"vodka-continued.dll") == Host::Unknown,
          "VODKA under another name is VODKA, and its launcher isn't");
    Check(vicex::gta6::CurrentHost() == Host::Unknown, "this test isn't a host");
}

// What the game gets of the buttons while the menu holds the pad, and after.
void XInputHoldLogicTests() {
    using vicex::gta6::PadButtonsForGame;
    constexpr std::uint16_t up = XINPUT_GAMEPAD_DPAD_UP, a = XINPUT_GAMEPAD_A, b = XINPUT_GAMEPAD_B,
                            y = XINPUT_GAMEPAD_Y, rb = XINPUT_GAMEPAD_RIGHT_SHOULDER, start = XINPUT_GAMEPAD_START,
                            lt = XINPUT_GAMEPAD_LEFT_THUMB;
    std::uint16_t sticky = 0;
    Check(PadButtonsForGame(up | a | y | start, false, sticky) == (up | a | y | start) && sticky == 0,
          "with the menu shut the game gets every button");
    Check(PadButtonsForGame(up | a | rb | y | start | lt, true, sticky) == (y | start | lt),
          "while it's open, the D-pad, A, B, X, LB and RB stay away from the game; Y, Start and the sticks don't");
    sticky = 0;
    PadButtonsForGame(b, true, sticky);
    Check(PadButtonsForGame(b | y, false, sticky) == y, "the B that closed the menu stays hidden while it's held");
    Check(PadButtonsForGame(0, false, sticky) == 0 && sticky == 0, "let go,");
    Check(PadButtonsForGame(b, false, sticky) == b, "the next press of B reaches the game");
    sticky = 0;
    PadButtonsForGame(a | b, true, sticky);
    Check(PadButtonsForGame(a, false, sticky) == 0 && PadButtonsForGame(a | b, false, sticky) == b &&
              PadButtonsForGame(0, false, sticky) == 0 && PadButtonsForGame(a | b, false, sticky) == (a | b),
          "each held button comes back on its own once it's let go");
}

// The hook on this test's own XInputGetState import: in VODKA it's
// vodka.exe's. Without a controller the real function says none is there,
// and the hook passes that on.
void XInputHoldHookTests() {
    using vicex::gta6::XInputPadHold;
    const auto imported = [] { return *static_cast<void* volatile*>(&__imp_XInputGetState); };
    // With delayed imports, the first call puts the function where the
    // linker's helper was: ViceX may come before that call or after it.
    void* const helper = imported();
    {
        XInputPadHold early(true);
        XINPUT_STATE state{};
        XInputGetState(0, &state);
        Check(early.Installed() && imported() != helper, "hooked before the host's first call, it stays hooked after it");
    }
    Check(imported() == helper, "and gives back what was there");
    XINPUT_STATE before{};
    const DWORD realResult = XInputGetState(0, &before);
    void* const real = imported();
#ifdef VICEX_TEST_DELAYED_XINPUT
    Check(real != helper, "this build's XInput import is a delayed one");
#endif
    {
        XInputPadHold off(false);
        Check(!off.Installed() && imported() == real, "not in VODKA, the import isn't touched");
    }
    {
        XInputPadHold hold(true);
        Check(hold.Installed() && imported() != real, "in VODKA, the host's XInputGetState import is hooked");
        hold.MenuOpenThisFrame();
        XINPUT_STATE state{};
        const DWORD result = XInputGetState(0, &state);
        Check(result == realResult, "the hook gives the real function's answer");
        if (result == ERROR_SUCCESS) {
            Check((state.Gamepad.wButtons & vicex::gta6::kPadMenuButtons) == 0, "and, with the menu open, none of its buttons");
        }
        Check(XInputGetState(XUSER_MAX_COUNT, &state) != ERROR_SUCCESS, "a pad that can't exist stays an error");
    }
    Check(imported() == real, "ViceX stopping gives the import back");
}

// XInputGetStateEx as CoroQ has it: looked up by its number and kept in the
// program's own data, from its first look at a controller on.
void* volatile g_keptGetStateEx = nullptr;

void XInputKeptTests() {
    using vicex::gta6::XInputPadHold;
    using GetStateEx = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);
    const HMODULE xinput = LoadLibraryExW(L"xinput1_4.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    void* const real = xinput == nullptr ? nullptr : reinterpret_cast<void*>(GetProcAddress(xinput, MAKEINTRESOURCEA(100)));
    Check(real != nullptr, "Windows has XInputGetStateEx");
    if (real == nullptr) return;
    XINPUT_STATE state{};
    const DWORD realResult = reinterpret_cast<GetStateEx>(real)(0, &state);
    {
        XInputPadHold hold(true);
        g_keptGetStateEx = real;
        hold.MenuOpenThisFrame();
        Check(g_keptGetStateEx == real, "in the other hosts, a kept XInputGetStateEx isn't looked for");
    }
    g_keptGetStateEx = nullptr;
    {
        XInputPadHold hold(true, true);
        hold.MenuOpenThisFrame();
        g_keptGetStateEx = real;  // the host's first look at a controller comes later
        hold.MenuOpenThisFrame();
        Check(g_keptGetStateEx == real, "it's looked for once each time the menu opens, not in every frame");
        Sleep(400);  // the menu closed
        hold.MenuOpenThisFrame();
        Check(g_keptGetStateEx != real, "CoroQ's kept XInputGetStateEx is hooked the next time it opens");
        const auto asked = reinterpret_cast<GetStateEx>(g_keptGetStateEx);
        const DWORD result = asked(0, &state);
        Check(result == realResult, "and gives the real function's answer");
        if (result == ERROR_SUCCESS) {
            Check((state.Gamepad.wButtons & vicex::gta6::kPadMenuButtons) == 0, "with none of the menu's buttons");
        }
        Check(asked(XUSER_MAX_COUNT, &state) != ERROR_SUCCESS, "a pad that can't exist stays an error there too");
    }
    Check(g_keptGetStateEx == real, "ViceX stopping gives it back");
    g_keptGetStateEx = nullptr;
}

// What the game's files are called in memory, by host.
void ImageNameTests() {
    using vicex::gta6::IsGameImageName;
    Check(IsGameImageName(L"darner-image-fedcba9876543210.dll") && IsGameImageName(L"larp-image-0123456789abcdef.dll") &&
              IsGameImageName(L"tequila-image-0123456789abcdef.dll") && IsGameImageName(L"xbox-image-0123456789abcdef.dll") && IsGameImageName(L"bogdy-image-0123456789abcdef.dll") &&
              IsGameImageName(L"larp-image-0123456789ABCDEF.DLL") &&
              IsGameImageName(L"suspect-image-0123456789abcdef.dll") && IsGameImageName(L"coroq-image-0123456789abcdef.dll") &&
              IsGameImageName(L"kelvaroq-image-0123456789abcdef.dll") &&
              IsGameImageName(L"leonida-image-0123456789abcdef.dll"),
          "each host's name for the game is known");
    Check(!IsGameImageName(L"-image-0123456789abcdef.dll") && !IsGameImageName(L"disk-image-tools.dll") &&
              !IsGameImageName(L"larp-image-0123456789abcdef.exe") && !IsGameImageName(L"vicex_core.dll") && !IsGameImageName(L""),
          "other modules aren't the game");
}

void TitleTests() {
    using vicex::gta6::FpsFromDarnerTitle;
    Check(FpsFromDarnerTitle(L"Americas | Darner v2026.12.03.01 35 fps 28.8 ms/frame 5130 draws/frame") == 35.0f,
          "darner's title: the frame rate");
    Check(FpsFromDarnerTitle(L"Americas | darner 35 fps 28.8 ms/frame 5130 draws/frame") == 35.0f,
          "post-merge darner's title: the frame rate");
    Check(FpsFromDarnerTitle(L"Americas | Darner v2026.12.03.01 35 fps (frame gen 70 fps) 28.8 ms/frame") == 70.0f,
          "darner's title: frame generation's rate, the one on screen");
    Check(FpsFromDarnerTitle(L"Americas | darner 35 fps (frame gen 70 fps) 28.8 ms/frame") == 70.0f,
          "post-merge darner's title: frame generation's rate, the one on screen");
    Check(FpsFromDarnerTitle(L"Americas | larp 61 fps 16.4 ms/frame 5130 draws/frame") == 61.0f, "larp's title");
    Check(FpsFromDarnerTitle(L"Americas | DarlingLucia 60 fps 16.6 ms/frame 5130 draws/frame") == 60.0f, "DarlingLucia's");
    Check(FpsFromDarnerTitle(L"Americas | Mandy 2.2.1 59 fps 16.9 ms/frame 5130 draws/frame") == 59.0f, "Mandy's, after its version");
    Check(FpsFromDarnerTitle(L"Americas | 58 fps 17.2 ms/frame 5130 draws/frame") == 58.0f, "Tequila's, with no name");
    Check(FpsFromDarnerTitle(L"GRAND THEFT AUTO 6 - BY BOGDY | bogdy 57 fps 17.5 ms/frame 5130 draws/frame") == 57.0f, "victory-bogdy's");
    Check(FpsFromDarnerTitle(L"Americas | DarlingLucia 60 fps (frame gen 118 fps) 16.6 ms/frame") == 118.0f, "with frame generation");
    Check(FpsFromDarnerTitle(L"VIctory Suspect - NVIDIA Edition v2.4.0 | 26.2 Real FPS") == 26.2f &&
              FpsFromDarnerTitle(L"VIctory Suspect v2.4.0 | 118.0 Real FPS") == 118.0f,
          "VIctory Suspect's");
    Check(FpsFromDarnerTitle(L"VIctory Suspect v2.4.0 | -- Real FPS") < 0.0f && FpsFromDarnerTitle(L"VIctory Suspect v2.4.0") < 0.0f &&
              FpsFromDarnerTitle(L"60 Real FPS") < 0.0f,
          "and none while it has none");
    Check(FpsFromDarnerTitle(L"GRAND THEFT AUTO 6 - BY BOGDY") < 0.0f && FpsFromDarnerTitle(L"Americas | capped at 60 fps") < 0.0f &&
              FpsFromDarnerTitle(L"60 fps 16 ms/frame | Americas") < 0.0f,
          "a title without a host's rate: none");
    Check(FpsFromDarnerTitle(L"Americas") < 0.0f, "a title without darner's rate: none");
    Check(FpsFromDarnerTitle(L"Suspect Classic 3.0.0 | 26.2 Real FPS") == 26.2f && FpsFromDarnerTitle(L"Suspect Classic 3.0.0 | -- Real FPS") < 0.0f,
          "Suspect Classic's");
    Check(FpsFromDarnerTitle(L"Americas | Suspect Native v2026.12.25.01 35 fps (frame gen 70 fps) 28.8 ms/frame") == 70.0f, "Suspect Native's");
    Check(FpsFromDarnerTitle(L"Americas 60 fps | Darner v1 starting") < 0.0f, "only a rate after darner's mark");
    Check(FpsFromDarnerTitle(L"Americas 60 fps | darner starting") < 0.0f, "only a rate after lowercase darner's mark");
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc < 2) {
        std::printf("usage: clock_test <clock_fake_image.dll>\n");
        return 2;
    }
    SearchTests();

    const auto folder = std::filesystem::temp_directory_path() /
                        ("vicex-clock-test-" + std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(folder);
    vicex::log::Open(folder);
    PadHoldTests();
    HostTests();
    XInputHoldLogicTests();
    XInputHoldHookTests();
    XInputKeptTests();
    ImageNameTests();
    TitleTests();

    const auto imagePath = folder / "darner-image-fedcba9876543210.dll";
    std::filesystem::copy_file(argv[1], imagePath, std::filesystem::copy_options::overwrite_existing);
    HMODULE fake = LoadLibraryW(imagePath.c_str());
    Check(fake != nullptr, "the stand-in image loads");
    if (fake == nullptr) return 1;
    using Fn = void (*)();
    using AddressesFn = void (*)(const void**, const void**, const void**);
    const auto start = reinterpret_cast<Fn>(GetProcAddress(fake, "fake_start"));
    const auto stop = reinterpret_cast<Fn>(GetProcAddress(fake, "fake_stop"));
    const auto beginStory = reinterpret_cast<Fn>(GetProcAddress(fake, "fake_begin_story"));
    const auto addresses = reinterpret_cast<AddressesFn>(GetProcAddress(fake, "fake_addresses"));
    if (start == nullptr || stop == nullptr || beginStory == nullptr || addresses == nullptr) {
        Check(false, "the stand-in exports its functions");
        return 1;
    }
    start();

    vicex::gta6::GameImage image;
    Check(vicex::gta6::FindGameImage(1u << 20, image), "the image is found by its name");
    vicex::gta6::GameClock clock;
    Check(clock.Locate(image), "the clock is found in the image's code");
    const void* time = nullptr;
    const void* pause = nullptr;
    const void* msPerMinute = nullptr;
    addresses(&time, &pause, &msPerMinute);
    const auto rva = [&](const void* at) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(at) - image.base); };
    Check(clock.Layout().time == rva(time) && clock.Layout().pause == rva(pause) &&
              clock.Layout().msPerMinute == rva(msPerMinute),
          "and points at the stand-in's clock");

    Check(!clock.Running(), "before the story the clock isn't running");
    beginStory();
    Check(clock.Running(), "once it starts, it is");

    using namespace std::chrono_literals;
    Check(clock.SetPaused(true) && clock.Paused(), "the clock can be stopped");
    std::this_thread::sleep_for(60ms);  // the stand-in finishes a step it began before the pause
    Check(clock.Set(7, 30), "the time can be set");
    int hour = -1, minute = -1;
    Check(clock.Read(hour, minute) && hour == 7 && minute == 30, "it reads back 7:30");
    std::this_thread::sleep_for(150ms);
    Check(clock.Read(hour, minute) && hour == 7 && minute == 30, "stopped, it stays at 7:30");
    Check(clock.SetPaused(false) && !clock.Paused(), "it can be started again");
    std::this_thread::sleep_for(200ms);
    Check(clock.Read(hour, minute) && hour == 7 && minute > 30, "and then it moves on from 7:30");
    Check(!clock.Set(24, 0) && !clock.Set(7, 60), "a time that doesn't exist isn't set");

    stop();
    FreeLibrary(fake);
    std::error_code error;
    std::filesystem::remove_all(folder, error);
    std::printf(g_failures == 0 ? "clock: all checks passed\n" : "clock: %d checks failed\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
