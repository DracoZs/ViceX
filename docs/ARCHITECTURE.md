# Architecture

ViceX is a C++17 core with one adapter, GTA VI on PC run by darner or larp, and a launcher that installs and loads it. The rule that holds it together: **the core never talks to the game directly**. Everything game-specific goes through the `IGame` interface.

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

## The core (`src/core`)

| File | Role |
|---|---|
| `IGame.h` | Everything the core needs from a game: drawing, input blocking, player, vehicles, weapons, world, teleports, settings storage. `Supports` lets an unfinished adapter hide what it can't do yet; `GameOptions` lets it add options only its game has (toggles, actions and choices) to the menu's pages. |
| `Trainer.*` | Builds the menu, applies per-frame features, saves and loads settings, profiles, favorites and recent options, holds every option's help text (`AddHelp`). |
| `Menu.*` | Pages and items (submenu, action, toggle, choice), navigation, search, favorites, recent options, announcements, and all drawing, in two styles: Obsidian (solid, with the logo's neon) and Hologram. |
| `LogoGeometry.h` | Where the capitals sit in the wordmark images and the corners of the X's outline, so the neon follows the logo exactly. |
| `Holo.*` | The hologram look: glass, edges, scanlines, light sweep, color split, flicker. |
| `Animation.h` | Values that ease toward a target over time. |
| `Overlays.*` | Speedometer, coordinates, FPS counter. |
| `PadInput.*` | Turns held gamepad buttons into menu actions with key repeat. |
| `Settings.*` | Reads and writes `key=value` text, tolerant of broken input. |
| `Brand.h`, `Version.h` | Colors, timings, name and version. |

Each option has a stable key, `Page/Label` (for example `Player/God mode`). Favorites, recent options, help text and `IGame::Supports` all refer to options by key, so they survive reordering.

### Frame loop

Each frame the adapter calls `Trainer::Tick(now)`: features that must be re-applied every frame run, the menu updates its animations and draws through `IGame`, and settings are saved if they changed (checked once a second). Input arrives as `Trainer::OnAction` calls between frames.

## The loader (`src/darner`)

darner loads every DLL at the top of `%LOCALAPPDATA%\darner\mods` with `LoadLibraryW` before the game starts. ViceX ships in the same shape as worldsmith, the first GTA VI mod for darner: a small loader at the top of the mods folder and the trainer in a folder of its own. `ModFormat.h` describes the layout and the two exports they share, `ws_start(modsFolder)` and `ws_stop()`.

`Loader.cpp` builds `vicex.dll`. On a thread of its own (nothing heavy runs under the loader lock), it copies `vicex\vicex_core.dll` to `%TEMP%\vicex-live` and loads the copy, so the file can be replaced while the game runs, then calls `ws_start` with the mods folder. With `vicex\vicex.dev` present (for working on ViceX; players don't need it) it watches the core and, when a new build replaces it, calls `ws_stop`, unloads it and starts the new one. It writes its lines to `vicex\vicex.log`, marked `loader:`.

## The launcher (`src/launcher`)

`ViceX.exe` is the one program players run. It doesn't carry the mod: it finds the hosts, installs and updates a ViceX edition for each from GTA Hub, loads it into the game and updates itself. Version 2.2.0 (`LauncherVersion.h`), released apart from ViceX's own version. It runs the same portable or installed by `ViceX-Setup.exe` (below).

| Piece | Role |
|---|---|
| `Products.*` | What the launcher knows how to install: the launcher itself (GTA Hub `Draco/ViceX-Larp`, tags `launcher-v<version>`, asset `ViceX-Launcher-<version>.exe`) and one edition per host (darner from `Draco/ViceX-darner`, larp from `Draco/ViceX-Larp`; tags `v<version>`, asset `ViceX-payload-<version>.zip`, or an older release's `ViceX-<version>.exe` with the payload inside). Every asset is checked against the release's `SHA256SUMS.txt`. |
| `Releases.*`, `SemVer.*`, `Json.*`, `WinHttp.*` | GTA Hub's public Gitea API (`/api/v1/repos/<owner>/<repo>/releases`), read without any account or key; the newest release per product (betas only if the player asks for them), cached in the state file for when GTA Hub can't be reached. The production build talks HTTPS only. |
| `Updater.*`, `Installs.*`, `Sha256.*`, `Zip.*`, `PeFile.*` | A download in `%LOCALAPPDATA%\ViceX\downloads` (resumed with Range after a cut, retried, cancelable), its checksum, the payload's `vicex/build.json` (right edition and version), unpacked next to the install as `.new`, then swapped in: the old one stays as `.previous` and comes back if anything fails. `settings.ini`, `vicex.log` and the player's other files move across. *Restore previous* swaps back. |
| `HostReleases.*` | What the hosts' makers have out: larp's and VODKA's public release lists on GitHub (`larpcity/larp`, Windows releases only; `skuza-oss/vodka`), read with each check when *Compare the hosts with their releases* is on, cached like GTA Hub's. The installed host's version comes from its own files (LarpCity's `BUILD.txt`, the version resource of `vodka-launcher.exe`), never from a list in the launcher; a newer release only shows a notice and a link to its page: the launcher never downloads a host. darner publishes no list, so it's never compared. |
| `LauncherState.*`, `Hosts.*` | `%LOCALAPPDATA%\ViceX\launcher.json` (settings, cache, activity); finding `darner.exe`/`larp.exe`/`vodka.exe` folders and running hosts, and the hosts' data folders (`HostDataDirs`: VODKA's from its `launcher-config.json`). The first start adopts an older single-folder install (`%USERPROFILE%\vicex`) as the edition it last ran in, settings included, without moving or deleting anything. |
| `SelfUpdate.*` | The launcher's own update: download, checksum and version checked, `ViceX.exe` renamed `.old`, the new one put in place and started with `--after-update`; if it doesn't confirm within 45 seconds it's moved to `.failed` and the old one comes back. |
| `LauncherApp.*` | The controller: a worker thread for checks and installs (never two checks at once), a game thread per launch with `Flow`, and the view the window draws. Nothing is downloaded without the player's yes in a dialog. |
| `Flow.*`, `WinSystem.*` | Waiting for the game inside the host and injecting `vicex.dll` with `LoadLibraryW`, as before. |
| `ui/Gfx.*`, `ui/LauncherUi.*`, `ui/Screens.*` | The window: Direct2D and DirectWrite, frameless with the system's shadow and rounded corners. Pages Home, Darner, LARP, Settings and Support, the first-start welcome, notifications, dialogs and toasts. Gfx draws multi-stop gradients, soft shadows, light running along borders, film grain, the ViceX mark as vector shapes lit per edition, and frosted glass (a Gaussian blur of what's behind a dialog, through `ID2D1DeviceContext`; a dimmed copy where that isn't available). Transitions (pages, staggered blocks, dialogs, toasts) draw at the display's rate while they move; steady loops while work goes on (spinners, progress, the check's sweep) at about 30 frames a second; the background's slow light at 20 a second, only while the window is in front and used in the last minute (a few percent of one core while it runs, nothing after); *Reduce motion* (or Windows' own setting) stills all of it. `--render-screens <folder>` draws every screen to PNGs with sample data, for checking the layout without a window. |
| `InstallLayout.*` | Where `ViceX-Setup.exe` installs (`%LOCALAPPDATA%\Programs\ViceX`, Start menu and desktop shortcuts, `HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\ViceX`), shared by the installer and the launcher, which shows *installed* or *portable* in Settings and keeps the Apps entry's version current after it updates itself. Test builds with `VICEX_TEST_HOME` use that folder, `HKCU\Software\ViceX-Test` and their own window and mutex names. |
| `main.cpp` | The window, one instance at a time, and the self-update's restart. A test build (`VICEX_TEST_ENDPOINTS`) also reads `VICEX_TEST_GTAHUB` (a local stand-in for GTA Hub) and `VICEX_TEST_HOME` (a scratch user folder) and runs `--smoke-test`. |

## The installer (`src/setup`)

`ViceX-Setup.exe` carries the launcher exe as a resource and installs it for the current user only: `%LOCALAPPDATA%\Programs\ViceX` (`ViceX.exe` and `Uninstall ViceX.exe`, a copy of the setup), a Start menu shortcut, a desktop one if chosen, and an entry in Windows' Apps list. Its manifest asks for no administrator rights (`asInvoker`, which also stops Windows from elevating it for its name), and it needs no internet. Its window is drawn with the launcher's Gfx.

| Piece | Role |
|---|---|
| `SetupOps.*` | Install: a running launcher is asked to close (as with its close button; a busy one, with a download running, says no and nothing changes); the new `ViceX.exe` is written as `ViceX.exe.new`, read back and checked (SHA-256 against the one inside the setup, a 64-bit exe of the expected version), then swapped in, the old one put back if that fails; shortcuts; the Apps entry. Uninstall: shortcuts (only ones that point at the installed exe), the Apps entry, the launcher's files; a short-lived hidden `cmd` deletes the running uninstaller and the folder, if empty, once it has exited. Settings and downloads in `%LOCALAPPDATA%\ViceX` only with `--remove-data` or the switch in its window; never the editions, darner or larp. |
| `SetupMain.cpp` | The window (install, update, repair, progress, done, error, uninstall), `--quiet` (`--no-desktop`, `--no-launch`, `--remove-data`) for scripts, and `--render-screens <folder>`. |
| `setup.rc`, `setup.manifest` | Icon, version (the launcher's), manifest and the embedded `ViceX-payload.exe`. Built by CMake (`vicex_setup`, after `vicex_launcher`). |

The exes aren't code-signed: there's no certificate for the project. SmartScreen may warn on a new version; the release's `SHA256SUMS.txt` covers both exes.

## The releases (`tools/package.mjs`)

ViceX is published on [GTA Hub](https://gtahub.st/). `tools/package.mjs` packs two releases into `release\`, each with its `SHA256SUMS.txt`: `v<version>\ViceX-payload-<version>.zip`, the mod for this repository's host (`vicex.dll` at the top, the `vicex` folder with the core, the menu images, the optional data and translations, TERMS, `build.json` and `SHA256SUMS.txt` for every file), and `launcher-v<version>\` with `ViceX-Launcher-<version>.exe` (portable, and what the launcher updates itself to) and `ViceX-Setup-<version>.exe` (the installer around the same exe). A settings.ini, log or `vicex.dev` left in the build folder never goes in.

## The GTA VI adapter (`src/gta6`)

- `CoreMain.cpp` → `vicex\vicex_core.dll`: `ws_start` starts the ViceX thread, `ws_stop` ends it and waits. The thread runs about 60 times a second: it reads the keyboard (`GetAsyncKeyState`) and an XInput gamepad while the game is in front, turns them into actions with `PadInput`, ticks the trainer and presents the frame.
- `Overlay.*`: the menu's screen. darner draws the game through its own Direct3D 12 renderer and there is no script loader to draw with, so ViceX draws with GDI+ into a layered window over the game's client area: click-through, never focused, sized to what was drawn this frame and hidden when nothing was. It finds the game's window as the largest visible window of the process, skipping darner's full-screen backdrop and consoles. `UseFixedSize` and `SavePng` render without a window, for checks.
- `Gta6Game.*`: `IGame` for GTA VI. Drawing goes to `Overlay`. `Supports` lets through the menu's own pages (Favorites, Recent, Search, Settings, Hologram, Profiles, Display › Help line), `kPorted`, the game options tried in GTA VI, and `kClock` once the clock is found. `ConnectToGame` finds the game's image; `CoreMain` waits for it before building the menu, because darner loads mods before it loads the game. Every other game function is a safe no-op until it's ported ([PORTING.md](PORTING.md)).
- `GameMemory.*`: finds the game's image (the biggest `darner-image-*.dll` module, the name darner maps it under) and its sections, and reads and writes its memory through `ReadProcessMemory`/`WriteProcessMemory` on this process, skipping pages that aren't committed or are guarded.
- `GameClock.*`: GTA VI's clock, found from three small functions of the game's code ([PORTING.md](PORTING.md#the-clock)): reads and sets the hour and minute, and the pause.
- `GameActions.*`: the game's own code, called on the game's thread: a hook on the update step that reads typed cheats, the game's deferred call, its wanted level, health cheat, weather and vehicle spawn, and its script natives found by their handlers ([PORTING.md](PORTING.md#game-actions)). `GameActionsDirect.cpp` holds the part that calls the game's own functions directly (weapons, wanted level and bounty, fuel, neon, vision, the criminal profile's stats, held options undone once no longer asked), each call inside a guard that turns a fault into a logged, disabled function.
- `GameDirect.*`: where those functions and tables are in build 1.0.2.1 (menyoo-dx12's findings), each function checked by its first code bytes at start; and the pure parts: positions in 32 m cells, the camera's projection, the entity pools' slots, the kinds of vehicle from the model table ([PORTING.md](PORTING.md#the-games-own-functions)).
- `ViceHookBridge.*`: when ViceHook (MIT) already detoured PLAYER_PED_ID's handler, so ViceX's own script hook can't go in, ViceX registers one ViceHook script (`scriptRegister`, found with `GetProcAddress` in an already loaded `ViceHook.dll`) that runs the same script work (`GameActions::OnScript`) and waits a frame (`scriptWait(0)`). `ws_stop` unregisters it and waits until ViceX's code isn't running in it. ViceX never ships or loads ViceHook.
- `DarnerTitle.h`: the frame rate darner writes in the game window's title, for the FPS counter.
- `GamePlayer.*`: the local player, found from the code that copies its position ([PORTING.md](PORTING.md#the-player)): where they stand, which way they face, and moving them (physics body, component and object together).
- `DarnerPadHold.*`: the page darner shares with mod menus when `DARNER_TRAINER=1` is set: says while the menu is open, with a heartbeat, so darner keeps the controller's menu buttons from the game.
- `Host.h`: which host runs ViceX (darner, larp or VODKA), from the process's exe name, written to `vicex.log`.
- `XInputPadHold.*`: VODKA only, which has no trainer page: swaps the `XInputGetState` entry of `vodka.exe`'s import table for one that hides the menu's buttons from the game while the menu is open, and puts the entry back when ViceX stops. `MenuKeyBlock.*` does the same for the keyboard's `GetAsyncKeyState` in all three hosts.
- `TextPrompt.*`: the search box, a small window of ViceX's own that takes the keyboard while it's open.
- `Log.*`: `vicex\vicex.log`, rotated at 256 KB, with no personal data.
- `Probe.*`: for porting only, off unless `vicex\probe.on` exists. A read-only probe that records how the game's memory changes while it runs, to find what the options need ([PORTING.md](PORTING.md#the-probe)).
- `Watch.*`: for porting only, off unless `vicex\watch.txt` exists. Hardware watchpoints on the game's threads, set from a thread of ViceX's own and caught by a vectored exception handler; each hit's code, registers and stack go to `vicex\watch.log` ([PORTING.md](PORTING.md#watchpoints)).

## Tests

| Check | Covers |
|---|---|
| `tests/core_tests.cpp` | The core against a fake game: menu behavior, every feature group, settings, favorites, recent options, profiles, help, input, hiding unsupported options, the spawner's kinds and pages, choices the game fills in later, and rows that don't overlap on 16:9, 4:3 and 21:9. |
| `tests/darner_loader_test.cpp` | The real `vicex.dll` with a stand-in core (`tests/darner_fake_core.cpp`): the start, the mods folder passed to `ws_start`, the copy in `%TEMP%`, the reload and the log. |
| `tests/probe_test.cpp` | The probe against a stand-in image with a fast clock (`tests/probe_fake_image.cpp`): what it picks, that it finds the image, records, saves, and names the minutes first. |
| `tests/clock_test.cpp` | The clock search on bytes (found, overlapping pieces, two clocks that disagree, look-alikes, a function cut off), the clock against a stand-in image whose clock runs fast (`tests/clock_fake_image.cpp`): found, waiting for the story, set, stopped and started; and darner's menu page on a page of its own. |
| `tests/player_test.cpp` | The player: positions in 32 m cells, the search for the pointer to the player on bytes and in a stand-in image (this exe), the position and facing of a stand-in player, moving it, and refusing to move one whose parts don't point back at each other. |
| `tests/actions_test.cpp` | The game actions on bytes: the places by their patterns (across pieces, twice, misaligned), the natives by their handlers (short and near jumps, a hash at two handlers, a handler outside every function), and the names' hashes. GameDirect: positions in cells, the camera's projection on different screens, the vehicle kinds, and an entity pool walked in the test's own memory (used and free slots, range, the player skipped). |
| `tests/watch_test.cpp` | The watchpoints on the test's own process: reading `watch.txt` (good lines, bad lines, four watches at most), debug register 7's bits, hits logged from a thread writing a variable, `watch.txt` changed while it runs, and writes still fine after the watcher is gone. |
| `tests/launcher_tests.cpp` | The launcher's waiting and injection steps against a fake system. |
| `tests/update_tests.cpp` | Versions, GTA Hub's release lists (betas, garbled answers), checksums, the payload's edition, staged installs and *Restore previous*, the migration of an older install, the saved state. |
| `tests/launcher_integration.mjs` | The real launcher (a test build) against a local stand-in for GTA Hub over HTTP: first start without any download, install, update with settings kept, restore, betas, offline and GTA Hub errors (cache), a download cut and resumed, a wrong checksum or edition refused, an install in use left alone, an older release's exe, and the self-update (done, the new exe failing and rolled back, a wrong checksum or version). |
| `tests/setup_integration.mjs` | The real installer (a test build) in a scratch profile: a quiet install (files byte for byte, shortcuts, Apps entry, settings and editions untouched), the installed launcher seeing itself as installed and updating the Apps entry's version after a self-update, a repair without the desktop shortcut, a running launcher closed first, a player's own `ViceX.lnk` left alone, and uninstall keeping settings, editions and the player's files (and with `--remove-data`, the settings removed). |
| CI (`.github/workflows/ci.yml`) | All of them with MSVC on Windows, then `tools/package.mjs` packs both releases, kept for 14 days. |
