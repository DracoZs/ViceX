# Architecture

ViceX is a C++17 core with one adapter, GTA VI on PC run by VODKA, larp, darner or one of the builds made from larp (LarpMoreBetter, Tequila, DarlingLucia, victory-bogdy, Suspect, CoroQ, Kelvaroq, Mandy), loaded by the game build from its mods folder, where a `.bat` installer puts it. The rule that holds it together: **the core never talks to the game directly**. Everything game-specific goes through the `IGame` interface.

```
   darner (game_scarlett_master.exe on PC)
     │ LoadLibraryW on every DLL at the top of the mods folder
┌────▼─────────────────────┐
│ src/darner → vicex.dll   │  loader: copies the core to %TEMP%, loads it,
│                          │  calls ws_start / ws_stop, reloads new builds
└────┬─────────────────────┘
     │ ws_start(modsFolder)
┌────▼─────────────────────┐      ┌──────────────────────────────┐
│ src/gta6 →               │ IGame│ src/core (no game code)      │
│   vicex\vicex_core.dll   ◄──────┤ Trainer: options, settings,  │
│ Gta6Game, Overlay,       │      │   profiles, help             │
│ TextPrompt, CoreMain     │      │ Menu: pages, favorites,      │
│                          │      │   recent, search, drawing    │
└──────────────────────────┘      │ Holo, Animation, Overlays,   │
                                  │   PadInput, Settings         │
                                  └──────────────────────────────┘
```

There's a second adapter, `src/pengvin`, for PengVIn on Linux: [PENGVIN.md](PENGVIN.md).

## The core (`src/core`)

