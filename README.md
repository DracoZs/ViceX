# ViceX for GTA VI

![ViceX](branding/png/readme-banner.png)

A story mode trainer for **GTA VI on PC**, as a mod for [darner](#what-are-darner-larp-and-vodka), [larp](#what-are-darner-larp-and-vodka) or [VODKA](#what-are-darner-larp-and-vodka), the programs that run GTA VI's Xbox Series version on Windows. It has a solid, rounded menu with an animated logo (or a see-through hologram, if you prefer), favorites, recent options, profiles, search and a help line for every option.

| The menu in game | The launcher |
|---|---|
| ![ViceX's menu open in GTA VI](docs/images/in-game-menu.jpg) | ![The ViceX launcher](docs/images/launcher.jpg) |

> [!WARNING]
> ViceX runs its options through GTA VI's own code on the game's thread. Tried in the game so far: God mode, Never wanted, Wanted level, Heal and armor, Weather, Spawn vehicle, Time, Freeze time, the speedometer and the FPS counter. The other options (player, vehicles, weapons, world, teleport, the other character, NPCs, police, the criminal profile, ESP, camera and HUD), and every fix since 1.1.0-beta, haven't been tried in the game yet, and **one that goes wrong can freeze the game**; **Make it mine and the criminal profile change your save**. Back up your saves first (in darner: <kbd>F1</kbd>, Tools, Export save) and say on the [Fluxer community](https://fluxer.gg/h3nLqh5s) which options work. [docs/PORTING.md](docs/PORTING.md) says how each one works and what can't be done yet.
>
> ViceX has been tried in GTA VI through darner (build 1.0.2.1) and through LarpCity 1.2.5-rc.1: the menu and Add cash work there. On LarpCity 1.3.1-rc.4 (its Intel Arc build) ViceX 1.1.0 finds all of the game's code it uses and its menu opens (`vicex.log`, 2026-12-11), and ViceX 1.2.0 loads there and finds it all too (2026-12-12). On VODKA 0.6.3 (2026-12-12 and 13) ViceX 1.2.0 was tried in story mode: wanted level, paint, rain, both launches, Spawn person, a bodyguard, No key needed, Landmarks and Give all weapons work; report what you find with the rest. The loader and the menu are also tested on Windows on every push (see [Building](#building)).

## Install

You need GTA VI running through darner, larp or VODKA. You download one program, the ViceX launcher, from [the latest release](https://github.com/DracoZs/ViceX/releases/latest) (**`ViceX-Setup-<version>.exe`**), and it gets the rest from GTA Hub. This repository holds only ViceX's own source code. It comes two ways, the same launcher in both:

- **`ViceX-Setup-<version>.exe`**, the installer (recommended): one click installs it for you only, in `%LOCALAPPDATA%\Programs\ViceX`, with a Start menu shortcut, a desktop shortcut if you want one, and an entry in Windows' **Apps** list to uninstall it. It never asks for administrator rights and needs no internet (the launcher is inside it). Run it again to repair or update.
- **`ViceX-Launcher-<version>.exe`**, portable: one file, nothing to install. Put it where you like and run it.

1. Run the installer (or the portable exe). Windows may show a SmartScreen notice because the files aren't code-signed (see [Code signing](#code-signing)): **More info**, then **Run anyway**.
2. On its first start the launcher says what it found: darner, larp, VODKA (with their versions) and any ViceX already installed, then checks GTA Hub. On **Darner**, **LarpCity** or **Vodka**, press **Install**: it says the version and the size and downloads only after you agree. Each host gets its own ViceX, in `C:\Users\<you>\vicex-darner`, `vicex-larp` or `vicex-vodka`. VODKA's ViceX is the same release as larp's (VODKA is a fork of larp), installed in its own folder with its own settings.
3. Start GTA VI with darner, larp or VODKA as usual and press **Launch** (or press it first: it waits for the game). The launcher loads ViceX into the game.
4. When it says ViceX is ready, press <kbd>F4</kbd> in game.

**Check for updates** asks GTA Hub for new versions of ViceX and of the launcher; it can also do that at every start (Settings). Updates download only when you say so. Every download is checked against the release's `SHA256SUMS.txt` before anything is installed, the version you had stays until the new one is in place, and **Restore previous** brings it back. Your `settings.ini`, `vicex.log` and other files stay. The launcher updates itself the same way, and goes back to the version you had if the new one doesn't start.

If you used an older ViceX (the single `ViceX-<version>.exe`, unpacked to `C:\Users\<you>\vicex`), the launcher finds that folder on its first start and keeps it, with your settings, as ViceX for the host it last ran in. Nothing is moved or deleted.

The launcher keeps its own settings and a cache of what GTA Hub said in `%LOCALAPPDATA%\ViceX`, the same for the installed and the portable launcher, so you can switch between them. It needs no account and sends nothing about you: it only reads GTA Hub's public release lists, and, with **Compare the hosts with their releases** on (Settings), larp's and VODKA's public release lists on GitHub, to say when a newer one is out. It never downloads darner, larp or VODKA: get them from their own pages.

To uninstall the installed launcher, use Windows' **Settings › Apps › Installed apps** (ViceX, Uninstall): it removes the launcher, its shortcuts and its Apps entry, and asks whether to remove its settings too. It never removes your ViceX editions, darner, larp or VODKA. To remove everything, also delete the `vicex-darner`, `vicex-larp` and `vicex-vodka` folders in your user folder. The portable launcher is just the file: delete it, and `%LOCALAPPDATA%\ViceX` if you want.

### Code signing

ViceX's exes aren't signed with a code-signing certificate (there isn't one for this project yet), so Windows SmartScreen and some antivirus programs may warn the first times they see a new version. What you can check instead: download only from [ViceX's release page](https://github.com/DracoZs/ViceX/releases/latest), and compare the file's SHA-256 with the release's `SHA256SUMS.txt` (`Get-FileHash .\ViceX-Setup-<version>.exe` in PowerShell). The launcher does that check itself for everything it downloads.

> [!NOTE]
> The launcher injects the trainer into the game process, so antivirus heuristics may flag it — that's a known false positive. If yours blocks it, allow the file and it works normally.

### Instalar (español)

1. Descarga de la [página de releases de ViceX](https://github.com/DracoZs/ViceX/releases/latest) `ViceX-Setup-<versión>.exe`, el instalador (un clic, sin permisos de administrador, con acceso en el menú Inicio y desinstalación desde **Aplicaciones**), o `ViceX-Launcher-<versión>.exe`, el portátil, y ábrelo. Si Windows avisa con SmartScreen es porque no está firmado: **Más información** y **Ejecutar de todas formas**.
2. En **Darner**, **LarpCity** o **Vodka**, pulsa **Install**: te dice la versión y el tamaño y solo descarga si aceptas. Cada host tiene su ViceX en `C:\Users\<tú>\vicex-darner`, `vicex-larp` o `vicex-vodka`.
3. Abre GTA VI con darner, larp o VODKA y pulsa **Launch**: el launcher carga ViceX en el juego.
4. Cuando diga que ViceX está listo, pulsa <kbd>F4</kbd> en el juego.

**Check for updates** busca versiones nuevas; nada se descarga sin que lo aceptes, cada descarga se comprueba con su `SHA256SUMS.txt`, tus ajustes se mantienen y **Restore previous** vuelve a la versión anterior. Si tenías la carpeta `vicex` de una versión antigua, el launcher la conserva con tus ajustes. Haz antes una copia de tus partidas: algunas opciones pueden congelar el juego, y Make it mine cambia tu partida.

## Keys

| Key | Does |
|---|---|
| <kbd>F4</kbd> | Opens and closes the menu (Settings › Open menu key changes it). It was <kbd>F5</kbd> until darner and larp took F5 (VODKA uses it too): a ViceX that still had F5 moves to F4 once and says so |
| Number pad <kbd>8</kbd> <kbd>2</kbd> | Move up and down |
| Number pad <kbd>4</kbd> <kbd>6</kbd> | Change a value |
| Number pad <kbd>5</kbd> / <kbd>0</kbd> | Select / back |
| <kbd>F</kbd> | Pin the selected option to Favorites |
| Gamepad: RB + D-pad right | Opens the menu; the D-pad, A, B and X work it (Settings › Gamepad open changes it to LB + RB, or Off) |
| <kbd>Ctrl</kbd> or <kbd>Alt</kbd> + <kbd>1</kbd>–<kbd>9</kbd> | Runs favorite 1 to 9 without opening the menu, once Settings › Favorite shortcuts is on (off by default) |

The arrow keys, <kbd>Enter</kbd> and <kbd>Backspace</kbd> work too, but darner also passes them to the game (as the D-pad, A and B), and <kbd>F</kbd> as Y. The number pad doesn't reach the game, so it's the better choice while you play. darner and larp keep <kbd>F5</kbd>–<kbd>F10</kbd> for themselves (<kbd>F5</kbd> switches their on-foot keys, <kbd>F10</kbd> opens their settings), and darner <kbd>F1</kbd>–<kbd>F3</kbd> too. VODKA does the same with <kbd>F5</kbd> (on foot), <kbd>F6</kbd> (cursor lock), <kbd>F8</kbd> (vehicle auto-center), <kbd>F9</kbd> (its overlay) and <kbd>F10</kbd> (its settings), so leave the menu on <kbd>F4</kbd> there.

With a controller, the host's trainer page keeps the D-pad, A, B, LB and RB from the game while the menu is open, so they only move the menu. larp's `bin\launch.ps1` turns it on (`LARP_TRAINER=1`, since larp 1.3). For darner, the page needs `DARNER_TRAINER=1` in darner's environment. When the launcher starts darner (Settings › "Start the host when I click Launch") it sets it for that run. If you start darner yourself, set it once with `setx DARNER_TRAINER 1` and open darner from a new window; with darner's FULL zip, add `$env:DARNER_TRAINER = '1'` to `Darner\bin\launch.ps1` instead, after the lines that clear the `DARNER_*` variables. VODKA has no trainer page: there ViceX itself keeps the same buttons from the game, by holding back what `vodka.exe` reads from the first Xbox controller (XInput) while the menu is open. A PlayStation controller VODKA reads directly isn't held, and doesn't move ViceX's menu either.

Time and the rest of World show only once ViceX has found the game's clock, and they need a story loaded: before that, `vicex.log` says so.

## How it works

The launcher installs each host's ViceX from its GTA Hub release (`ViceX-payload-<version>.zip`: `vicex.dll` at the top, the trainer and data in `vicex\`). It finds the `darner.exe`, `larp.exe` or `vodka.exe` process once the game is running inside it (the `darner-image-*.dll` or `larp-image-*.dll` module loaded; VODKA names the game like larp) and injects that edition's `vicex.dll` with `LoadLibraryW`, the same call the host itself would make for a mod. The loader then starts the trainer in `vicex\vicex_core.dll` through two exports, `ws_start` and `ws_stop`.

darner and larp draw the game with their own Direct3D 12 renderer and there's no script loader for GTA VI, so ViceX draws its menu in a see-through, click-through window over the game. It shows only while the game is in front, and needs the host's borderless full screen or a window, which is how both run.

Your settings and the log are in the `vicex` folder of each install (`vicex-darner\vicex`, `vicex-larp\vicex`, `vicex-vodka\vicex`): `settings.ini` and `vicex.log`. If the menu doesn't appear, `vicex.log` says why. The log never records paths, names or anything else about you.

More in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## What are darner, larp and VODKA

darner and larp are separate programs that run GTA VI's Xbox Series build (`game_scarlett_master.exe`, version 1.0.2.1) on Windows. VODKA ([skuza-oss/vodka](https://github.com/skuza-oss/vodka), NVIDIA RTX cards only) is a fork of larp with its own launcher, `vodka-launcher.exe`, and installer: the ViceX launcher opens that launcher, and you press Play there. None of them is part of ViceX and each has its own terms; you need your own copy of the game. ViceX doesn't include, change or download any of the game's or the host's files.

## Building

You need Windows x64, Visual Studio 2022 with the C++ workload, CMake 3.21 or newer, and Node.js 22 or newer for the downloads.

```powershell
cmake -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
npm run package
```

`build\darner\Release` then holds the mod as it goes into the payload and `build\launcher\Release\ViceX.exe` the launcher and `ViceX-Setup.exe` its installer; `npm run package -- build/darner/Release --launcher build/launcher/Release/ViceX.exe` packs the two GTA Hub releases into `release\` (`v<version>\ViceX-payload-<version>.zip`, and `launcher-v<version>\` with `ViceX-Launcher-<version>.exe` and `ViceX-Setup-<version>.exe`, each release with `SHA256SUMS.txt`). The payload also carries the vehicle list, the translations and the game's data lists when they're given — they're game/community data, so they never go in this repository: pass `--vehicles <file>`, `--lang <folder>` and `--data <folder>` to the package script. The tests cover the menu and every option against a fake game, including the rows' layout on several screen shapes (`tests/core_tests.cpp`), load the real `vicex.dll` with a stand-in core to check the start, the reload and the stop (`tests/darner_loader_test.cpp`), the launcher's flow against a fake system (`tests/launcher_tests.cpp`), its releases, checksums, installs and migration (`tests/update_tests.cpp`), the real launcher against a local stand-in for GTA Hub (`tests/launcher_integration.mjs`), the installer's install, repair, update and uninstall in a scratch profile (`tests/setup_integration.mjs`), the real injection on Windows (`tests/inject_test.cpp`), run the probe and the clock against stand-ins for the game (`tests/probe_test.cpp`, `tests/clock_test.cpp`), the player against a stand-in (`tests/player_test.cpp`), the game actions' search on bytes and the game's pools, camera and vehicle kinds on stand-ins (`tests/actions_test.cpp`), the watchpoints on the test's own process (`tests/watch_test.cpp`). CI runs all of it on every push and keeps the exe for 14 days.

### Working on the core

For working on ViceX only (players don't need it): with `vicex\vicex.dev` in the mod's `vicex` folder, the loader watches `vicex_core.dll` and reloads it when a new build replaces it, without restarting the game. It loads a copy from `%TEMP%\vicex-live`, so the file can be overwritten while the game runs.

## Help

Questions and bug reports: the ViceX community on Fluxer, https://fluxer.gg/h3nLqh5s. When something goes wrong, `vicex.log` helps: the launcher's Support page opens its folder, and **Copy diagnostics** copies the launcher's and the editions' versions and folders, with your user folder hidden, to paste in a report.

## Terms and license

ViceX is for story mode only: don't use it in any online mode. Each install has `vicex\TERMS.txt` (written in [tools/make-launcher-payload.mjs](tools/make-launcher-payload.mjs)).

No license has been chosen for this repository yet, so **all rights are reserved**: you can read the code, but not reuse it without permission.

## Credits

How ViceX calls GTA VI's own code (the hook on its cheat update, its natives, its vehicle spawn) was first found and documented by the mandy project, after kylepelham/El1xr's findings; the native hashes are from modpapi/scripthook-vi's native database (CC BY 4.0). Thanks to WorldSmith for research and development, and to Cavs. Where the game's own functions are (inventory, wanted level, stats, entity pools, camera, model table, fuel, neon), for build 1.0.2.1, comes from the findings menyoo-dx12 documented; ViceX checks them and calls them with code of its own. See [docs/PORTING.md](docs/PORTING.md#game-actions). The natives' signatures, the weather and explosion names and the vehicles' kinds and names were checked against [rage.tools](https://rage.tools/#/gta6) (its GTA VI natives and game data for build xboxsx-930). How Spawn person and Bodyguards wait for the game's own tasks (the task type's token, holding the task until it's done, showing the new person) follows [ViceHook](https://github.com/ACDevkit/vicehook)'s spawning notes and code and [Kerosene](https://github.com/ACDevkit/Kerosene)'s findings (both MIT; ViceHook's notice is in `vicex\TERMS.txt`). No key needed and Unlimited nitrous follow Kerosene's code (MIT, after oakboat/gta6master and VISE). Paint fits the game's own paint mod items, as VISE (letilav0, MIT) found and Kerosene does; Rain uses the game's precipitation timecycle modules, and the launches push with the game's force native, after Kerosene's weather and player research (MIT). Teleport › Landmarks uses "GTA VI Landmarks Data" by [gtadb.org](https://map.gtadb.org) and contributors (CC BY 4.0), as Kerosene reformatted it; ViceX keeps a selection (see the header of `vicex\locations.txt`).

ViceX is an independent fan project. It isn't made, endorsed or supported by Rockstar Games, Take-Two Interactive or the makers of darner, larp and VODKA. Grand Theft Auto and GTA are trademarks of Take-Two Interactive.
