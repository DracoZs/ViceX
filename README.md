<p align="center">
  <img src="branding/png/banner-2.1.png" alt="ViceX 2.1: story mode trainer for GTA VI on PC" width="100%">
</p>

<h1 align="center">ViceX for GTA VI</h1>

<p align="center">
  <b>A free story mode trainer for GTA VI on PC.</b><br>
  438 options, 12 languages, no telemetry. Press <kbd>F4</kbd> and play by your own rules.
</p>

<p align="center">
  <b><a href="https://github.com/DracoZs/ViceX/releases/latest">Download</a></b> ·
  <a href="https://dracozs.github.io/ViceX/">Website</a> ·
  <a href="https://discord.gg/DhajENR5vJ">Discord</a> ·
  <a href="docs/FEATURES.md">Every option</a> ·
  <a href="CHANGELOG.md">What's new</a>
</p>

<p align="center">
  <a href="https://github.com/DracoZs/ViceX/releases/latest"><img src="https://img.shields.io/github/v/release/DracoZs/ViceX?label=version&color=6d4aff" alt="Latest version"></a>
  <a href="https://github.com/DracoZs/ViceX/releases"><img src="https://img.shields.io/github/downloads/DracoZs/ViceX/total?label=downloads&color=6d4aff" alt="Downloads"></a>
</p>

<p align="center">
  <a href="https://discord.gg/DhajENR5vJ"><img src="https://img.shields.io/badge/Join%20our%20Discord-5865F2?style=for-the-badge&logo=discord&logoColor=white" alt="Join our Discord" height="44"></a><br>
  <sub>Help, bug reports and news: this is where we are now.</sub>
</p>

<p align="center">
  <img src="branding/readme/menu-demo.gif" alt="The ViceX menu opens, goes to World, Sandbox, and turns on Tornado and Black hole" width="800">
</p>

## Videos

| What's new in 2.1 | Meet ViceX (2.0) |
|:---:|:---:|
| <a href="https://youtu.be/xyKblX2R4t4"><img src="https://i.ytimg.com/vi/xyKblX2R4t4/maxresdefault.jpg" alt="Watch the ViceX 2.1 video on YouTube" width="390"></a> | <a href="https://youtu.be/NxiIpJjK9nc"><img src="https://i.ytimg.com/vi/NxiIpJjK9nc/maxresdefault.jpg" alt="Watch the ViceX 2.0 presentation on YouTube" width="390"></a> |

## What you can do

| | |
|---|---|
| **Your character** | God mode, never wanted, outfits from the game's own clothes with ten places to save them, animations, playing as the other character |
| **Your garage** | Spawn vehicles by category, change parts and paint, save them, jump with them, time your drag runs |
| **Your weapons** | Every weapon, five loadouts that keep their parts, infinite ammo, no recoil, more damage |
| **The world** | Time, weather, wind and snow, traffic, game speed, gravity |
| **Chaos** | Tornado, black hole, zombies, meteor shower, car rain, telekinesis, super punch, and a Chaos mode with surprises |
| **People** | Up to six bodyguards, animals, and options for anyone you aim at |

Search finds any option by name. You can pin favorites, open them in a quick wheel, give any option its own key, and save profiles.

| Player | Vehicles | World › Sandbox |
|:---:|:---:|:---:|
| <img src="branding/readme/menu-player.png" alt="ViceX's Player page" width="260"> | <img src="branding/readme/menu-vehicles.png" alt="ViceX's Vehicles page" width="260"> | <img src="branding/readme/menu-sandbox.png" alt="ViceX's Sandbox page with Tornado on" width="260"> |

<p align="center"><sub>Pictures of the real menu, drawn by ViceX's own code without the game behind it.</sub></p>

## Why ViceX

- **It watches your FPS.** The menu redraws only when something in it changes, and **Tools › FPS cost** shows what each option that's on takes on your PC.
- **It looks after your saves.** It copies them when the game starts and before an option that changes them, and `restore-save.bat` puts one back.
- **It keeps to itself.** No telemetry and no injector: your game build loads it from its own `mods` folder. Nothing about you goes in the log.
- **You can check it.** The source is here to read, and `install.bat` compares every file with its checksum before it copies anything.

