# Making a ViceX add-on

An add-on is a text file that sets options ViceX already has: a look for a video, a set-up you use often, a rule or two. There's no code in it, so an add-on can't do anything you couldn't do by hand in the menu.

## Use one

1. Put the `.txt` file in `mods\vicex\addons`, then **Tools > Add-ons > Read the folder again** (or start the game). Or copy its whole text and use **Tools > Add-ons > Add from the clipboard**.
2. Press Select on it. **Undo the last one** puts the options back as they were; the weather and the clock stay as the add-on left them.

An add-on that uses an option known to stay in your save asks you to select it twice.

## Make one

- In the menu: turn on what you want, then **Tools > Add-ons > Make one from what's on now**. **Copy one as text** puts it on the clipboard, to share it.
- By hand, in Notepad, saved as UTF-8:

```
# Lines that start with # are notes.
name: Storm night
about: Midnight with thunder and empty streets
by: your name

World/Time of day = Midnight (0:00)
World/Weather = Thunder
wait 1
World/Freeze time = on
when low health > Player/Heal and armor
```

| Line | What it does |
|---|---|
| `name:` `about:` `by:` | What the menu shows |
| `Page/Option = on` or `off` | Turns an option on or off |
| `Page/Option = value` | Sets a choice, by its name in English |
| `Page/Option` | Does an action, like pressing Select on it |
| `wait 1` | Waits that many seconds, 60 at most |
| `when … > Page/Option = value` | Adds a rule, in a free place of **Tools > Rules** |

**Page and option names are the English ones**, as in [FEATURES.md](FEATURES.md), whatever language the menu is in. The page is the option's own section: `Player/God mode`, not `Player/Defenses/God mode`.

### Rules

`when` is followed by one of these: `in a vehicle`, `on foot`, `wanted`, `not wanted`, `night` (20:00 to 6:00), `day`, `low health` (under 30 %), `on its roof`, `playing` (once, when you start), `back alive` (once, after dying).

The option goes back to how it was when that ends. Add ` > keep` at the end of the line to leave it:

```
when in a vehicle > Vehicles/Seatbelt = on
when night > Camera and HUD/Night vision = on > keep
```

There are eight places for rules. A rule that doesn't fit is left out, and ViceX says so.

## What an add-on can't do

- Change the menu's own settings, profiles or keys, copies of the saves, or anything in **Tools**.
- Use an option that asks you to type something.
- Have more than 64 lines that do something, or more than 16 KB.

A line ViceX doesn't understand is skipped, and `vicex.log` says which and why. An option your game build doesn't have is skipped too, and the menu tells you how many.

## Check it without the game

From this repository, after a build:

```
build\vicex-features.exe build\darner\vicex --check-addons addons
```

It lists every line whose option or value doesn't exist. ViceX's own add-ons are in [addons](../addons).
