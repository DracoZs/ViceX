# ViceX on PengVIn

[PengVIn](https://radicle.network/nodes/iris.radicle.network/rad:z2K8fticzSEZb5PF9YDFk2GHY3V3b) runs GTA VI on Linux, from the player's own copy. It has a public interface for mods, `pengvin_mod.h`, under the MIT license; ViceX uses that header and nothing else of PengVIn's. It's a mod like any other: a folder with `mod.toml` and a Linux library.

## Where it stands (December 2026)

| | |
|---|---|
| Written | The whole adapter, `src/pengvin` |
| Compiled | For Linux x86-64, with Zig's C++ compiler (Clang), from Windows; needs glibc 2.27 or newer. For the tests, with Visual Studio |
| Tested | The same code, on Windows, against a stand-in for PengVIn (`tests/pengvin_test.cpp`). The Linux library itself has never been run |
| Tried in PengVIn or in the game | **No**: ViceX's developers only have Windows. It's published as a test version, so players with PengVIn can try it and report |

## How it's made

PengVIn calls a mod from three threads, and only one may run the game's commands:

| Thread | File | What it does |
|---|---|---|
| The game's script thread (`tick`) | `Script.*` | Everything that touches the game: jobs done once, options kept up, movement, teleports, spawns |
| The HUD's (`overlay`) | `Game.*`, `Screen.*` | The menu (the same `src/core` as on Windows), at most 60 times a second; the frames in between draw the same picture again |
| The input's (`on_key`, `on_gamepad`) | `Input.*` | Which keys are ViceX's and which the game's |

`Mod.cpp` ties them together. The menu leaves what it wants in `Script`, and never waits for the game. The tables that both versions use (native hashes, weathers, scenes, loadouts, files) are the headers in `src/gta6` without Windows in them.

An option is kept up with `Script::Hold`: a command every so many ticks while the menu asks for it, and the one that undoes it when it stops asking. After a load it's given again. The commands an option needs are checked with PengVIn's `natives.exists`; if one is missing, the option isn't shown.

Vehicles are made by PengVIn itself, with its `pengvin:spawn_vehicle` event. If nobody answers it, ViceX says so.

## Letters

PengVIn draws text with a font of its own, built into it: English letters, digits and a few signs. Anything else comes out as `?`, and the fonts of the system are never used. So ViceX writes the other eleven languages itself:

- `Fonts.*` opens `libfontconfig.so.1` and `libfreetype.so.6` with `dlopen` when ViceX starts. ViceX ships neither and isn't linked to them. Fontconfig is asked, on a thread of its own, for the best fonts of each language and the ones that add letters to them; that also gives Chinese and Japanese their own forms of the same characters. FreeType draws the letters.
- `Letters.*` puts each letter once on a 1024 x 1024 canvas of PengVIn's (six at most, 24 MB; when all are full it starts again) and draws a text as pieces of it, with one `draw_mesh` for each run of text. New letters get about a millisecond a picture, so a page of them can take a few pictures to be complete.
- English stays in PengVIn's font, except for what it can't write, such as the other languages' names or something you type.
- `Screen::MenuLanguage` looks at some of the menu's texts when the language changes. If FreeType, Fontconfig, a font or PengVIn's `draw_mesh` is missing, the menu is shown in English, with a notice and a line in the log. The player's choice is kept, for when the font is there.

## What's left out

- Everything that uses ViceX's own way into the game's memory and functions, which is for the Windows builds: wardrobe, body, stats, money, paint, neon, bodyguards, missions, gravity, sea level, clock speed, a chosen wanted level, drift.
- Options on people and vehicles near you, ESP, objects, challenges, the free camera.
- Infinite ammo, Full ammo and Refill ammo: their natives do nothing in this build of the game.
- The clipboard, for rules and add-ons: PengVIn gives mods none. Add-on files work, in `.pengvin/data/vicex/addons`.

Four options use natives that ViceX doesn't use on Windows, with the arguments PengVIn's own cheat menu gives them: Repair, Time, Freeze time and Weather. On Windows, `SET_VEHICLE_FIXED` made the game fail; there it isn't used.

## Building

```
pengvin/build.sh                                         # on Linux, with GCC 9 or Clang 10, or newer
CXX="zig c++ -target x86_64-linux-gnu.2.31" sh pengvin/build.sh   # anywhere with Zig and a shell, Git Bash too
node tools/package-pengvin.mjs --data <data folder>      # build/pengvin/vicex and release/ViceX-PengVIn-<version>.zip
```

The tests run on Windows: `build\rebuild-release.bat` once, `node tools/package-pengvin.mjs --data ...`, `build\build-pengvin-tests.bat`, then `build\pengvin_test.exe` from the repository's folder. The other languages need a FreeType library: `build\pengvin_test.exe build\pengvin\vicex <freetype .dll> [folder for pictures]`; without one that part is skipped, and says so.

## To try first in the game

1. The menu opens with F4 and with RB + right, and the game doesn't hear the menu's keys.
2. The text is the right size and in its place, in English and in another language.
3. God mode on and off; teleport to a waypoint; Time; Weather.
4. Spawn a car: it appears ahead of you and you're put in it.
5. FPS with the menu closed and open, against PengVIn without ViceX.