## Works with

| Game build | Tried in the game |
|---|---|
| [VODKA, LarpCity (larp) and darner](#what-are-darner-larp-and-vodka) | Yes |
| [vodka-continued](#what-are-darner-larp-and-vodka) | By a player, with 2.1.0; not by us yet |
| [LarpMoreBetter, Tequila, DarlingLucia and victory-bogdy](#the-four-newer-builds) | Yes |
| [PengVIn (Linux)](#pengvin-linux) | Not by us: it's a test version, and we only have Windows |

## Install

1. **[Download ViceX](https://github.com/DracoZs/ViceX/releases/latest)** (`ViceX-<version>.zip`) and extract the whole zip: right-click it, **Extract All**.
2. Close the game, double-click **`install.bat`** and choose your game build. For VODKA, choose **[6] vodka-continued**: it looks for both.
3. Start the game as you always do and press <kbd>F4</kbd>.

Already have ViceX? Close the game and run `update.bat`.

> [!IMPORTANT]
> **Back up your saves first.** ViceX runs its options through the game's own code, so one that goes wrong can freeze the game. **Make it mine, the criminal profile, Training and Swap character change your save.** ViceX is for story mode only.

If something fails, tell us on **[Discord](https://discord.gg/DhajENR5vJ)** and attach `vicex.log`. If ViceX is useful to you, a star helps other players find it.

[Instalar en español](#instalar-español)

### What `install.bat` does

You need GTA VI running through VODKA, larp or darner, or one of [the four newer builds](#the-four-newer-builds). The official download is `ViceX-<version>.zip` from **[ViceX's releases](https://github.com/DracoZs/ViceX/releases)** here, also published on GTA Hub (Draco/ViceX), the same zip for all of them. ViceX is a mod: the game build loads it from its `mods` folder when the game starts. Nothing to keep open.

Its menu: **[1] LarpCity (larp) or LarpMoreBetter**, **[2] darner**, **[3] Tequila**, **[4] DarlingLucia**, **[5] victory-bogdy** or **[6] vodka-continued**. It finds the build on this PC (a game that's running, folders ViceX was installed into, the usual folders) and asks before it changes anything. If it can't find it, **[7]** lets you drag the file you start the game with onto the window. **[6]** finds the original VODKA too, and `update.bat` still updates ViceX there.

It does this and nothing else: it checks every file of the zip against `mods\vicex\SHA256SUMS.txt` and stops if one differs; copies `vicex.dll` and the `vicex` folder into the build's `mods` folder (VODKA and vodka-continued: beside `vodka.exe` or `vodka-continued.exe`; larp: beside its `bin` folder; darner: `%LOCALAPPDATA%\darner\mods`, and it turns darner's mods folder on with `DARNER_MODS=1` in `darner-settings.txt`, saving the old file first; the others: [below](#the-four-newer-builds)); keeps your `settings.ini` and log; saves what it replaces in a `ViceX-backup` folder beside `mods` (the last 3); checks the copied files again; and notes the install in `%LOCALAPPDATA%\ViceX\installs.txt`. No administrator rights, no registry, no internet. If the game is running, it waits for you to close it.

- **`update.bat`** checks GTA Hub's public release list for a newer ViceX, says which builds it would update, and downloads only when you say yes. The download is checked against the release's `SHA256SUMS.txt`, then that version's `install.bat` installs it into each build. `update.bat /check` only looks.
- **`install.bat /restore`** puts back the version the last install replaced; **`install.bat /remove`** takes ViceX out of a build (into `ViceX-backup`, your options too). `install.bat /list` shows every build it finds, with the ViceX in each. `INSTALL.txt` in the zip has the steps, and how to do it by hand: [docs/MANUAL-INSTALL.md](docs/MANUAL-INSTALL.md).

If you used the ViceX launcher (2.x): it isn't needed any more and isn't updated. The first install takes your options from its copy (`C:\Users\<you>\vicex-<build>`) when the build has none. Close the launcher (and uninstall it in Windows' **Apps** if you like), so it doesn't load ViceX a second time; ViceX runs only once per game anyway.

### Windows warnings

`install.bat` and `update.bat` are plain text: open them in Notepad to read what they do. They aren't signed, so Windows may say "Windows protected your PC" for a file from the internet: **More info**, then **Run anyway**, or install by hand. To check the download, compare its SHA-256 with the release's `SHA256SUMS.txt` (`Get-FileHash .\ViceX-<version>.zip` in PowerShell); `update.bat` does that itself.

### Your saves

ViceX copies your saves when the game starts and before an option that changes them, into `%LOCALAPPDATA%\ViceX\save-copies` (**Tools > Save copies**). To go back to one, close the game and open `restore-save.bat`, in the zip and in `mods\vicex`: it copies the saves you have first, then puts back the one you pick.

### Languages, add-ons and pictures

The menu is in English, French, Spanish, Russian, Chinese, German, Portuguese (Brazil), Italian, Polish, Turkish, Japanese and Korean (**Settings > Language**). The last six came with 2.1 and no native speaker has checked them yet: they're text files in `mods\vicex\lang`, easy to fix, and `template.txt` there starts a new one.

Add-ons are text files in `mods\vicex\addons` that set options ViceX already has, with no code in them: [docs/ADDONS.md](docs/ADDONS.md). The pictures beside the menu are taken by your ViceX in your own game, stay in `mods\vicex\pictures`, and go nowhere.

### VI:MP and other multiplayer

ViceX is for story mode only. In a game on a [VI:MP](https://vimp.app/) server ViceX stays idle: the menu doesn't open, no option runs, and `vicex.log` says so. With VI:MP installed but offline (0.3.5 or newer, "Offline · F2 servers"), it's story mode and ViceX works; with an older VI:MP client loaded it stays idle. The same goes for darner's own multiplayer (F1, Online): ViceX goes idle when a session starts, until you restart the game. It doesn't hide: its files are still in `mods`, so a VI:MP server that refuses other mods can still turn you away. Run `install.bat /remove` before you play there, and `install.bat` again for story mode.

### Instalar (español)

1. Descarga `ViceX-<versión>.zip` de las [releases de ViceX](https://github.com/DracoZs/ViceX/releases) (la misma descarga oficial está en GTA Hub) y extrae todo el zip. (En Linux, con PengVIn, hay una versión de prueba aparte: `ViceX-PengVIn-<versión>.zip`. Nosotros solo tenemos Windows y no hemos podido probarla; si la usas, cuéntanos cómo va.)
2. Cierra el juego, haz doble clic en **`install.bat`** y elige tu build: **[1] LarpCity (larp) o LarpMoreBetter**, **[2] darner**, **[3] Tequila**, **[4] DarlingLucia**, **[5] victory-bogdy** o **[6] vodka-continued** (que también busca VODKA). La busca en el PC y pregunta antes de cambiar nada; con **[7]** arrastras a la ventana el archivo con el que abres el juego. Comprueba cada archivo, guarda lo que sustituye en `ViceX-backup` y conserva tus ajustes.
3. Abre el juego como siempre y pulsa <kbd>F4</kbd>.

**`update.bat`** busca una versión nueva y solo la descarga si aceptas; la comprueba con su `SHA256SUMS.txt`. **`install.bat /restore`** vuelve a la versión anterior y **`install.bat /remove`** quita ViceX. El launcher de ViceX (2.x) ya no hace falta: ciérralo. Haz antes una copia de tus partidas: algunas opciones pueden congelar el juego, y Make it mine cambia tu partida.

## Keys

| Key | Does |
|---|---|
| <kbd>F4</kbd> | Opens and closes the menu (Settings › Open menu key changes it). It was <kbd>F5</kbd> until darner and larp took F5 (VODKA uses it too): a ViceX that still had F5 moves to F4 once and says so |
| Number pad <kbd>8</kbd> <kbd>2</kbd> | Move up and down |
| Number pad <kbd>4</kbd> <kbd>6</kbd> | Change a value |
| Number pad <kbd>5</kbd> / <kbd>0</kbd> | Select / back |
| <kbd>F</kbd> | Pin the selected option to Favorites |
| <kbd>K</kbd> | Give the selected option a key of its own: press the key next (<kbd>Backspace</kbd> for none). It works with the menu closed; Settings › Shortcut keys lists them |
| Gamepad: RB + D-pad right | Opens the menu; the D-pad, A, B and X work it (Settings › Gamepad open changes it to LB + RB, LS + RS, which is both sticks pressed in, or Off: RB + D-pad right also switches character in darner, larp and Vodka) |
| <kbd>Ctrl</kbd> or <kbd>Alt</kbd> + <kbd>1</kbd>–<kbd>9</kbd> | Runs favorite 1 to 9 without opening the menu, once Settings › Favorite shortcuts is on (off by default) |

The arrow keys, <kbd>Enter</kbd> and <kbd>Backspace</kbd> work too, but darner also passes them to the game (as the D-pad, A and B), and <kbd>F</kbd> as Y. The number pad doesn't reach the game, so it's the better choice while you play. darner and larp keep <kbd>F5</kbd>–<kbd>F10</kbd> for themselves (<kbd>F5</kbd> switches their on-foot keys, <kbd>F10</kbd> opens their settings), and darner <kbd>F1</kbd>–<kbd>F3</kbd> too. VODKA does the same with <kbd>F5</kbd> (on foot), <kbd>F6</kbd> (cursor lock), <kbd>F8</kbd> (vehicle auto-center), <kbd>F9</kbd> (its overlay) and <kbd>F10</kbd> (its settings), so leave the menu on <kbd>F4</kbd> there.

With a controller, the host's trainer page keeps the D-pad, A, B, LB and RB from the game while the menu is open, so they only move the menu. larp's `bin\launch.ps1` turns it on (`LARP_TRAINER=1`, since larp 1.3). For darner, the page needs `DARNER_TRAINER=1` in darner's environment. Set it once with `setx DARNER_TRAINER 1` and open darner from a new window; with darner's FULL zip, add `$env:DARNER_TRAINER = '1'` to `Darner\bin\launch.ps1` instead, after the lines that clear the `DARNER_*` variables. VODKA, Tequila, DarlingLucia and victory-bogdy have no trainer page: there, and in larp and LarpMoreBetter without `LARP_TRAINER=1`, ViceX itself keeps the same buttons from the game, by holding back what the program reads from the Xbox controllers (XInput) while the menu is open. A PlayStation controller the program reads directly isn't held, and doesn't move ViceX's menu either.

Time and the rest of World show only once ViceX has found the game's clock, and they need a story loaded: before that, `vicex.log` says so.

## What has been tried

ViceX has been tried in the game in VODKA, LarpCity, darner, LarpMoreBetter, Tequila, DarlingLucia and victory-bogdy. The longest session was about four hours in VODKA without a crash (2026-12-18), with God mode, Repair, Weather, Time, Infinite ammo, No reload, No recoil and Unlimited special ability. Tried before, with 1.x: Never wanted, Wanted level, Heal and armor, Spawn vehicle, Freeze time, paint, rain, both launches, Spawn person, a bodyguard, No key needed, Landmarks, Give all weapons, the speedometer and the FPS counter. Say on [Discord](https://discord.gg/DhajENR5vJ) which options work for you.

Players say the menu doesn't open in larp 1.4 rc1; that isn't solved. Darner's **Native** start is supported since 2.1.1, but we haven't tried it there yet; with 2.1.0, or if an option is missing, start the game as **Classic** in darner's F1 menu. The loader and the menu are also tested on Windows on every push (see [Building](#building)). [docs/PORTING.md](docs/PORTING.md) says how each option works and what can't be done yet. Every option, with its help line: [docs/FEATURES.md](docs/FEATURES.md) ([français](docs/FEATURES.fr.md), [español](docs/FEATURES.es.md), [русский](docs/FEATURES.ru.md), [中文](docs/FEATURES.zh.md), [Deutsch](docs/FEATURES.de.md)).

## How it works

`install.bat` puts ViceX in the game build's `mods` folder: `vicex.dll` at the top, the trainer and data in `vicex\`. VODKA, larp and darner load every DLL at the top of their mods folder with `LoadLibraryW` when the game starts, so nothing has to stay open and nothing is injected. The loader then starts the trainer in `vicex\vicex_core.dll` through two exports, `ws_start` and `ws_stop`, and the trainer finds out which build it's in by itself: the same files serve all of them.

darner and larp draw the game with their own Direct3D 12 renderer and there's no script loader for GTA VI, so ViceX draws its menu in a see-through, click-through window over the game. It shows only while the game is in front, and needs the host's borderless full screen or a window, which is how both run.

Your settings and the log are in the `mods\vicex` folder of each game build: `settings.ini` and `vicex.log`. If the menu doesn't appear, `vicex.log` says why. The log never records paths, names or anything else about you.

More in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## What are darner, larp and VODKA

darner and larp are separate programs that run GTA VI's Xbox Series build (`game_scarlett_master.exe`, version 1.0.2.1) on Windows. VODKA (by skuza, NVIDIA RTX cards only; its author ended it on 2026-12-24) is a fork of larp with its own launcher, `vodka-launcher.exe`, and installer: you start the game there, and it loads ViceX from `mods` beside `vodka.exe`. **vodka-continued** (by ClemEsBot1) carries VODKA on under its own name, and loads mods the same way, from `mods` beside `vodka-continued.exe`; ViceX treats it as VODKA. None of them is part of ViceX and each has its own terms; you need your own copy of the game. ViceX doesn't include, change or download any of the game's or the host's files.

### The four newer builds

Also made from larp, each with its own terms. ViceX has been tried in the game in all four; if something fails in yours, tell us.

| Build | Where `install.bat` puts ViceX | Good to know |
|---|---|---|
| [LarpMoreBetter](https://github.com/larp-more-better/larp-more-better) | `mods` beside its `bin` folder | It uses <kbd>F2</kbd>, <kbd>F9</kbd> and <kbd>F10</kbd>; ViceX's <kbd>F2</kbd> (Prompts) can be changed in Settings › Keys |
| [Tequila](https://github.com/neon-agi/tequila) | `runner\mods` in its folder | `TEQUILA_NO_MODS=1` turns its mods off |
| [DarlingLucia](https://github.com/Praisser/DarlingLucia) | `%LOCALAPPDATA%\DarlingLucia\Mods`, or `Mods` in the data folder picked in its launcher | Its launcher keeps mods off and has no button for it: `install.bat` sets `allowNativeMods` to true in `launcher-settings.json`, saving the old file first. That lets every mod in the folder load. It replaces some of the game's own functions; ViceX leaves those alone, so a saved weapon may come back without one of its parts |
| victory-bogdy (on [Radicle](https://radicle.network/nodes/oak.radicle.garden/rad%3AzAcnoYcDAjaT2pVwiEwrtdHZ2DRk)) | `mods` beside `victory-amd.exe`, in the engine version you choose | Each engine version has its own folder: run `install.bat` again after it updates. ViceX's FPS counter has no rate to show unless the engine runs with `BOGDY_TITLE_COUNTERS=1` |

### PengVIn (Linux)

[PengVIn](https://radicle.network/nodes/iris.radicle.network/rad:z2K8fticzSEZb5PF9YDFk2GHY3V3b) runs GTA VI on Linux. ViceX has its own version for it, `ViceX-PengVIn-<version>.zip`, in the same release. **It's a test version: we only have Windows, so we haven't been able to run it ourselves.** You can try it: copy its `vicex` folder into PengVIn's `mods` folder and turn ViceX on in the launcher's **Mods**. It has fewer options than on Windows. Back up your saves first, and [tell us](https://discord.gg/DhajENR5vJ) what works and what doesn't (`.pengvin/logs/vicex.log` helps). How it's made: [docs/PENGVIN.md](docs/PENGVIN.md).

## Building

You need Windows x64, Visual Studio 2022 with the C++ workload, CMake 3.21 or newer, and Node.js 22 or newer for the downloads.

This is ViceX on GitHub, for every game build alike: its source, with no game files, no game data lists and no built files in the repository. The built mod is in the [releases](https://github.com/DracoZs/ViceX/releases). ViceX is developed and also published on GTA Hub, as Draco/ViceX.

```powershell
cmake -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
npm run package
```

`build\darner\Release` then holds the mod as it goes into a mods folder; `npm run package -- build/darner/Release` packs the GTA Hub release into `release\v<version>\`: `ViceX-<version>.zip` (`install.bat`, `update.bat` and `INSTALL.txt` from `installer\`, the mod under `mods\`, written by [tools/make-release-zip.mjs](tools/make-release-zip.mjs)) and its `SHA256SUMS.txt`. The zip also carries the vehicle list, the translations and the game's data lists when they're given — they're game/community data, so they never go in this repository: pass `--vehicles <file>`, `--lang <folder>` and `--data <folder>` to the package script. The tests cover the menu and every option against a fake game, including the rows' layout on several screen shapes (`tests/core_tests.cpp`), load the real `vicex.dll` with a stand-in core to check the start, the reload and the stop (`tests/darner_loader_test.cpp`), the real `install.bat` and `update.bat` against stand-in VODKA, larp and darner folders and a local release list: finding the builds, install, update keeping the options, restore, remove, darner's setting, a damaged or unmatched download, a game in the way (`tests/installer_integration.mjs`), the developers' injection on Windows (`tests/inject_test.cpp`), run the probe and the clock against stand-ins for the game (`tests/probe_test.cpp`, `tests/clock_test.cpp`), the player against a stand-in (`tests/player_test.cpp`), the game actions' search on bytes and the game's pools, camera and vehicle kinds on stand-ins (`tests/actions_test.cpp`), the watchpoints on the test's own process (`tests/watch_test.cpp`). CI runs all of it on every push and keeps the release zip for 14 days.

### Working on the core

For working on ViceX only (players don't need it): with `vicex\vicex.dev` in the mod's `vicex` folder, the loader watches `vicex_core.dll` and reloads it when a new build replaces it, without restarting the game. It loads a copy from `%TEMP%\vicex-live`, so the file can be overwritten while the game runs.

## Help

Questions and bug reports: **[join our Discord](https://discord.gg/DhajENR5vJ)**. When something goes wrong, `vicex.log` helps: it's in `mods\vicex\` of your game build, and `install.bat /list` says where each build's is and which ViceX it has.

## Terms and license

ViceX has a license of its own, in English and Spanish: [LICENSE](LICENSE). In short:

- **You may** use ViceX for free in story mode, read and build the source, change your own settings and data files, make videos of it (paid ones too), and copy the code to prepare a change you send to ViceX.
- **You may not**, without permission, sell it, upload it or a changed copy anywhere else, use its code, images, name or logo in another project, or use it in any online mode.

The source is public to read; it isn't an open source license. What comes from other projects keeps its own license: [THIRD-PARTY.txt](THIRD-PARTY.txt). Each install has both texts in `vicex\TERMS.txt`.

## Credits

How ViceX calls GTA VI's own code (the hook on its cheat update, its natives, its vehicle spawn) was first found and documented by the mandy project, after kylepelham/El1xr's findings; the native hashes are from modpapi/scripthook-vi's native database (CC BY 4.0). Thanks to WorldSmith for research and development, and to Cavs. Where the game's own functions are (inventory, wanted level, stats, entity pools, camera, model table, fuel, neon), for build 1.0.2.1, comes from the findings menyoo-dx12 documented; ViceX checks them and calls them with code of its own. See [docs/PORTING.md](docs/PORTING.md#game-actions). The natives' signatures, the weather and explosion names and the vehicles' kinds and names were checked against [rage.tools](https://rage.tools/#/gta6) (its GTA VI natives and game data for build xboxsx-930). How Spawn person and Bodyguards wait for the game's own tasks (the task type's token, holding the task until it's done, showing the new person) follows [ViceHook](https://github.com/ACDevkit/vicehook)'s spawning notes and code (MIT; its notice is in `vicex\TERMS.txt`). No key needed clears the lock the way oakboat/gta6master and VISE found. Physique sets the game's body controls after the research of **KLVS and Z-ROX**, through the Modmee Character Editor. Paint fits the game's own paint mod items, as VISE (letilav0, MIT) found. Teleport › Landmarks uses "GTA VI Landmarks Data" by [gtadb.org](https://map.gtadb.org) and contributors (CC BY 4.0); ViceX keeps a selection (see the header of `vicex\locations.txt`).

ViceX is an independent fan project. It isn't made, endorsed or supported by Rockstar Games, Take-Two Interactive or the makers of darner, larp and VODKA. Grand Theft Auto and GTA are trademarks of Take-Two Interactive.
