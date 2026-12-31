# Installing ViceX by hand

`install.bat`, in the release zip, is the easy way: it finds your game build, checks the files, copies them, keeps your options and saves the version it replaces (see the [README](../README.md#install)). This page is the same thing by hand: ViceX is a plain mod, and the game builds load the DLLs in their `mods` folder when the game starts.

**Back up your saves first. Close the game before copying files** (a running game keeps them locked).

## 1. Get the files

Download `ViceX-<version>.zip` and `SHA256SUMS.txt` from the release ([ViceX releases](https://github.com/DracoZs/ViceX/releases): one zip for VODKA, larp and darner). Releases up to 1.2.0 had `ViceX-payload-<version>.zip` instead, the same files without the installer.

Check the zip if you want to be sure it's the published one: in PowerShell, `Get-FileHash .\ViceX-<version>.zip` must print the same SHA-256 as the line for it in `SHA256SUMS.txt`. Every file of its `mods` folder is listed in `mods\vicex\SHA256SUMS.txt` too.

The zip's `mods` folder holds `vicex.dll` and a folder `vicex`. **Both go into the game build's mods folder, side by side**:

```
mods\
  vicex.dll
  vicex\
    vicex_core.dll
    ...
```

## 2. Put them in your host's mods folder

| Host | Mods folder | Source | Tried with ViceX |
|---|---|---|---|
| **VODKA** | `mods` beside `vodka.exe` (VODKA's launcher's **Mods › Open folder** opens it) | VODKA's README, "Mods" (observed) | **Not yet** |
| **vodka-continued** | `mods` beside `vodka-continued.exe` (its launcher's **Mods > Folders > Open folder** opens it) | its public guide and code | By a player, with 2.1.0 |
| **larp** | `mods` beside the larp launcher (or beside `bin\` when the exe is in `bin\`); portable larp reads only its own | another trainer's README (reported); VODKA says its mod loading is based on LarpCity's | **Not yet** |
| **darner** | `%LOCALAPPDATA%\darner\mods` (or the folder chosen in darner's F1 menu). Builds from 2026-12-11 load it by default; older ones need `DARNER_MODS=1` in `darner-settings.txt` | ViceX 1.0.x installed here; another trainer's README for the setting (reported) | 1.0.x yes; **1.2.x not yet** |
| **LarpMoreBetter** | `mods` beside `larp-launcher.exe` (0.9 and later, which have no `bin` folder, need ViceX 2.2.0) | its public code | 0.8.1 and 0.9.1 yes |
| **Tequila** | `mods` beside `tequila.exe`, for both of its engines (before 0.8: `runner\mods`, beside `runner\bin`) | its docs and public code | By a player, in 0.8.1's native renderer |
| **MERLIN** (neon-agi's build, called Tequila until 2026-12-29) | `runner\mods` in its folder, beside `runner\bin`. Needs ViceX 2.2.2 | its public code | **Not yet** |
| **DarlingLucia** | `%LOCALAPPDATA%\DarlingLucia\Mods`; with its launcher closed, also set `"allowNativeMods": true` in `launcher-settings.json`, in the folder above | its public code | **Not yet** |
| **victory-bogdy** | `mods` beside `victory-amd.exe`, in each version's folder in `%LOCALAPPDATA%\VIctoryBogdy\launcher\versions` | its public code | **Not yet** |
| **victory-bogdy for NVIDIA** | `%LOCALAPPDATA%\Bogdy\mods`; then switch `vicex.dll` on in the **Mods** page of its launcher. Copy the `vicex` folder there yourself, as in CoroQ | its public code | **Not yet** |
| **Suspect** | `%LOCALAPPDATA%\Suspect\mods`, for both engines (up to 2.4: `%LOCALAPPDATA%\VIctorySuspect\mods`). 3.0 and later need ViceX 2.2.2 | its public code | **Not yet** |
| **CoroQ** | `%LOCALAPPDATA%\Coroq\mods`; then switch `vicex.dll` on in the **Mods** tab of the game's page. Copy the `vicex` folder there yourself: its **Add a mod** takes only the `.dll` | its mods guide and public code | **Not yet** |
| **Kelvaroq** | `%LOCALAPPDATA%\Kelvaroq\mods`; then open **Mods** in its left column, click **Refresh** and switch `vicex.dll` on. Copy the `vicex` folder there yourself, as in CoroQ | its mods guide and public code | **Not yet** |
| **Mandy** | `mods` beside `leonida.exe` (`C:\Mandy\mods` by default); it also loads the `mods` a folder above | its docs and public code | **Not yet** |

Put ViceX in **one** place only. If a second copy loads anyway (larp searches more than one folder; the old ViceX launcher, if it's still open, may load it too), ViceX releases after 1.2.1 start only the first and writes "another ViceX is already running in this game" in `vicex\vicex.log`.

## 3. Play

Start the game as usual. Press **F4** to open the menu, or **LS + RS** (both sticks) on a controller, if you chose that in Settings.

Your settings and log are in the `vicex` folder you copied: `vicex\settings.ini`, `vicex\vicex.log`.

## Updating and removing

- **Update:** close the game, replace `vicex.dll` and the `vicex` folder's files with the new release's. Keep `vicex\settings.ini` to keep your options.
- **Remove:** close the game, delete `vicex.dll` and the `vicex` folder from `mods`.

## If it doesn't load

Open `vicex\vicex.log`. The first lines say which host and game build ViceX found and whether its functions matched. Post it in the ViceX community's `#bug-reports` with your host and its version.
