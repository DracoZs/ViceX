# ViceX for PengVIn

ViceX is a trainer for GTA VI story mode: a menu with options for your character, vehicles, weapons, the world, the police and teleports. This is its version for [PengVIn](https://radicle.network/nodes/iris.radicle.network/rad:z2K8fticzSEZb5PF9YDFk2GHY3V3b), on Linux.

**It's a test version.** We only have Windows, so we haven't been able to run it in PengVIn: it has only been tested against a stand-in. Back up your saves first, and tell us what works and what doesn't on Discord (https://discord.gg/DhajENR5vJ) or in the issues of https://github.com/DracoZs/ViceX.

## Install

1. Copy the `vicex` folder into PengVIn's mods folder, so that `mods/vicex/mod.toml` exists.
2. In PengVIn Launcher, open **Mods** and turn **ViceX** on. New mods start turned off.
3. Start the game. Once you're playing, press <kbd>F4</kbd>, or RB and right on the D-pad.

ViceX holds no game files and doesn't get you any: PengVIn uses your own copy.

## Keys

| | Keyboard | Gamepad |
|---|---|---|
| Open or close | F4 | RB + D-pad right |
| Move | Arrows or number pad | D-pad |
| Choose | Enter | A |
| Back | Backspace | B |
| Favorite | F | X |
| Give the option a key | K | |

Change them in **Settings > Keys**.

## Languages

Choose yours in **Settings > Language**. PengVIn's own font only has English letters, so ViceX writes the other languages with the fonts of your Linux. It finds them by itself.

For Chinese, Japanese and Korean you need a font that has them, such as Noto Sans CJK: on Ubuntu and Debian, `sudo apt install fonts-noto-cjk`. Then start the game again. If the letters of your language aren't there, the menu stays in English and `vicex.log` says why.

## What isn't here

ViceX for Windows has more options. The ones missing here need the game's memory or functions that ViceX only knows how to use on Windows: clothes and body, money, paint, bodyguards, people and vehicles near you, objects, challenges. The menu doesn't show them. Ammo options aren't here either.

## If something goes wrong

- ViceX's log is `.pengvin/logs/vicex.log`; your settings are in `.pengvin/data/vicex/`.
- If the game ends early, ViceX starts next time with every option off. For a start like that when you want one, create an empty file called `safe-mode` in `.pengvin/data/vicex/`.
- To take ViceX away, turn it off in the launcher and delete `mods/vicex`.

ViceX sends nothing over the network. Its terms and the licenses of what it uses are in `TERMS.txt`.