| File | Role |
|---|---|
| `IGame.h` | Everything the core needs from a game: drawing, input blocking, player, vehicles, weapons, world, teleports, settings storage. `Supports` lets an unfinished adapter hide what it can't do yet; `GameOptions` lets it add options only its game has (toggles, actions and choices) to the menu's pages. |
| `Trainer.*` | Builds the menu, applies per-frame features, saves and loads settings, profiles, favorites and recent options, holds every option's help text (`AddHelp`). |
| `TrainerExtras.cpp` | The trainer's keys page, quick wheel, prompts, rules and add-ons. |
| `AddOns.*` | Reads and writes add-ons and rules as text, and says which options they may use ([ADDONS.md](ADDONS.md)). |
| `Shapes.h` | The rounded boxes and discs that the menu, the quick wheel and the prompts are drawn with. |
| `Lang.*`, `lang/` | The menu's languages: six built in (`rows-*.inc`), the rest read from `vicex\lang` (the repository's `lang/*.txt` are packed there). |
| `Menu.*` | Pages and items (submenu, action, toggle, choice), navigation, search, favorites, recent options, announcements, and all drawing, in two styles: Obsidian (solid, with the logo's neon) and Hologram. |
| `LogoGeometry.h` | Where the capitals sit in the wordmark images and the corners of the X's outline, so the neon follows the logo exactly. |
| `Holo.*` | The hologram look: glass, edges, scanlines, light sweep, color split, flicker. |
| `Animation.h` | Values that ease toward a target over time. |
| `Overlays.*` | Speedometer, coordinates, FPS counter. |
| `PadInput.*` | Turns held gamepad buttons into menu actions with key repeat. |
| `Settings.*` | Reads and writes `key=value` text, tolerant of broken input. |
| `Brand.h`, `Version.h` | Colors, timings, name and version. |

Each option has a stable key, `Page/Label` (for example `Player/God mode`). Favorites, recent options, help text and `IGame::Supports` all refer to options by key, so they survive reordering. `PageOrders()` in `Trainer.cpp` says what comes first on each page (`Menu::ArrangePage`), and `kEssentials` which options the first page, Essentials, brings together from the others.

### Frame loop

Each frame the adapter calls `Trainer::Tick(now)`: features that must be re-applied every frame run, the menu updates its animations and draws through `IGame`, and settings are saved if they changed (checked once a second). Input arrives as `Trainer::OnAction` calls between frames.

## The loader (`src/darner`)

darner loads every DLL at the top of `%LOCALAPPDATA%\darner\mods` with `LoadLibraryW` before the game starts. ViceX ships in the same shape as worldsmith, the first GTA VI mod for darner: a small loader at the top of the mods folder and the trainer in a folder of its own. `ModFormat.h` describes the layout and the two exports they share, `ws_start(modsFolder)` and `ws_stop()`.

`Loader.cpp` builds `vicex.dll`. On a thread of its own (nothing heavy runs under the loader lock), it copies `vicex\vicex_core.dll` to `%TEMP%\vicex-live` and loads the copy, so the file can be replaced while the game runs, then calls `ws_start` with the mods folder. With `vicex\vicex.dev` present (for working on ViceX; players don't need it) it watches the core and, when a new build replaces it, calls `ws_stop`, unloads it and starts the new one. It writes its lines to `vicex\vicex.log`, marked `loader:`.

While the core runs, the loader looks every two seconds for a multiplayer session: VI:MP's server variable, darner's own log of this process saying that a session began (Darner Native names that log in `DARNER_LOG_FILE`), or one of the threads a co-op session keeps under a name of its own (Mandy's, or Menyoo's in a room). On a hit it stops the core and stays idle until the game is started again.

## The safety net (`src/gta6`)

| File | Role |
|---|---|
| `SaveGuard.*` | Finds the host's saves (its data folder variables, then its usual places), and copies them on a thread of its own to `%LOCALAPPDATA%\ViceX\save-copies\<host>`: at the start, before an option that changes the save, and when asked. The same saves aren't copied twice. Only reads the saves. |
| `CrashReport.*` | Keeps `vicex\session.txt` (when it began, the last 12 options used, minutes in play, mods) and, at the next start, looks in the host's `crashes.log` for that process: whose code it stopped in, from the module names. Writes `vicex\last-crash.txt`. |
| `FpsCost.h` | Microseconds of the game's thread to frames per second. |
| `Gta6GameTrust.cpp` | The menu's side: Tools > Save copies, FPS cost, Last crash, and the note each option shows (`IGame::OptionNote`). `GameActions` times each part of its work and each kept call; the averages of the last second are what the menu reads. |

## The installer (`installer\`)

Players get one download, `ViceX-<version>.zip`, and install ViceX as a mod: the game build loads it from its `mods` folder (VODKA: beside `vodka.exe`; larp: beside its `bin` folder; darner: `%LOCALAPPDATA%\darner\mods` or its `folders.txt` home; Tequila: beside its `bin` folder, `runner\mods`; DarlingLucia: `Mods` in its launcher's data folder; victory-bogdy: beside `victory-amd.exe`; Suspect: `%LOCALAPPDATA%\Suspect\mods`, `VIctorySuspect` up to 2.4; CoroQ: `%LOCALAPPDATA%\Coroq\mods`, and Kelvaroq: `%LOCALAPPDATA%\Kelvaroq\mods`, where the player then switches it on; Mandy: beside `leonida.exe`). What tells the builds apart in the running game is in `src/gta6/Host.h`. Nothing stays open and nothing is injected. The installer is two batch files, plain text players can read; each is a short `cmd` header that runs the PowerShell after a marker line in the same file with Windows PowerShell 5.1 (read and run as text, so no execution policy is changed). It replaced the ViceX launcher and its setup (`src/launcher`, `src/setup`, 2.x, about 14 000 lines), removed on 2026-12-17: see ADR-010 in the design notes.

| File | Role |
|---|---|
| `install.bat` | A menu ([1] LarpCity or LarpMoreBetter, [2] darner, [3] Tequila, [4] DarlingLucia, [5] victory-bogdy, [6] vodka-continued or VODKA, [7] Suspect, [8] CoroQ, [9] Kelvaroq, [M] Mandy, [F] a folder the player shows, [R] remove, [B] put back the previous version) or the same from the command line (`larp`, a folder or exe, `/remove`, `/restore`, `/list`, `/y`, `/nopause`). Finds the builds from a running game, `%LOCALAPPDATA%\ViceX\installs.txt`, the old launcher's `launcher.json`, VODKA's and vodka-continued's `launcher-config.json` (one folder for both), `HKCU\Software\VODKA`, `HKCU\Software\Vodka Continued` and its `%LOCALAPPDATA%\Vodka Continued` and Tequila's uninstall entry (read only), darner's, DarlingLucia's, Suspect's, CoroQ's and Kelvaroq's homes, victory-bogdy's `launcher\versions`, and a shallow look through the usual folders, and knows a build by its files (`vodka.exe`, `vodka-continued.exe`, `bin\larp*.exe`, `darner*.exe`, `darner-settings.txt`, `bin\tequila.exe`, `DarlingLucia.exe`, `victory-amd.exe`, `victory-suspect.exe`, `Coroq.exe`, `coroq-engine.exe`, `Kelvaroq.exe`, `kelvaroq-engine.exe`, `leonida.exe`). Checks the zip's `mods` against `mods\vicex\SHA256SUMS.txt`; waits while the game runs or `vicex.dll` is in use; saves what it replaces in `<build>\ViceX-backup\<time>` (the last 3); copies the files on the list, keeping the player's (`settings.ini`, logs, profiles) and taking out files an older ViceX listed that this one doesn't; checks the copies; for darner, sets `DARNER_MODS=1` in `darner-settings.txt` (the old file backed up); for DarlingLucia, `allowNativeMods` in `launcher-settings.json`, the same way; for CoroQ and Kelvaroq, only tells the player where to switch the mod on (that list is the player's to change, so the installer leaves it alone); records the install. No administrator rights, no registry writes, no network. |
| `update.bat` | Reads GTA Hub's public release list (`/api/v1/repos/Draco/ViceX/releases`), takes the newest `v<version>` release with a `ViceX-<version>.zip` (betas with `/beta`), compares it with `installs.txt`, and only after the player's yes downloads it with Windows' `curl.exe` (https only), checks it against the release's `SHA256SUMS.txt`, extracts it to `%TEMP%` and runs that version's `install.bat` for each build behind. `/check` only looks. |
| `restore-save.bat` | Puts back one of the copies `SaveGuard` made: lists them, checks the one picked is whole, waits for the game to close, copies the saves there are now (`-before-restore`, never deleted), copies the picked one beside them and swaps by renaming, so a failure leaves the saves as they were. It only ever writes a folder named `saves`. Also in `mods\vicex`. No network, no registry. |
| `INSTALL.txt` | The steps for players, and how to do it by hand ([MANUAL-INSTALL.md](MANUAL-INSTALL.md)). |

Test hooks (`VICEX_INSTALLER_HOME`, `VICEX_TEST_LOCALAPPDATA`, `VICEX_TEST_SEARCH`, `VICEX_UPDATE_FEED`) keep `tests/installer_integration.mjs` inside its own folder: with them set nothing on the PC outside it is read, and the release list may be a local file.

Developers try builds without installing them: ViceX Dev (`tools/dev/ViceX-Dev.ps1`) keeps builds in `%USERPROFILE%\vicex-<build>-versions`, copies the chosen one to `%USERPROFILE%\vicex-<build>`, and `vicex-inject.exe` (`tools/dev/vicex-inject.cpp` with `tools/dev/GameProcess.*`, the old launcher's process and `LoadLibraryW` code) loads it into the running game. Players never get these.

## The release (`tools/package.mjs`)

ViceX is published on [GitHub](https://github.com/DracoZs/ViceX/releases) and GTA Hub, the same zip on both. `tools/package.mjs` packs `release\v<version>\` with `ViceX-<version>.zip` and its `SHA256SUMS.txt`. `tools/make-release-zip.mjs` writes the zip: `install.bat`, `update.bat` and `INSTALL.txt` at the top, and under `mods\` the mod (`vicex.dll`, the `vicex` folder with the core, the menu images, the optional data and translations, TERMS, `build.json` with the product and version, and `SHA256SUMS.txt` for every file of `mods`). A settings.ini, log or `vicex.dev` left in the build folder never goes in. The version is `kVersion` in `src/core/Version.h`; nothing in the installer names one.

## Tests

### The self-test, in the real game

`src/core/AutoTest.*` uses every option of the menu in a running game, one after another, and writes what each did to `vicex\autotest.log`. It's for developing ViceX: it runs only when `vicex\autotest.txt` exists, and players have nothing of it in the menu.

`tools/dev/autotest.ps1 -Zip <ViceX zip>` runs it on a copy of VODKA (or of LarpMoreBetter, with `-Lmb <folder>`) with a copy of the saves, in `build\autotest`: it starts the game, starts it again when it ends or stops, and writes `run\report.md` (`tools/autotest-report.mjs`). It refuses to start while a game is open, and only closes the one it started. Leave the PC to it: the game waits for a key at each start, and it isn't given one while somebody is using another window.

- **What it tries**: what an add-on may set, all choices of a short list and four of a long one, two vehicles of each spawner page. Not what stays in the save, the missions, or what asks for typing; the report lists those with the reason. `vicex-features.exe <data folder> --plan-tests` prints the plan without a game.
- **What it can tell**: whether the game went on, what ViceX and the game's side said, and for the options in `Expectations()` whether what they change did change. `ran` isn't `worked`: a person has to look at those.
- **After a crash**: the option being tried, and those of the 20 seconds before, are tried again alone at the end for longer. Only one that ends the game again is reported as confirmed.
- **First of all** it measures the frame rate with the menu closed, open and moving, three times each.

| Check | Covers |
|---|---|
| `tests/core_tests.cpp` | The core against a fake game: menu behavior, every feature group, settings, favorites, recent options, profiles, help, input, hiding unsupported options, the spawner's kinds and pages, choices the game fills in later, and rows that don't overlap on 16:9, 4:3 and 21:9. |
| `tests/darner_loader_test.cpp` | The real `vicex.dll` with a stand-in core (`tests/darner_fake_core.cpp`): the start, the mods folder passed to `ws_start`, the copy in `%TEMP%`, the reload and the log. |
| `tests/probe_test.cpp` | The probe against a stand-in image with a fast clock (`tests/probe_fake_image.cpp`): what it picks, that it finds the image, records, saves, and names the minutes first. |
| `tests/clock_test.cpp` | The clock search on bytes (found, overlapping pieces, two clocks that disagree, look-alikes, a function cut off), the clock against a stand-in image whose clock runs fast (`tests/clock_fake_image.cpp`): found, waiting for the story, set, stopped and started; and darner's menu page on a page of its own. |
| `tests/player_test.cpp` | The player: positions in 32 m cells, the search for the pointer to the player on bytes and in a stand-in image (this exe), the position and facing of a stand-in player, moving it, and refusing to move one whose parts don't point back at each other. |
| `tests/actions_test.cpp` | A host's own jump at the start of a function, and ViceX's script hook before it, run as machine code (`HostJump.h`, `ScriptStub.h`). The game actions on bytes: the places by their patterns (across pieces, twice, misaligned), the natives by their handlers (short and near jumps, a hash at two handlers, a handler outside every function), and the names' hashes. GameDirect: positions in cells, the camera's projection on different screens, the vehicle kinds, and an entity pool walked in the test's own memory (used and free slots, range, the player skipped). |
| `tests/watch_test.cpp` | The watchpoints on the test's own process: reading `watch.txt` (good lines, bad lines, four watches at most), debug register 7's bits, hits logged from a thread writing a variable, `watch.txt` changed while it runs, and writes still fine after the watcher is gone. |
| `tests/overlay_test.cpp` | ViceX's window and a stand-in game window that goes over it: ViceX's comes back on top while it stays on screen, hides when the game isn't in front, and is on top when shown again. |
| `tests/prompt_test.cpp` | The text box, typed in for real on a desktop nobody sees: digits and commas in amounts, the caret beside a comma, an amount that won't do, Enter, Esc, and closing when ViceX is unloaded. With a folder, it saves pictures of the field. |
| `tests/pads_test.cpp` | PS4 and PS5 reports written by their documented layout, read and rewritten; several controllers as one; the menu's buttons kept from the game in SDL's table (a stand-in, or a real `SDL3.dll` given as argument) and in the program's own reads, with a pipe for the device; a file read of the same bytes left alone. |
| `tests/native_test.cpp` | The native engines (Darner's, Mandy's, LarpMoreBetter's, Tequila's and Suspect's), where the game is the process's own program: finding it, and holding the menu's keys and the controller against a stand-in `darner_native.dll` or `leonida_native.dll` (`tests/darner_fake_native.cpp`) by its imports, the address it keeps and the window's messages, and giving everything back. |
| `tests/installer_integration.mjs` | The real `install.bat` and `update.bat`, run by `cmd.exe`, against stand-in folders of each game build, stand-in payloads and release zips packed by `make-release-zip.mjs` from a stand-in build, offered by a local release list: finding each build (by name, exe, `bin\larp.exe`, darner.exe's folder), install, update keeping the options and taking out files the new version hasn't, `/restore`, `/remove`, `/list`, the last 3 backups kept, darner's `DARNER_MODS=1` with its other lines kept, the menu with typed answers, a damaged zip, a zip without its `mods`, a folder that isn't a build, `vicex.dll` held open, the zip's layout, and `update.bat`'s check, no, yes, up to date, betas and a download that doesn't match its checksum. |
| `tests/restore_save.mjs` | The real `restore-save.bat` against stand-in saves and copies: putting one back, going back again, a copy that lost a file, a note that points elsewhere, a save in use, and a run cut off halfway. |
| `tests/inject_test.cpp` | The developers' injection (`tools/dev/GameProcess.*`) against a stand-in game: finding it and its window, loading a DLL into it, its modules. |
| `tests/autotest_report.mjs` | The report of the self-test (below) from a made-up log: a crash confirmed, one that happened once, and the rest in their groups. |
| CI (`.github/workflows/ci.yml`) | All of them with MSVC on Windows, then `tools/package.mjs` packs the release zip, kept for 14 days. |
