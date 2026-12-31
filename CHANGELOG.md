# Changelog

## ViceX 2.2.3

- **Fly mode goes through everything by itself**: people, vehicles and walls. Before, vehicles still hit you unless you turned No collision on too. When you stop flying you're solid again.
- **43 more vehicles in Spawn vehicle**, 326 in all, each with its picture: the P-996 LAZER, the Valkyrie, the Police Maverick, the APC, the '85 Emperor and others. Every one was spawned in the game. Thanks to the players who asked for the LAZER and sent their list.
- **A spawned vehicle looks for a free place.** It always went 5.8 m in front of you, into whatever was there. If a wall, another vehicle or someone is in the way, it now goes to one side or behind you, never to the other side of a wall, and a long one goes further off, so it doesn't land on top of you. Bushes and hedges don't count. It was also moved a second time once you sat in it, another 5.8 m on; now it stays where it was put.
- **Letting go of a grenade isn't a shot.** Explosive ammo, Fire ammo, Teleport gun and the guns of Sandbox acted at the moment you threw it, where you were looking.
- **One shot, one effect**, also with weapons that take a moment to fire.
- **What acts where you shoot reaches 1,000 m**; it was 400.
- **Settings, Menu sounds** turns off the little sounds of the menu. The game's own sound stays as it is. A player asked for it.

## ViceX 2.2.2

- **A welcome screen** when you start playing: the keys that open the menu, the links to our Discord and to GitHub, where a star helps others find ViceX, and where both are in the menu. The game gets a little darker behind it. It shows once each time you start the game, for ten seconds you are looking at the game: it waits while another window is in front. Opening the menu puts it away. Settings, **Welcome screen** shows it only for new versions or never. It takes the place of the "ViceX is ready" notice of the first start.
- **Settings, Join our Discord** copies the invite link. Nothing opens by itself.
- **Super jump lands on your feet.** The game knocks you down after any high fall, and getting up took seconds, even with God mode on. Tried in the game by a player: 12 jumps, 12 on their feet.
- **Jump height is reached.** Asked for 11 m you went up about 6, and asked for 50, about 8: the game pulls you down hard, and ViceX only pushed at the take-off. It pushes all the way up now, by as much as each moment needs. A jump from standing goes straight up; Jump forward is the one that throws you ahead. Measured in the game, in LarpMoreBetter: asked for 5, 11.5, 20, 35 and 50 m, it went up 4.7, 11, 19.6, 34.7 and 49.7, landing on your feet each time.
- **Fly mode went the wrong way**, and so did **Free camera**: forward was hardly ever where you looked. The game counts turns in another unit than ViceX thought, in every build. The same mistake was in turning, attaching and copying objects, in putting a scene back, in people spawned to face you, in Flip upright's direction and in the heading on the screen. All of them measured right in the game now. Scenes you saved before still open. Fly mode's description now names its own keys.
- **What acts where you shoot works**: Teleport gun, Explosive ammo, Fire ammo, Aim assist and Sandbox's guns never noticed that you fired. Tried in the game with a pistol: Teleport gun, Explosive ammo, Vehicle gun and Gravity gun.
- **Player monitor** no longer shows two lines of `-1` in builds that don't keep those values.
- **Set cash sets.** It only ever added up to the amount; now it takes away too, so you have exactly what you typed ($20,000 at most). Asking twice in a row could pay twice, in cash and in the bank: it waits for the game to book the first one. Set bank money still only goes up, and says so: the game takes money out of the bank only when you spend it. Tried in the game by a player: up and down, the right amount each time, and shops take it. Going down, the figure on screen stayed at the old amount until the next purchase; ViceX now leaves the last dollar to the game, which redraws it.
- **A new box to type in**, for amounts, names, coordinates and the search: rounded and dark like the welcome screen, sized to your game, with the game darker behind it. Set cash and Set bank money show what you have now, put the commas in as you type and say what's wrong with an amount right there, before you press Enter.
- **Polish** read through and corrected in about fifty places by a Polish speaker.
- **Super jump keeps you unhurt until you land.** At a high frame rate the protection could run out in the air, in the highest jumps.
- **Tequila's native renderer**: ViceX didn't find the game there, and its menu opened with no options. It knows that engine now, copies its saves and keeps the menu's keys and controller buttons from the game. A player tried it in Tequila 0.8.1: the menu and the options tried there work.
- **MERLIN**, neon-agi's build, which was called Tequila too until December 29: its program has a new name, so `install.bat` 2.2.1 doesn't find it and ViceX doesn't know its saves. Now they do: it's under **[3]**, with Tequila. Not tried in the game yet.
- **`install.bat` finds Tequila 0.8**, where `tequila.exe` is in its own folder and not in `bin`. ViceX goes to the `mods` folder beside it, for both of Tequila's engines.
- **vodka-continued's native renderer** (1.1.2 and later): ViceX didn't find the game there, and its menu opened with no options. It knows that engine now. Not tried in the game yet. In a game started with its **Play online** button, ViceX stays idle: it's for story mode only.
- **Suspect 3**, both engines, Classic and Native. Suspect's launcher now calls its folder `%LOCALAPPDATA%\Suspect` instead of `VIctorySuspect`, and its programs have new names: `install.bat` and `update.bat` 2.2.1 don't look there, and ViceX 2.2.1 doesn't know the engines. Now they do; ViceX copies each engine's own saves, keeps the menu's keys and controller buttons from the game, and stops in a co-op session. Versions up to 2.4 still work as before. A player tried it in Suspect Native 3.2.0 and Classic 3.0.0: ViceX finds the game in both, and the options tried there work.
- **Wanted level says when a place has no stars.** In some places, a hotel suite for one, the game gives no stars from 1 to 5, and the option did nothing without a word. ViceX now tells you to try it out on the street. Survive the police says it too.
- **In LarpMoreBetter, W and S may not drive**, with ViceX or without it: that's its own **Keyboard Driving** setting. `INSTALL.txt` says where it is.
- **`restore-save.bat` puts Suspect's saves back where they are now**, if the copy is from before the folder's new name.
- **PengVIn: the menu in every language.** PengVIn's own font only has English letters, so the menu was full of `?` in the others, and Chinese, Japanese, Korean and Russian couldn't be read at all. ViceX now writes them with the fonts of your Linux. If there's no font for your language, the menu stays in English and the log says why. For Chinese, Japanese and Korean, install Noto Sans CJK (`fonts-noto-cjk` on Ubuntu). Fly mode and Super jump have the corrections above there too. **Not tried on Linux yet.**

## ViceX 2.2.1

An update focused on fixes and the menu's overall functionality: the installer puts ViceX in your game again. It has no new options.

- **`install.bat` 2.2.0 stopped with a red error (`Split-Path`) and closed** as soon as it looked for your game: with **[1]** to **[9]** and **[M]**, and the same ones after **[R]** and **[B]**, on every PC. It takes the folder of each drive (`C:\`) as one more place to look in, and stumbled there. It looks through the whole PC again. Installing with **[F]**, by hand or with `update.bat` in a build that already had ViceX wasn't affected.
- **`install.bat` finds a game that is right on a drive**, with no folder of its own.
- The README said ViceX can spawn animals. It can't yet.

## ViceX 2.2.0

A picture of every vehicle, what you use most first, PlayStation controllers, four more game builds, and fixes found by trying every option in the game.

- **The menu opens on Essentials**: spawn a vehicle, god mode, never wanted, infinite ammo, super jump, time, weather, fix everything, repair, all weapons and the waypoint, in one place. It used to open on Favorites, empty until you pinned something. Favorites, Recent and On now follow it.
- **What's used most comes first in every section**: Vehicles starts with Spawn vehicle, Saved vehicles and Repair instead of Radio and Parts, and the pages for a few players are last. In pages such as Money, Ammo or Traffic, what goes together is together. No option was removed or renamed: your favorites, keys and settings stay.
- **Easier to read**: the option's description has room for three lines instead of two, and the small texts are bigger and clearer. Missions and Tools have icons of their own.
- **PS4 and PS5 controllers work the menu**, by cable or Bluetooth, with nothing else to install: R1 + D-pad right opens it, the D-pad moves, cross selects, circle goes back and square pins. Flying, the autopilot and the shortcuts on a controller take them too. ViceX only read Xbox controllers before, and only the first one: now it reads them all. We've only seen a PS5 one by cable found in the game: tell us how yours goes.
- **The menu's controller buttons stay away from the game** in more cases: also when the game build reads controllers through SDL, or a PlayStation one directly.
- **VIctory Suspect, CoroQ and Kelvaroq**: `install.bat` has them in its menu, **[7]**, **[8]** and **[9]** (showing the folder is now **[F]**), and `update.bat` and `restore-save.bat` know them too. ViceX knows their programs, copies their saves, reads VIctory Suspect's frame rate and keeps the menu's controller buttons from the game there. **CoroQ starts only the mods you switch on**: after installing, open the game's page in CoroQ, then its Mods tab, and switch `vicex.dll` on. **So does Kelvaroq**: open Mods in its left column, click Refresh, and switch `vicex.dll` on. **We haven't tried ViceX in the game in any of the three yet.**
- **victory-bogdy's edition for NVIDIA cards** is an engine of its own, made from CoroQ. ViceX knows it now, copies its saves and keeps the menu's controller buttons from the game there. `install.bat` finds it under **[5]** and puts ViceX in `%LOCALAPPDATA%\Bogdy\mods`. It starts only the mods you switch on: open **Mods** in its launcher and switch `vicex.dll` on. **We haven't tried ViceX in the game there yet.**
- **DarlingLucia's portable copy**: `install.bat` put ViceX where its launcher doesn't look. It now goes to that copy's own `Data\Mods`, and mods are allowed in its own settings.
- **`install.bat` finds more games by itself**: one in an unusual folder, or running as administrator, is found by where Windows remembers it was started from.
- **Mandy**: `install.bat` has it in its menu, **[M]**, and `update.bat` and `restore-save.bat` know it too. There's nothing to switch on. **There the menu opens with <kbd>F9</kbd> and the quick wheel with <kbd>F11</kbd>**, because <kbd>F3</kbd> and <kbd>F4</kbd> are Mandy's own. ViceX copies its saves, reads its frame rate and keeps the menu's keys and controller buttons from the game. When its **F1 › Online** starts, ViceX turns itself off until you start the game again, as in darner's. Mandy's experimental native engine loads mods from its 2.2.2 on, from the same folders: ViceX is ready for it, not tested yet. **We haven't tried ViceX in the game there yet.**
- **LarpMoreBetter**: that build puts code of its own in two of the game's functions, so ViceX left them alone, and with them what needs to run as one of the game's scripts. ViceX now works together with that code.
- **LarpMoreBetter 0.9**: it now turns your game into a program of its own, `larp.exe` beside its launcher, with no `bin` folder. `install.bat` 2.1.1 said it wasn't a game build, and ViceX copied there by hand never found the game: F4 did nothing. Both know it now: drag `larp.exe` or `larp-launcher.exe` onto `install.bat`'s window if it doesn't find it by itself. Tried in the game in 0.9.1, 41 tries one after another without a crash.
- **Deleting vehicles, people and objects** goes through the game's own script thread when there is one, which is where the game expects it.
- **Bodyguards** were only passers-by since 2.0.0: whoever came had no weapon, didn't follow you and didn't defend you. They're bodyguards again.
- **Free camera** never started: the game only gives a camera to one of its own scripts, and ViceX now asks from there.
- **Spawning vehicles** could leave one half placed, and after the third time teleports stopped working until the game was started again. ViceX now waits until the vehicle is ready.
- **Spawning vehicles** no longer stops the picture for a moment: the game loads the vehicle first.
- **Meteor shower**, **Tornado** and **Black hole** have their smoke.
- **Play as** could leave ViceX stuck: you became the other person and then no option answered until the game was started again.
- **A picture of every vehicle** beside the menu while you choose it in **Vehicles › Spawn vehicle**, before you've ever spawned it. The pictures come with ViceX and are from [rage.tools](https://rage.tools), cropped and put on one background. **Picture of the last vehicle** still puts your own in its place, and **Tools › Pictures** turns them off. ViceX no longer hides the menu for a moment to photograph a vehicle it already has a picture of.

## ViceX 2.1.1

Fixes for what players reported.

- **Flip upright** didn't turn the vehicle: on its side it could land on the other side, and sometimes nothing happened. It's now turned level first, facing the way it was, and ViceX looks again a moment later and tries up to three times. If there's no room, it says so. A plane or helicopter in the air is no longer brought down by it, or by **Fix everything**.
- **Cruise around** couldn't be ended: **Stop autopilot** did nothing to it, and no driving key gave the wheel back, though the menu said so. Now both end it, on the keyboard (W, A, S, D, Space or F, with the menu closed) and on a controller (left stick, triggers or Y), and so does leaving the driver's seat. The accelerator and the brake are yours again too: the vehicle's own orders end with it.
- **Autopilot to waypoint** could say it was driving while the vehicle stood still. It now follows the route the map draws, checks that the vehicle gets closer, and takes the road nearest the waypoint when it doesn't. It slows down and stops when you arrive, follows the waypoint if you move it, and says why when it ends. A new speed or driving style counts while it drives.
- **Riot mode**, **Zombies** and **Fight you** could crash the game a moment after someone was told to fight before the game had them ready. Whoever isn't ready is now left alone.
- **Remove tracker** did nothing in some vehicles and still said it was done. It asked the game too early, while a new vehicle was still being put together, and after three failures ViceX stopped trying until the game was started again. It now waits until the vehicle is whole, takes every tracker off, the advanced ones too, looks again, and tells you what it found. The same goes for the vehicles ViceX spawns.
- **Deleting vehicles** that ViceX had spawned could stop working after three of them, until the game was started again.
- The autopilot and Cruise around are for cars and motorcycles only: in a boat, plane or helicopter they say so and don't start.
- **vodka-continued works as VODKA does.** `install.bat` has it in its menu, **[6]**, and finds it where its setup puts it; `[6]` finds the original VODKA too, and showing the folder is now **[7]**. ViceX also copies your saves when you start `vodka-continued.exe` without its launcher, which keeps them in another folder. `restore-save.bat` asks you to close it first. If you use its mod profiles, turn `vicex.dll` on in the new ones: they start with every mod off.
- **Darner Native**: ViceX's menu opened there with only its own settings, because it looked for the game where the other builds have it. It now finds it, keeps the menu's keys and controller buttons from the game while the menu is open, and still stops in darner's multiplayer. **We haven't been able to try it in Darner Native yet**: tell us how it goes. The FPS counter has no rate to show there, and darner uses F3 itself, ViceX's quick wheel: change the key in **Settings › Keys**.
- When ViceX doesn't find the game, the menu says so when you open it, instead of showing fewer options without a word.
- **Settings › Star ViceX on GitHub** copies the project's link, if you'd like to give it a star. ViceX never asks by itself.
- **More builds made from larp are recognised**: the ones with a program for one kind of processor, such as `larp-v3.exe` (larp-dilih) or `larp-zen4.exe`, by `install.bat` as well. ViceX also knows MiniXS's program, `MiniXS.exe`; `install.bat` doesn't look for it.

## ViceX 2.1.0

Your own ViceX, and a safer one: copies of your saves, the FPS each option costs, scenes, rules, add-ons, a quick wheel and twelve menu languages. 438 options in all, 383 in 2.0.0. It's 2.1.0 and not 2.0.1 because it adds options.

### New: four more game builds

ViceX now knows **LarpMoreBetter**, **Tequila**, **DarlingLucia** and **victory-bogdy**, all made from larp. `install.bat` finds them, and `update.bat` and `restore-save.bat` know them too. It has been tried in the game in all four.

- **DarlingLucia** keeps mods off, and its launcher has no button for it: `install.bat` turns them on in its settings (`allowNativeMods`), says so and saves the old file. ViceX leaves alone the parts of the game that DarlingLucia changes, so a saved weapon may come back there without one of its parts.
- **victory-bogdy** keeps each engine version in its own folder: after it updates, run `install.bat` again. Its window shows no frame rate, so ViceX's FPS counter has none to show unless the engine runs with `BOGDY_TITLE_COUNTERS=1`.
- **LarpMoreBetter** uses F2, F9 and F10 itself. ViceX's F2 can be changed in **Settings > Keys**.

### New: a test version for PengVIn, on Linux

[PengVIn](https://radicle.network/nodes/iris.radicle.network/rad:z2K8fticzSEZb5PF9YDFk2GHY3V3b) has its own ViceX, `ViceX-PengVIn-2.1.0.zip`. **We only have Windows, so we haven't been able to run it ourselves**: try it and tell us what fails. It has fewer options than on Windows.

### New: your saves, FPS and crashes

- **Your saves are copied by themselves.** ViceX copies them when the game starts and before an option that changes them (money, levels, items, missions...), into `%LOCALAPPDATA%\ViceX\save-copies`. It keeps the last six and one a day for a week; the ones you make in **Tools > Save copies** are never deleted. Turn it off there if you don't want it.
- **`restore-save.bat`** puts a copy back: close the game, open it and pick one. The saves you have at that moment are copied first. It's in the zip and in `mods\vicex`.
- **"Stays in your save"** shows with the options known to stay there once the game saves. Others may stay too: only the ones that are known say so.
- **What each option costs**, in FPS, beside it while it's on. **Tools > FPS cost** adds it all up and names the dearest ones, the Performance monitor shows it on screen, and ViceX tells you when an option costs too much. It's the most it can be: when your graphics card is the limit, you lose less.
- **After a crash**, ViceX tells you where it was as far as the game build recorded it: the game, ViceX, another mod or the graphics driver, and the last option you used. **Tools > Last crash** and **Copy crash report**. The report stays on your PC until you paste it somewhere.
- **On now** (main menu): every option that's on, with what it costs, and **Turn everything off**.
- **Fix everything** (Player): heals you, clears your stars, and flips and repairs your vehicle. Press K on it to give it a key.

### New: your own ViceX

- **A key when you need it.** When your vehicle is on its roof, your health is low or the police are after you, a line at the bottom says so, and <kbd>F2</kbd> fixes it without the menu, while the line is on screen. Change the key in **Settings > Keys**, or turn the line off in **Display > Prompts**.
- **Quick wheel.** Hold <kbd>F3</kbd> for your first eight favorites in a circle; let go to use one. Change the key, or pick gamepad buttons for it, in **Settings > Keys**.
- **Keys with Ctrl, Shift or Alt**, and gamepad combinations, for any option (K on it). **Settings > Keys** lists every key ViceX uses, and Select takes one away from its option.
- **Rules** (Tools): when this happens, do that. Eight of them, made in the menu, with ten things to wait for: in a vehicle, on foot, wanted, night, low health... The option can go back to how it was when it ends.
- **Add-ons** (Tools): text files that set options you already have, with no code in them. Four come with ViceX. Make one from what's on, share it as text, and undo the last one. [How to make one](docs/ADDONS.md).
- **Scenes** (World > Objects): keep the objects you put, up to 60 of them, in ten places and put them back later. Objects move by steps you choose, from 5 cm to 5 m and from 1 to 90 degrees.
- **Pictures** of your own game, beside the menu: the vehicles you spawn, and the outfits, vehicles and scenes you save. ViceX takes them on your PC, in `mods\vicex\pictures`, and sends them nowhere. Turn them off in **Tools > Pictures**.
- **Six more languages:** Portuguese (Brazil), Italian, Polish, Turkish, Japanese and Korean. No native speaker has checked them yet. To fix a line, edit its file in `mods\vicex\lang` and share it.

### New: things to do

- **Challenges** (World):
  - **Chaos mode**: a surprise every 15 or 30 seconds, every minute or every 2 minutes, with a countdown on screen. There are 31 of them, made from ViceX's own options: car rain, zombies, a tornado, slow motion, two more stars, a vehicle for you, everyone dancing... How wild leaves out those that can hurt you. A surprise now brings one at once. It waits in cutscenes and while loading, and it's never on when the game starts.
  - **Survive the police**: five stars and a clock until you lose them or die.
  - **Your records**: your longest time, best runs and best jumps, kept in `vicex\records.txt`.
- **Vehicles:**
  - **Drag timer**: 0-100, 0-200, 400 m, top speed and braking from 100, timed at each standing start.
  - **Jump meter**: air time, length and height of each jump.
  - **Cruise control**: let go of the accelerator and the vehicle keeps its speed until you brake.
  - **Speed limiter**, from 50 to 200 km/h.
  - **Random vehicle** in the Spawner.
- **Player:** Run indoors, and Back to where you fell (after you die outside a mission).
- **World:** Slow while the menu is open.
- **Names of your own** for saved vehicles, outfits, loadouts and locations. There are ten locations now, five before.

### Changed

- **`install.bat`'s menu has new numbers:** [1] LarpCity or LarpMoreBetter, [2] darner, [3] Tequila, [4] DarlingLucia, [5] victory-bogdy, [6] I'll show you the folder. VODKA has no number any more; ViceX still works there: press [6] and drag `vodka.exe`. `update.bat` still updates it.
- Korean text breaks between words, and no Japanese line starts with a full stop.
- Your language is kept by its name, so adding a language file doesn't change it.
- `vicex.log` says when the menu opens and closes, and when another window is in front of the game (ViceX listens to no key then).
- In larp without its trainer page (`LARP_TRAINER=1`), the menu's gamepad buttons don't reach the game any more while the menu is open.
- ViceX stays idle in darner's multiplayer (F1, Online), as it does on VI:MP's servers. Restart the game to use it again in story mode.

### Fixed

- **The menu could open behind the game**, so the menu key seemed to do nothing. It could happen with something of ViceX's always on screen, such as the FPS counter: the game's window went over ViceX's and stayed there. ViceX's now comes back on top by itself.
- **Riot mode did nothing.** People near you now fight each other, some of them armed; with Riot includes you, some come for you.
- ViceX stayed idle in story mode when VI:MP 0.3.5 or newer was installed. VI:MP now leaves its client in `mods`, offline, and ViceX took that for a multiplayer game. ViceX runs in story mode again, and still stays idle on VI:MP's servers.
- `install.bat` and `update.bat` stopped with "Get-FileHash is not recognized" when they were started from PowerShell 7. Nothing was installed or changed then; double-clicking them always worked.

### Also

- 2.0.0 has now been tried in larp and darner too, and it works in both.
- One repository: ViceX-Larp is now ViceX, for VODKA, larp and darner. The old addresses still work. ViceX-darner is archived.

## ViceX 2.0.0 (2026-12-18)

A new menu, about 140 more options (383 in all), a simpler install and far less work on the game's thread. 1.2.1 never came out on its own: its changes are part of this version.

**What has been tried in the game.** One session of about four hours in VODKA, without a crash, with God mode, Repair, Weather, Time, Infinite ammo, No reload, No recoil and Unlimited special ability. The fixes 1.2.0 tried in VODKA 0.6.3 are still here. The last fixes (cutscenes, the stalls of 5 to 9 ms, VI:MP) weren't tried in the game before the release. Back up your saves first.

### The menu

- **Sidebar, the new default look**: sections on the left, the page on the right, lit by the section's colour. Aurora is new too; Obsidian and Hologram are still in Settings › Menu style.
- **Drawn about 13 times faster** (Sidebar at 1080p: 13.4 ms a frame before, under 1 ms now), and a menu that doesn't change isn't drawn again.
- **Search finds each pick of a list**, and places, items, weapons and clothes by name.
- **K gives any option a key of its own** (Settings › Shortcut keys). It works with the menu closed.
- **Named profiles**, exported and imported as files. Reduce motion. A hint the first time ViceX opens.
- Every option has a help line, and one that can't run says why.

### New options

- **Player:** Animations (123 scenarios, or any by name), Training (Jason's and Lucia's strength, cardio and focus), Items (the game's own item list), Jump height, Jump forward, Explosive landing, Refill focus, Set cash, Set bank money, Lock cash, Lock bank money.
- **Body and clothes:** Wardrobe (the game's clothing catalog, piece by piece), ten saved outfits, dressing other people, Wear their look, Play as another character, Swap character.
- **Vehicles:** Parts, ten saved vehicles, Engine power, Brake power, Top speed boost, Grip, Fix tires, Refill nitrous, Police siren, Vehicle jump, Cruise around, the autopilot's speed and driving style, Spawn by name, a limit of spawned vehicles, Delete last and all spawned.
- **Weapons:** No spread, No recoil, spread and crosshair bloom, Weapon by name, five loadouts that keep each weapon's parts, Remove all ammo, Drop current weapon. Aim assist is off by default and works on the story's people only.
- **World:** Sandbox (Telekinesis, Gravity gun, Meteor shower, Tornado, Black hole, Zombies and more), One person (pick someone and choose from 18 actions), Objects (spawn, pick, attach, delete), Snow, Keep area clear.
- **NPCs and police:** Recruit aimed person, Bodyguards attack aimed, Hold position, Bring bodyguards, a squad of three, Clear heat, Clear identification.
- **Teleport:** Places by region, by kind or nearest, Undo last teleport. The landmarks come from gtadb.org's data of December 2026.
- **Camera and display:** First person, Free camera with five saved places, Clean screen for recording, Reveal the map, Minimap zoom, Waypoint marker, ESP filters, Arrows to hostiles, Turn all visuals off. A Radio page.
- **Missions:** Fail mission, Skip mission (every stage left, one every 3 seconds, at most 40).

### Fixed

- **FPS.** Every read of the game's memory took two system calls (4.7 µs); it now takes 8 ns. Checking that memory is there no longer stalls the game for 5 to 9 ms every few seconds. Criminal profile reads the stats in short slices, not in one stall of 2.2 s.
- **Money is paid the game's own way**: cash up to the wallet's $20,000, the bank by deposit.
- **Cutscenes.** Options that act at once wait until you're playing again.
- **Criminal profile** no longer piles up writes when Freeze criminal record is on.
- **Physique works**, on top of the character's own body, with a new Max muscle build.
- **Two copies of ViceX in one game:** the second one stays idle.
- **Gamepad:** Settings › Gamepad open has LS + RS (both sticks pressed in).

### Installing

- **`install.bat` replaces the launcher.** One zip for VODKA, larp and darner: extract it, run `install.bat`, choose your build. It checks every file, keeps your options and saves what it replaces. `install.bat /restore` goes back and `/remove` uninstalls.
- **`update.bat`** looks for a new version on GTA Hub and downloads it only when you say yes.
- The old launcher doesn't offer this version. Close it before you install.
- **VI:MP:** ViceX stays idle in a game started by VI:MP. It's a story mode trainer.
- ViceX has a license of its own, in English and Spanish: [LICENSE](LICENSE).

## ViceX 1.2.1 (not released: part of 2.0.0)

- **Missions › Skip mission.** Skips every stage left, one every 3 seconds, as the game's own stage skip does, until the game says no mission is running (at most 40 skips). Asked by a player who had to press Skip stage seven times.
- **Body and clothes › Physique works.** It set the body's "expressions", which changed nothing you could see. It now sets the game's body controls (fat and muscle of each body part) through the game's own setter, on top of the character's own body, and keeps them when the game puts its own back; Game's own puts the character's own back. How the controls are found comes from the research of KLVS and Z-ROX, through the Modmee Character Editor. New build **Max muscle**: as little fat as the game allows and every muscle at its highest.
- **Settings › Gamepad open: LS + RS.** The menu can open by pressing both sticks in. The default, RB + D-pad right, is also the character switch in darner, larp and Vodka, so a player switching character opened the menu instead (reported by a player). A gamepad that was set to Off stays Off. Not tried with a gamepad in the game yet.

## ViceX 1.2.0 and launcher 2.2.0 (2026-12-12)

Fixes and updates for darner's and larp's December releases (darner 2026.12.08 to 2026.12.11, larp 1.3.0 to 1.3.1), and VODKA as a third host. The launcher's version goes to 2.2.0: it changed a lot since 2.1.1 (the VODKA page, darner's new layouts, the crash report), and installed launchers only update to a higher version.

- **VODKA is a third edition.** [VODKA](https://github.com/skuza-oss/vodka) (0.6.0) is a fork of larp for NVIDIA RTX cards, with its own launcher and installer. The launcher has a **Vodka** page beside Darner and LarpCity, and ViceX for VODKA installs in its own folder, `%USERPROFILE%\vicex-vodka`, with its own settings. It's the same release as larp's on GTA Hub, so one update reaches both, announced once. The launcher finds VODKA where its installer puts it (`%LOCALAPPDATA%\VODKA`, or the folder in `HKCU\Software\VODKA`) or in any folder with `vodka.exe` and `vodka-launcher.exe`. It reads VODKA's version from `vodka-launcher.exe`, finds its `crashes.log` through `launcher-config.json`, and compares it with VODKA's GitHub releases. **Launch** opens VODKA's launcher, where you press Play, and loads ViceX once the game runs.
- **The controller in VODKA.** VODKA has no trainer page like darner's and larp's, so while the menu is open ViceX holds back the D-pad, A, B, X, LB and RB from what `vodka.exe` reads of Xbox controllers. A button still down when the menu closes stays hidden until it's let go. The keyboard is held back as in larp. `vicex.log` now names the host (*Host: VODKA*).
- **NPCs › Spawn person and Bodyguards no longer close the game.** Tried in larp 1.3.1 for the first time, Spawn person took the game down a moment later: the game's people native hands back a task its own script runtime has to wait on, and asked without what that runtime passes, one of the game's threads read the task and faulted. ViceX now waits for the task the way the game's own scripts do, following ViceHook's notes and code (MIT): it passes the token of the task's type from the calling script, holds the task until the game is done with it, and lets it go only then. The new person comes out invisible, as Kerosene found, so ViceX shows them and keeps them as mission entities from that same script thread. Each bodyguard gets one of the game's mission loadouts (Assault rifle, Pistol, Shotgun, Machine gun) as a weapon collection, as Kerosene arms its own. The command console and `actions.txt` still never call the people native. Tried on 2026-12-12 in Vodka 0.6.0: three people and a security guard bodyguard, each made 3 m in front of the player and visible; the bodyguard stood beside the player holding an assault rifle, and the game stayed up.
- **Vehicles › No key needed (from Kerosene).** A car you didn't buy asks for *Clone Key* and won't start until the story gives you the Key Cloner. This unlocks the vehicle you're in and clears its two immobilizer bits, the way Kerosene does it (MIT, after oakboat/gta6master and VISE), who checked it in game on 1.0.2.1. Tried in Vodka 0.6.0: it says so on the screen and the car drives, but the car tried was one ViceX had spawned, which may not have needed the key anyway.
- **Vehicles › Unlimited nitrous (from Kerosene).** Keeps the nitrous of the vehicle you're in full (`_SET_NITROUS_LEVEL`, from VISE by way of Kerosene). Only for cars fitted with nitrous: ViceX doesn't fit the part. Not tried in the game yet.
- **Wanted level 0 and Never wanted clear the stars.** Setting the level to 0 left two red stars in Vodka: the game's bounty and heat kept the search on. Wanted level 0 now also clears them, as *Clear bounty and heat* does, and Never wanted clears them whenever the stars come back. Tried in Vodka 0.6.3: two stars, then 0, and the stars went and didn't return.
- **Vehicles › Paint changes the colour.** Writing the colour into the paint's memory showed nothing in GTA VI. ViceX now paints the way the game's mod shop does: it picks the nearest of the game's own paints (1,025 with a colour in its catalog) and fits it as a mod item, primary and secondary, then checks the car a moment later. Found by VISE (MIT, letilav0) and used by Kerosene (MIT). If the paint doesn't take, ViceX says so and falls back to the old way. Tried in Vodka 0.6.3: a Bravado Buffalo went red, then green, and `vicex.log` says *Paint: done*.
- **Launch into the air and Launch people nearby launch.** Both set a speed that the game's animation undid at once, so nobody moved. Now the person is lifted off the ground and pushed (`APPLY_FORCE_TO_ENTITY`) for a few frames up to the speed asked, after Kerosene's research (MIT) on how the game moves a ped. Tried in Vodka 0.6.3: the player rose at 28.8 m/s and came down on the same spot; a spawned person and someone nearby were launched (the first at 22.6 m/s) and the spawned person was gone from the street.
- **World › Rain falls.** `SET_RAIN` stores a value that nothing draws. Rain now comes from the game's precipitation timecycle modules (drizzle, rain, heavy rain), as Kerosene's weather research (MIT) found; the weather scenes use them too. Tried in Vodka 0.6.3: Heavy put rain and splashes on the street; back to the weather's own rain, they stopped.
- **Player › Size is hidden.** It scaled the player's matrix: the scale held, but the character looked the same, and while the size wasn't normal the player couldn't walk, jump or fall (seen in Vodka: stuck 4.5 m up after a launch until Size went back to Normal). The option is gone from the menu and a size kept in the settings isn't applied, until it's known how the game draws a ped's size.
- **Give all weapons no longer says it was refused.** It worked (108 weapons and 8 melee in Vodka) but its notice read *the loadout batch was refused*. It now says *All weapons added*.
- **Teleport › Landmarks is back, with 333 places.** From "GTA VI Landmarks Data" by gtadb.org and contributors (CC BY 4.0), as Kerosene reformatted it: landmarks, transport, leisure, public services and gas stations, without the ones flagged unconfirmed, closed or unfinished, sorted by name, in `vicex\locations.txt` (add your own lines). The positions are placed by the community and approximate; ViceX sets you down on the ground there the way it does at a waypoint. Tried in Vodka 0.6.0: Abandoned Church (Grayson) set the player down on the ground beside its cemetery.
- **ViceX works beside ViceHook.** When ViceHook (Kerosene's script hook) already owns the game function ViceX's script hook uses, ViceX now runs that work as a ViceHook script instead of going without it, and `vicex.log` names ViceHook's version. ViceX doesn't ship or install ViceHook. Not tried in the game yet.
- **The launcher says LarpCity and Vodka.** The edition cards, pages and sidebar name larp's edition *LarpCity* and VODKA's *Vodka*. Folders, settings and VODKA's own install folder (`%LOCALAPPDATA%\VODKA`) don't change.
- **The launcher's home fits three editions.** In the smallest window the edition cards show their versions on two lines and only their main buttons, and the sidebar closes up so the launcher update card doesn't cover Settings.
- **The menu opens with F4.** darner (2026.12.10.04) and larp now use F5 to switch their on-foot keys, so F5 opened ViceX and changed the game's controls at once. F4 is free in both. A ViceX that had F5 saved (the old default) moves to F4 once and says so on the screen; F5 chosen again after that stays.
- **ViceX's thread no longer takes the game down with it.** An error on ViceX's own thread (out of memory, a file it couldn't read) ended `darner.exe` or `larp.exe`. ViceX now stops, writes why in `vicex.log`, and the game goes on.
- **Teleport, bring vehicle and Spawn inside keep working after an object vanishes.** A native the game faults in once was turned off until the game restarted. `vicex.log` showed `SET_ENTITY_COORDS` and `GET_CLOSEST_VEHICLE` faulting while reading a few bytes past address 0: a vehicle or person that was gone, not a broken native. Faults near address 0 now skip that one call; the native is turned off only on the third, or at once on any other fault.
- **The launcher finds darner's current releases.** darner's FULL zip now has `series-x.cmd`, `series-s.cmd` and `bin\darner.exe`, like larp, and no `Play-Darner.cmd`, so the launcher didn't recognise the folder and couldn't start darner. It now looks for those, starts darner with `series-x.cmd`, and still knows a source build by `Play-Darner.cmd`. Neither host's scripts make the other's folder look like its own. Darner's link points to its GTA Hub releases (the old one was gone).
- **The launcher finds and starts darner as it's released now.** darner's releases are a single `darner.exe` put beside `game_scarlett_master.exe`, with no script; players reported *ViceX is looking for play-darner.cmd*. The launcher now knows that folder, starts `darner.exe` itself, and sets `DARNER_TRAINER=1` for that run only, so the controller keeps the D-pad and buttons from the game while the menu is open (darner reads it only from its environment now). It also looks in `%LOCALAPPDATA%\CNF-Larp`, where America's Launcher puts larp.
- **Teleport to waypoint no longer leaves you stuck.** Asking for a second waypoint trip while one was still landing (on foot, then in a car) left the first one's person or vehicle frozen. The running trip now lets go first.
- **larp 1.3.0's AMD and Linux builds are compared with 1.3.0.** larp 1.3.0 put every build's zip under one tag; the launcher now counts a release for a build when it has that build's zip, and reads the build from `BUILD.txt`'s words (*Windows AMD*) when the version has no build in it.
- **The larp release check compares like with like.** larp publishes a build for each kind of graphics card under its own tags (`v1.3.1-rc.4` for NVIDIA, `-amd-`, `-arc-` for Intel Arc, `-linux-`). An Intel Arc larp was told an NVIDIA build was newer. The launcher now reads the build from `BUILD.txt` (*LarpCity v1.3.1-arc-rc.4*) and only compares releases of that build, and skips test builds (`-rc.3-test1`).
- **A fault inside a native no longer releases another thread's lock.** After a native faults, ViceX gives back the natives' lock the native took, so the game doesn't freeze. If the native faulted before taking the lock, another game thread could be holding it, and ViceX released that thread's lock. It now releases the lock only when it's its own thread's. A lock another live thread of the game holds is left to that thread, and `vicex.log` says so.
- **`vicex.log` says what was used before a crash.** Each option you use is written to the log just before it runs (*Menu: Vehicles/Repair*, *Menu: Player/God mode on*), so the last line before a crash names the option. The log also rotates during a long session, not only when the game starts, so it never grows far past 512 KB.
- **Copy diagnostics shows the game's last crash.** Besides the end of `vicex.log` (now 40 lines), the launcher adds the newest report in the host's `crashes.log`, with its fault, registers and stack, and how long ago it was written. That's enough to tell a crash in ViceX from one in the game or the host. The report is the newest by time: larp's `crashes.log` isn't always in order.
- Looked into, not ViceX: darner on 2026-12-10 (a test build of darner, ViceX 1.0.2) was closed by the game's own watchdog. A game thread stopped answering for longer than the game allows, and its watchdog thread wrote to address 0 on purpose. No ViceX code was on the watchdog's stack, and no thread was running ViceX at the time.
- Checked, no change needed: larp 1.3.1 and darner still read the game's keyboard through `GetAsyncKeyState` (Raw Input is only for their mouse), so ViceX keeps the menu's keys from the game as before. ViceX 1.1.0 on LarpCity 1.3.1-arc-rc.4 found the clock, gravity, the player, 6805 natives and 89 of 89 of the game's functions (`vicex.log`).
- Tried: core 67 groups, update 14, launcher 29, actions, player, watch and clock tests (new: the F5 move, darner's FULL layout, the larp builds, the fault rule), darner's bare `darner.exe`, larp's one-tag builds). Checked against the folders on a real PC: LarpCity v1.3.1-arc-rc.4 reads as an Arc build and is newest; a `darner.exe` beside the game is found and started with it; what the launcher starts sees `DARNER_TRAINER=1` and starts in the host's folder, while the launcher's own environment stays as it was. `tests/launcher_integration.mjs` (71 checks) and `tests/setup_integration.mjs` (49) pass. MSVC `/analyze` over every source: two small fixes (a COM call on the installer's worker, a guard in the native-call builder), the rest checked as false positives.
- Tried for the crash work: core 68 groups, update 15, launcher 29, actions, player, watch, clock and injection tests (new: the refused native, the lock rule, the menu's log line coming before its action, `crashes.log` out of order). `tests/launcher_integration.mjs` (71) and `tests/setup_integration.mjs` (49) pass. MSVC `/analyze` over the changed sources found one missing check, now added, and two large stack frames on the game's main thread. Copy diagnostics read the real `crashes.log` of larp and darner on this PC correctly.
- **The launcher no longer closes on an unexpected error in a task.** Neither of its background threads (downloads and installs, and watching the game) caught exceptions, so one thrown inside a task (out of memory, a path Windows can't convert) ended the launcher. Busy cards now say *Something went wrong* and can be tried again, and a self-update that was downloading shows as failed.
- **ViceX-Setup names VODKA.** The installer's texts, and the terms in the payload, said darner and larp only.
- **Translations for the new texts.** The menu's group names, the F4 notice and the favorite shortcuts' notices are in `vicex\lang` in every language (941 texts each).
- A development reload of the core (`vicex.dev`) waits 50 ms after giving the keyboard and controller imports back, so a game thread still inside ViceX's hook leaves it before the core is unloaded. Players don't reload the core.
- Checked, no change needed: VODKA 0.6.1 to 0.6.3 (released 2026-12-12) change nothing ViceX relies on: `XInputGetState` from xinput1_4, `GetAsyncKeyState`, `vodka-launcher.exe`, `launcher-config.json`, its install folder and `larp-image-*`. Its patch table grew to 126 addresses, none near one ViceX uses. larp 1.3.1's `bin\launch.ps1` (from the release's UPDATE zip, checksum matched) still sets `LARP_TRAINER=1`, and its `BUILD.txt` reads as before.
- Tried in the game: ViceX 1.2.0 loaded by launcher 2.2.0 into LarpCity 1.3.1-arc-rc.4 on an RTX 4080 SUPER: `vicex.log` says *Host: larp*, the keyboard hook is in place, and it found the clock, gravity, the player, 6805 natives, 89 of 89 of the game's functions and 941 texts in each language, then *press F4 to open the menu*. The menu, tried on a keyboard in story mode: F4 opens and closes it on the account screen and in the game; the arrow keys move the menu and not the character while it's open; Wanted level 1 and 0 (the game reports the crime, and the menu flashes red and blue while wanted), Never wanted, Heal and armor, Add cash $10,000 (the game says it was deposited), Spawn vehicle (Coil Raiden, with the player inside), Repair, Time and Weather, Teleport Forward, and To waypoint twice in a row (the car still drives afterwards). The Partner page shows its four options; the language changes at once.
- Tried on VODKA 0.6.0 (same PC): VODKA's launcher started the game with ViceX 1.2.0 from the VODKA edition: `vicex.log` says *Host: VODKA*, the controller hook and the keyboard hook are in place, and it found the clock, gravity, the player, 6805 natives and 89 of 89 functions. F4 opens the menu on the account screen and Settings works. The game itself wasn't reached: VODKA was compiling 60,627 shaders for the first time (several hours).
- Tried for the final review: a clean build of every target, MSVC `/W4 /permissive- /analyze` over all 50 sources with no warnings; core 68 groups, update 16, launcher 29, actions, player, watch, clock, loader, probe and injection tests; `tests/launcher_integration.mjs` (71) and `tests/setup_integration.mjs` (49) pass.
- Tried in Vodka 0.6.0 on 2026-12-12 (RTX 4080 SUPER, keyboard, story mode, after its first shader compile): `vicex.log` says *Host: VODKA*, 91 of 91 functions and the script hook on, and *333 landmarks*. The menu opens with F4; Spawn vehicle (a Benefactor Dubsta), No key needed, Spawn person, a bodyguard and Teleport › Landmarks work. Seen once: the first Dubsta was made but the player wasn't put inside, and `vicex.log` showed a native skipped on a vehicle not there yet; the second time it worked.
- Not tried in the game yet: a gamepad (no controller was connected, so the controller hold is untried on larp and VODKA), ViceX's options inside the game on VODKA, starting darner through the launcher with `DARNER_TRAINER`, and the new lock rule.

## Launcher 2.1.1 (2026-12-08)

A fix for the launcher only. ViceX's own version stays 1.1.0.

- **Choosing Series S no longer closes the launcher.** On the LARP page, *Start with › Series S* froze the launcher and closed it a few seconds later, wherever larp was installed. The window kept a pointer to the state it had last drawn, which was gone by the time a click ran, so the click read freed memory. The window now keeps its own copy of what it drew, which also covers the other clicks that read it.
- **Known issue in ViceX 1.1.0:** *Player › Money › Add bank money* says "no bank account in the inventory yet" for some players even with money in the bank. It's being looked into; Add cash isn't affected.
- Tried: reproduced the crash with 2.1.0 (Windows recorded an access violation in the launcher), then with 2.1.1 switched Series X and Series S seven times on a real install: the choice is saved and the window keeps responding. The unit suites (launcher 29 groups), `tests/launcher_integration.mjs` (71 checks) and `tests/setup_integration.mjs` (49 checks) pass.
- Not code-signed, as before: SmartScreen may warn; check the file against the release's `SHA256SUMS.txt`.

## Launcher 2.1.0 (2026-12-08)

The launcher gets an installer, a first-start welcome, a reworked window, and it now tells you when darner or larp itself has a newer release. ViceX's own version stays 1.1.0.

- **Two downloads.** `ViceX-Setup-2.1.0.exe` installs the launcher for your Windows user, without administrator rights: `%LOCALAPPDATA%\Programs\ViceX`, a Start menu entry, an optional desktop shortcut, and an entry in Settings › Apps › Installed apps that uninstalls it. Running it again updates or repairs; it closes a running launcher first and leaves one that's busy installing alone. `ViceX-Launcher-2.1.0.exe` is the same launcher as a portable file that runs from any folder. Both are single files with no DLLs or runtimes beside them.
- **Uninstalling keeps your things.** Both editions (`vicex-darner`, `vicex-larp`), darner and larp are never touched; the launcher's settings, history and download cache stay too unless you tick *Also remove the launcher's settings*. Shortcuts are removed only if they point at the installed launcher. The uninstaller removes itself once its window closes.
- **The launcher knows how it runs.** Settings › About and Copy diagnostics say *Installed for this user* or *Portable copy, in …*. When the installed launcher updates itself, the version in Installed apps follows.
- **First start.** A welcome page says what the launcher does, which hosts it found on this PC, and that nothing is downloaded or changed until you press Install or Update.
- **darner and larp releases.** With *Compare darner and larp with their releases* on (Settings), the launcher reads the host's public release list (larp's on GitHub) and compares it with the version it finds installed, read from the host's own files (LarpCity's `BUILD.txt`, for example). The card says *newest* or *v… out*, and the LARP page links to the release. It only tells you: hosts are never downloaded, changed or launched in a different version, and a newer host release is not offered as a ViceX update.
- **A reworked window.** Deeper glass, light running along card borders, a slowly drifting background, edition cards that adapt to narrow windows, clearer states for checking, installing, launching and errors. Animations only show what has already happened; *Reduce motion* (or Windows' own setting) stills them. The window draws at the display's rate only during a transition, about 30 frames a second while a spinner or progress bar runs, and the background's light only while the window is in front and used in the last minute.
- Tried: the unit suites (update 14 groups, launcher 29, core 64); `tests/launcher_integration.mjs` (71 checks, installs, updates and self-update against a local stand-in for GTA Hub); the new `tests/setup_integration.mjs` (49 checks: quiet and windowed install, update over an install, the installed launcher updating itself, a running launcher closed first, uninstall with and without data, a user's own shortcut kept, the uninstaller deleting itself). Installed and uninstalled the release build on a real Windows 11 user: Start menu, Installed apps, desktop shortcut, the welcome, the LARP page showing LarpCity v1.2.6-rc.1 as the newest release; settings were kept. Both exes import only Windows' own DLLs.
- Not tried: a fresh Windows install or virtual machine, Windows 10, the CMake/CI build of the installer (it builds with MSVC locally), and loading ViceX in the game with this launcher build.
- **Not code-signed.** ViceX has no code-signing certificate, so Windows SmartScreen may show *Windows protected your PC* for both files; *More info › Run anyway* starts them. Check the file against the release's `SHA256SUMS.txt` first.

## Launcher 2.0.0 (2026-12-08)

A new ViceX launcher, released on its own (`ViceX-Launcher-2.0.0.exe`, GTA Hub tag `launcher-v2.0.0`). It no longer carries the mod inside: it installs, updates and loads ViceX for darner and for larp, each in its own folder (`%USERPROFILE%\vicex-darner`, `%USERPROFILE%\vicex-larp`). ViceX's own version stays 1.1.0.

- **A new window.** Home with a card for each host (installed and latest version, status, Launch), GTA Hub's latest releases and recent activity; a page for Darner and for LARP with the release notes, where the host is (found, or Locate…) and the install; Settings; Support (community, GTA Hub, logs, Copy diagnostics). Notifications, dialogs and short animations; Direct2D, redrawn only while something moves. Keys: F5 or Ctrl+R checks for updates, Ctrl+1–5 switches pages, Esc closes a dialog.
- **Copy diagnostics** puts what a bug report needs on the clipboard: the launcher's and each edition's version, the host's version (for example LarpCity's) and the end of each `vicex.log`, with your user folder hidden.
- **Check for updates.** Reads GTA Hub's public release lists (no account, no key, HTTPS only), for ViceX on both hosts and for the launcher. One check at a time; the result shows on each card and in the notifications. Optionally at every start. Betas only if you switch them on. When GTA Hub can't be reached, the last answer is shown, marked as such.
- **Nothing downloads without your yes.** Install and Update open a dialog with the version, the size and the notes first.
- **Safe installs.** Every download is checked against the release's `SHA256SUMS.txt` and the payload's edition and version; a cut download resumes; the new version is unpacked beside the old one and swapped in only when it's complete. Your settings, log and other files move across, the old version stays as the previous one, and **Restore previous** brings it back. An install whose `vicex.dll` is in use (the game running) isn't touched.
- **The launcher updates itself** the same way, restarts into the new version, and goes back to the old one if the new one doesn't start within 45 seconds.
- **Your older ViceX is kept.** On its first start the launcher finds the folder the single-exe ViceX unpacked to (`%USERPROFILE%\vicex`) and keeps it, settings included, as ViceX for the host it last ran in. Nothing is moved or deleted.
- Tried: checking the real GTA Hub, installing ViceX 1.0.3 for darner and 1.0.3-beta.2 for larp from it, and adopting a copy of a real 1.0.3-beta.4 folder; every install, update, restore, error and self-update case against a local stand-in for GTA Hub (`tests/launcher_integration.mjs`). Tried in the game: installed 1.1.0 for larp with the new window, pressed Launch with GTA VI running in LarpCity 1.2.5-rc.1, and ViceX loaded (menu, game functions, vehicles and translations). Not tried yet: darner with the new launcher, and the launcher's own update from GTA Hub (no launcher release existed to update to).

## 1.1.0 (2026-12-08)

The larp release. ViceX now runs on **larp** as well as darner, and this version gathers the four 1.0.3 betas with the fixes for what testers reported on them in the community. Tried in the game through LarpCity 1.2.5-rc.1: the menu opens and works, and Add cash and Add bank money add money (vicex.log shows the balance going up). Back up your saves first: the options below marked "not tried in the game" can still go wrong.

- **larp support.** The launcher finds `larp.exe` once the game runs inside it (`larp-image-*.dll`) and injects ViceX the same way it does for darner. The trainer reads larp's window title for the FPS counter, and the controller's menu buttons go through larp's shared page with `LARP_TRAINER=1`. Tried with LarpCity 1.2.5-rc.1.
- **The menu's keys stay out of the game.** While the menu is open, the arrows, Enter and Backspace read as up to the game (WASD and the other keys still get through). ViceX swaps the host's own `GetAsyncKeyState` import for this and now gives it back when it stops, so a reload or an exit leaves the host as it found it.
- **Menu sounds.** Moving, selecting, going back and switching an option each have a short, quiet sound, synthesized in memory: no files. One tester heard none on larp; that's still open.
- **Pages in groups.** Long pages are split into groups (Player: Movement, Defenses, Money; Vehicles: Performance, Fuel & engine, Customize, Safety & assists, Ownership; Weapons: Ammo, Damage; World: Weather & sky, Traffic & population, Time & physics, and others), so you find an option without scrolling through dozens.
- **Player › Money › Add bank money.** $10,000, $100,000 or $1,000,000 straight into the bank account, not the wallet. It only writes the bank (or, before you have one, the safe); if neither exists yet it says so on screen and changes nothing. vicex.log shows the new balance.
- **New: Settings › Gamepad open.** RB + D-pad right (as before), LB + RB, or Off. Players reported RB + right also switched character; pick another combination, or Off to open the menu only from the keyboard.
- **New: Settings › Favorite shortcuts.** Ctrl + 1–9 or Alt + 1–9 run your first nine favorites without opening the menu: an action runs, an option switches on or off. Off by default.
- **Both new settings belong to the computer**, like Open menu key: profiles and Reset don't change them.
- **Fixed: the game crashed with the criminal profile shown.** Clear criminal record and Show profile scanned every stat filed under "Criminal" (about 1,700, story progress among them), and Clear wrote 0 to all of them. Now only the crime stats ViceX knows by name are read or written, and Show profile reads them every 15 seconds instead of every 5. Not tried in the game yet.
- **Fixed: ViceX crashed larp on every start** in the first 1.0.3-beta.4 test build (the menu's group labels were read after they were freed).
- **Fixed: ViceX could hang the game when it stopped.** The loader now waits a bounded time for the trainer to finish and keeps the trainer loaded rather than pulling it from under a running thread.
- **Spawn vehicle no longer moves the previous one.** Spawning quickly again could pick the vehicle spawned before as the new one and move it; a larp log showed the game's SET_ENTITY_COORDS faulting there, after which ViceX stops calling it (teleports included) until the game restarts. Now the previous vehicle is left alone unless you're in it. The car-spawn crashes reported on larp haven't been reproduced, so this may not be all of it.
- **Give all weapons** gives ammunition a few weapons at a time and writes what the game took to vicex.log. Not tried in the game yet.
- Translations for every new text in French, Spanish, Russian, Chinese and German.

## 1.0.3-beta.3 (2026-12-10)

New: little sounds in the menu. Moving between options ticks, Enter confirms, Backspace goes back, and switching a feature on or off plays its own sound. They're synthesized on the fly — no files, nothing unpacked — and quiet enough not to fight the game's own audio.

## 1.0.3-beta.2 (2026-12-10)

Fix: the menu's keys no longer reach the game while the menu is open. darner and larp read the keyboard by polling `GetAsyncKeyState`, so ViceX now swaps that one import in the host's own table: while the menu asks, the arrows, Enter and Backspace read as up to the game — WASD and everything else still get through. The hold is a timestamp, so if ViceX stops it frees the keys within a third of a second.

## 1.0.3-beta.1 (2026-12-10)

First beta of the larp-compatible build. The launcher now detects **larp** as well as darner: it finds `larp.exe` once the game is running inside it (the `larp-image-*.dll` module loaded) and injects `vicex.dll` the same way. The trainer finds the game's image under its larp name and reads the FPS from larp's window title (`| larp`). The controller's menu buttons work through larp's shared page with `LARP_TRAINER=1` (or `DARNER_TRAINER=1`).

- larp support is detected and wired, but **not tried in the game yet** — report what works to the community.
- Everything else is the 1.0.3 build: single-file `ViceX.exe`, unpacked to `C:\Users\<you>\vicex\`.

## 1.0.3 (2026-12-10)

ViceX is now a single file. **ViceX.exe** carries the whole mod inside it: download it, run it, and it unpacks the mod to `C:\Users\<you>\vicex\` and injects it into GTA VI running inside darner by itself — no unzipping into `darner\mods`, no manual install. The mod itself is unchanged from 1.0.2.

- The launcher keeps your settings and log (`settings.ini`, `vicex.log`) untouched when it unpacks.
- If unpacking fails it says so and offers to try again.
- Antivirus note: an injector trips heuristic scanners — a VirusTotal flag on ViceX.exe is a known false positive; the file is clean.

## 1.0.2 (2026-12-10)

New: a build without the gym, outfits, bodyguards and vehicle liveries, and a menu that works with darner's new test build. The menu opens and works in the game; the options still go to the community to say which work — back up your saves first.

- **Body and clothes › Physique: your character's build without the gym.** Skinny, Slim, Average, Athletic, Toned, Muscular, Bodybuilder, Out of shape, Heavyset or Strongman, for Jason or Lucia, whoever you play. It sets the body's own muscle and weight shapes (arms, chest, back, belly, legs...) through the game's code, as the gym would, and leaves the others (breasts, hips, shoulders' width) as they are. It's kept with your settings and set again after each load, character switch or outfit change; Game's own makes ViceX stop changing it (load the save to see your gym build again). The shapes come from the zip's `vicex\body.txt`.
- **Body and clothes › outfits.** Random outfit, and the game's own outfits by name: Jason's (82), Lucia's (134) and Other outfits (137, made for anyone; not all fit). An outfit that isn't for the character you play says so. From the zip's `vicex\outfits.txt`.
- **NPCs › Bodyguard.** A security guard, a tactical team member, a gang member or a dirty cop appears in front of you, armed (Bodyguard weapon: assault rifle, pistol, shotgun or machine gun), can't be hurt, joins your group, follows you and fights whoever fights you; left far behind, they catch up. Up to six; **Dismiss bodyguards** sends them away.
- **Vehicles › Livery and Extras.** The paint design (1 to 10) of the vehicle you're in, when it has some, and its extras (roof, bars, spoiler...) one by one or all at once.
- **Fixed: Give all weapons gives the weapons again.** In 1.0.1 it gave none at all, and before that only guns. It now reads both of the game's weapon lists (knives, bats, golf clubs and the other melee and thrown weapons included, leaving out animals' attacks, vehicles' guns and bare hands) and gives them the way menyoo-dx12 does: a few on each frame, each through the inventory with its ammunition, and any the inventory refuses as part of a loadout. The first gun given is put in your hand, and vicex.log says how many the game took. Not tried in the game yet.
- **The menu's pages are grouped.** Body and clothes is inside Player, NPCs and Police inside World, Camera and HUD and ESP inside Display; Missions and Tools stay on the main menu.
- **Works with darner's new test build** (v2026.12.05.01-test): it reads the new window title and skips the new preload window, and the controller's menu buttons stay out of the game while the menu is open. That darner needs a build that loads `vicex.dll` from the mods folder (this one does); the previous darner works as before.
- 22 more of the game's functions (menyoo-dx12's findings for build 1.0.2.1), each checked by its first 32 bytes at start: an option whose functions don't check out stays hidden.
- The community moved. (Today it's on Discord: https://discord.gg/DhajENR5vJ.)
- Credits: WorldSmith (research and development) and Cavs.

## 1.0.1 (2026-12-05)

Fixes for what the community reported on 1.0.0. **Not tried in the game yet**: back up your saves first and say on the Discord whether they're fixed.

- **The spawner shows every kind again.** Only Boats and Trains showed: the rows of Cars, Motorcycles and bikes, Aircraft, Emergency and military and Work vehicles were taken for options the game lacks and hidden. A test now checks every kind's rows stay.
- **Boats, helicopters and planes no longer stay in mid-air.** The game's spawn makes a vehicle two metres up, and ViceX then puts it on the ground in front of you; it found the new vehicle with GET_CLOSEST_VEHICLE, which leaves out boats and aircraft, so those were never moved. Now they're also looked for in the game's vehicle pool.
- **Infinite ammo no longer stops you after a few shots.** It was set again on every weapon twice a second, and setting it again restarts the weapon's shooting: about five shots, then a three-second wait. Now it's set again only when your weapons (or your character) change. The same for No reload.
- **The Criminal profile only touches crime stats.** It also took any stat whose name had "heat", "police", "wanted", "crim" and the like in it, which can be the story's own progress; Clear criminal record and Freeze criminal record then wrote those too, the likely cause of the broken saves reported (a black screen after loading, a character who can't fight). Now it takes only the crime stats ViceX knows by name, Clear criminal record leaves yes/no stats and honor alone, and the frozen values 1.0.0 kept in `vicex\criminal-profile.ini` for other stats are dropped. **A save that already broke needs your backup**: ViceX can't tell what those stats were before.
- **Nothing is applied while a save loads.** The options left on, and the choices kept in the settings (Size, Sea level, Run speed...), were applied as soon as the game started, during the loading screens; with Keep level or Freeze criminal record on, that could hang the game on a black screen. Now they wait until your character has been in the game for 10 seconds, and again after each load.

## 1.0.0 (2026-12-04)

ViceX leaves beta. Every option was checked against the game's own data on [rage.tools](https://rage.tools/#/gta6) (GTA VI build xboxsx-930), the ones that didn't work were fixed or taken out, and the menu speaks six languages. **What's new or changed below hasn't been tried in the game yet**: back up your saves first and say on the Discord which work.

- **The menu in French, Spanish, Russian, Chinese and German.** Settings › Language; English stays the default. Every option and help line is translated, and the usual notices; names from the game (vehicles, places) stay as the game has them.
- **Translations anyone can fix or add.** The menu's texts are also in `vicex\lang` (one file per language, `English = translation`): ViceX reads them when it starts, so a fix shows without a new version, and a new file (from `template.txt`) adds a language to Settings › Language. Changes go to the public ViceX-translations repository through pull requests, and each version ships the merged files.
- **The spawner by real kinds of vehicle.** Cars (Compacts, Sedans, Coupes, SUVs, Pickups, Muscle, Sports, Sports classics, Supercars, Off-road), Motorcycles and bikes (Motorcycles, Bicycles, Quad bikes), Boats, Aircraft (Planes, Helicopters), Emergency and military, Work vehicles (Vans, Trucks, Trailers, Industrial, Utility, Service) and Trains. Every model is in its kind with the game's own name (Bravado Banshee, Declasse '84 Bobcat XL...), from the game's vehicle data as rage.tools lists it, in the zip's `vicex\vehicles.txt`.
- **Weather by its real names.** The 24 weather types of GTA VI (Clear sky, Sunny, Scattered clouds, Haze, Sea fog, Drizzle, Showers, Tropical storm, Hurricane...) instead of guesses, and the weather scenes use them.
- **Explosive ammo and Fire ammo by name.** Grenade, Sticky bomb, Dynamite, Rocket, Tanker explosion, Firework, Lightning strike...; Molotov, Flame jet, Fire arrow, Phosphorus round... instead of "Type N".
- **Criminal profile › Level.** Pick your character's level, as the game's profile shows it: Professional, Hardened, Violent, Psychopath or Irredeemable, for Jason or Lucia, whoever you're playing. **Keep level** holds it there whatever crimes you commit (or holds the one you're at), Show profile shows it on top, and Undo changes puts it back as ViceX first read it.
- **From menyoo-dx12's findings, through the game's own functions:** Partner › **Relationship** (Jason and Lucia's: Inseparable, Close, Steady, Strained or Broken off) and **Keep relationship**; a **Missions** page (Skip stage, Restart stage, Restart mission, Quit mission, through the pause menu's own events); World › **Sea level** (flood the city up to +60 m, or drain the sea); Player › **Size** (tiny to giant) and **Stance** (crouch, low crouch, prone, cower, stand up); Vehicles › **Always clean**, **Make it filthy**, **Autopilot to waypoint** and **Stop autopilot**; Teleport › **Into the nearest vehicle**. 23 more of the game's functions, each checked by its first bytes at start.
- **Tools › Save the game's stats.** Writes every stat the game keeps (name, value, kind and ids) to `vicex\stats-dump-N.txt`, a new file each time. The Criminal profile now reads up to 2048 crime stats (it stopped at 256).
- **A simpler Criminal profile.** Level and Keep level, then Show profile, Clear criminal record, Freeze criminal record and Undo changes. Read profile, Parameter, Set value, Reset parameter and Reset whole profile are gone.
- **Fixed:** Unlimited stamina and Fast health regeneration now use the natives rage.tools confirms for this build. Make it mine says on screen why it couldn't (for example, a full garage: your current car needs a free spot). Blackout's help says what it does: it turns off the lights in the distance.
- **Removed:** Weapon set. Its sets come from GTA V and none is confirmed in GTA VI; Give all weapons still works.
- **New:** Police › No police dispatched, Camera and HUD › Drunk effect, World › Waves (from flat calm to a hurricane swell).
- Credits: WorldSmith (research and development) and Cavs.

## 1.1.0-beta (2026-12-04)

Fixes for what the community reported, and options from the game's own functions. **None of the new or fixed options below has been tried in the game yet**: they're built and tested against stand-ins, and each says so in this list. Back up your saves first and say on the Discord which work.

- **One download, on GTA Hub.** ViceX now comes as one zip, `ViceX-1.1.0-beta.zip`, with no installer and no setup exe: unzip it into darner's mods folder. The zip has `INSTALL - INSTALAR.txt` with the steps in English and Spanish; the README's install steps and the GitHub links are updated.
- **Weapons work through the game's own inventory code.** GTA VI's weapon natives do nothing in this build, so Give all weapons, Weapon set, Full ammo, Refill current weapon, Remove all weapons and Infinite ammo now call the game's inventory functions directly. New: **No reload**, **Damage multiplier** (x2 to x25), and **One-hit kill** shows again (the player's damage at 100). Remove all ammo is gone (it did nothing). The shots of Explosive ammo, Fire ammo and Teleport gun are also told by the weapon's own timing, and aimed at the person or vehicle under the crosshair when the game's ray test misses. Not tried in the game yet.
- **ESP and the nearby options read the game's entity pools.** GET_PED_NEARBY_PEDS and GET_PED_NEARBY_VEHICLES fault in this build, which left the ESP empty and the NPCs options doing nothing. ViceX now walks the game's people and vehicle pools (positions read straight from each entity) and puts each one on screen with the game's camera, read from its memory, at the screen's real shape. Not tried in the game yet.
- **Spawned vehicles land on the ground, in front of you, with you inside.** The game's spawn drops the vehicle two metres up; ViceX now moves it 6 m in front of you, onto the ground there, facing your way, settles it on its wheels and lets it drop the last bit. **Spawner › Spawn inside** puts you in the driver's seat, on by default and kept in the settings. Not tried in the game yet.
- **The spawner by kind of vehicle.** Cars, Motorcycles and bikes, Boats, Aircraft and Other vehicles, read from the game's own model table (each model's vehicle type); a kind with more than 30 models is split into rows by name (A to F...). Without the table, one list as before.
- **Criminal profile**, a new page: your crime stats, read from the game's stats table. Show profile (on screen), Read profile, Parameter (pick one), Set value (type it), Freeze or unfreeze (kept at its value, also after ViceX restarts: `vicex\criminal-profile.ini`), Reset parameter, Undo changes (back to what ViceX first read) and Reset whole profile. Not tried in the game yet.
- **Police:** Clear bounty and heat, Six-star wanted level, No witnesses. **Vehicles:** Refuel, Infinite fuel, Neon lights (and their color), Drift mode. **Camera and HUD:** Night vision, Thermal vision. **Player › Clean up** also through the game's own function. Not tried in the game yet.
- **The menu's text no longer overlaps.** An option's name now ends where its value, switch or icon starts, a long value is shortened with "...", and long notices take two lines. The menu keeps its shape on 4:3, 16:10 and ultrawide screens (it was laid out as a share of the screen's width while its text follows the height). Checked by drawing the real menu at 720p, 1080p, 1366×768, 4:3, 16:10, 21:9 and 32:9.
- **How the game's functions are found.** Where they are comes from menyoo-dx12's documented findings for build 1.0.2.1; ViceX checks each one's first code bytes at start, leaves out the options of any that don't match, never calls one again after a fault, and writes which matched to `vicex.log` ([docs/PORTING.md](docs/PORTING.md#the-games-own-functions)). The code that calls them is ViceX's own.

## 1.0.0-beta (2026-12-04)

ViceX Beta: the first version on the releases page, with an installer. It has everything in the previews below, which weren't released on their own.

- **Every option shows.** There's no dev mode for players any more: options that haven't been tried in the game show with the rest, with no `vicex\vicex.dev` to make. **One that goes wrong can freeze the game, and Make it mine changes the save**: back up your saves first (in darner: F1, Tools, Export save) and say on the Discord which work. `vicex.dev` is now only for working on ViceX: with it, the loader reloads new builds of the core.
- **An installer.** `ViceX-1.0.0-beta-Setup.exe` puts ViceX into darner's mods folder and makes the folder when it isn't there, updates an older ViceX and keeps its settings, uninstalls it, and says when the game has to be closed first. It's in Spanish when Windows is ([docs/ARCHITECTURE.md](docs/ARCHITECTURE.md#the-installer-srcsetup)). The zip is still there for unzipping into the mods folder by hand.
- **The vehicle list comes with the download.** `vicex\vehicles.txt`, from worldsmith's pack, so Spawn vehicle and Make it mine work with nothing else installed. Like worldsmith's, it's only in the download, never in this repository.
- **Instructions in Spanish.** `vicex\LEEME.txt` next to `README.txt`, and the README's install steps.
- Tools › Command console no longer needs dev mode.

## 0.1.0-preview.4 (unreleased)

About a hundred more options through GTA VI's script natives, five new pages, and drawing of ViceX's own over the game. Options that haven't been tried in the game show only in dev mode (`vicex\vicex.dev`) so testers can try them: **a native called with arguments it doesn't take can freeze the game**, so try them on a save you have a copy of. What can't be done yet, and why: [docs/PORTING.md](docs/PORTING.md#not-possible-yet).

- **From worldsmith's DLL.** Player › Add cash, Vehicles › Paint, Rainbow paint, Remove tracker, and Make it mine the way worldsmith does it: the car you're in becomes your character's active car in the save, and the old one is parked at a free garage spot. They call the game's own code where worldsmith does, each place checked by its code bytes at start ([docs/PORTING.md](docs/PORTING.md#from-worldsmith)). Thanks to worldsmith's author. **Make it mine changes the save**: back it up first.
- **NPCs › Spawn person** (like you, or like the nearest person), through VI_CREATE_PED_ASYNC run inside one of the game's script threads: ViceX hooks the start of PLAYER_PED_ID's handler as worldsmith does ([docs/PORTING.md](docs/PORTING.md#from-worldsmith)). Not tried in the game yet.
- **New pages: NPCs, Police, ESP, Camera and HUD, Tools.** An adapter can now add pages of its own (`IGame::GamePages`); they come after Profiles, and their rows in the main menu after Partner. Their choices can be live: used as soon as the choice changes, saved, used again at the next start, and set back by Reset.
- **People and vehicles nearby.** GET_PED_NEARBY_PEDS and GET_PED_NEARBY_VEHICLES hand back an array of the game's that ViceX reads ([docs/PORTING.md](docs/PORTING.md#people-and-vehicles-nearby)). NPCs › Freeze people nearby, People nearby invincible, People nearby can't aim, Kill, Launch and Disarm people nearby, Freeze, Explode and Launch vehicles nearby, Doors of vehicles nearby, Nearby range, Forcefield with its strength and radius. The player's vehicle and the story's other character are left alone.
- **ESP.** Boxes (corners or full) around the people and vehicles near you, coloured by what they are (police blue, fighting you red, the other character green, the dead grey), with health bars, what each one is (vehicles by name, from `vehicles.txt`) and how far, lines from the bottom of the screen, and a range of 50 to 400 m.
- **Shots.** Weapons › Explosive ammo, Fire ammo and Teleport gun act where the player's shot lands, worked out from the camera and tested against the world ([docs/PORTING.md](docs/PORTING.md#shots)). Explosive ammo type and Fire ammo type choose one of 40 of the game's explosion types, by number: their names aren't known yet.
- **Player:** Max health, Restore all vitals and Keep vitals full (GTA VI's six vitals), Unlimited special ability, Use special ability, Freeze yourself, No gravity, No collision, Air jump, Run speed, Opacity, Launch into the air.
- **Vehicles:** Bring last vehicle, Explode last vehicle, Engine, Stop dead, No vehicle damage, Auto repair, Lights, Doors, Indicators, Keep engine running, No vehicle gravity, Horn boost, Seatbelt.
- **Weapons:** Refill current weapon, Remove all weapons (fists only, no ammunition).
- **World:** Time of day, Clock speed (half, a quarter, double, four times: the length of the game's minute), Traffic density, Pedestrian density, Ghost town, No trains, No boats, Put out fires, Blackout, Riot mode. Weather lists the types GTA VI's scripts name, and nine more they use whose names aren't known (Unnamed 1 to 9).
- **The story's other character.** Teleport › To the other character, Partner › Bring the other character and Other character invincible, through VI_GET_SECONDARY_PLAYER_PED.
- **Teleport › To coordinates:** type `x y z` as Display › Coordinates shows them.
- **NPCs and Police:** Everyone flees, Attitude of everyone, Police, Gang and Military attitude (friendly, neutral, hostile), Freeze wanted level, Clear wanted level, Never busted, Wanted difficulty. Police ignore you, Everyone ignores you, Max wanted level and No random police moved to these pages.
- **Camera and HUD:** Crosshair (dot, cross, circle, cross and dot) with its color and size, Cinematic bars, No camera shake, Screen filter strength, Clear screen effects, Player monitor (health, vitals, stars, position, speed) and Performance monitor (the game's frames per second and memory).
- **Tools:** Game info, Export settings (to `vicex\settings-export.ini`), Log your state, and in dev mode Command console, which runs one line of the kind `vicex\actions.txt` takes.
- `settings.ini` is copied to `settings.ini.bak` once at each start.

## 0.1.0-preview.3 (unreleased)

- **Display › Coordinates and Teleport › Forward, Save location, Go to location.** The local player was found in build 1.0.2.1 ([docs/PORTING.md](docs/PORTING.md#the-player)): ViceX finds the pointer to it in the game's code at start, reads where the player stands, and moves the player's physics body with it. Coordinates was checked against the game's memory; Teleport isn't tried in the game yet.
- **World › Gravity.** The game's gravity (-9.8) is a value in its data that its code reads; ViceX finds it from that code, checks it holds -9.8, and sets it to half, a fifth or none. Not tried in the game yet.
- **The game's own code, on the game's thread.** ViceX turns the game's once-a-frame call of its cheat input into a call of its own and, when the menu asks, hands the game's deferred call (the one its own cheats go through) work of its own. That gives **Player › God mode, Never wanted, Wanted level, Heal and armor**, **World › Weather**, **Vehicles › Spawn vehicle** (any model in a `vehicles.txt` list the player supplies), the **Speedometer** while in a vehicle, and Teleport through the game's own teleport. How, and who found it first: [docs/PORTING.md](docs/PORTING.md#game-actions). The hook and the work were seen running in the game; each option still has to be tried.
- **Spawned vehicles are yours.** A vehicle from Spawn vehicle is no longer reported to the police as stolen: ViceX finds it once the game has made it and marks it as the player's ([docs/PORTING.md](docs/PORTING.md#game-actions)).
- **More options through the game's script natives**, shown in dev mode until each is tried in the game: Player › Never ragdoll, Invisible, Unlimited stamina, Fast run, Clean up, Unlimited breath, Super jump, Fly mode; Vehicles › Wash, Flip upright, Speed boost, Delete vehicle, Invincible vehicle, Bulletproof tires, Stay on bike; Weapons › Infinite ammo; World › Game speed, No traffic, No pedestrians, Clear area; Teleport › To waypoint, Last vehicle. Teleports move the vehicle when the player is in one.
- **A native that faults no longer stops the game.** Nearly every native's handler takes the same lock first (6,692 of 6,829 in 1.0.2.1) and a fault left it taken, so the game's other threads waited for it forever. ViceX now releases it after a fault, never calls that native again, and writes which native it was and where it faulted to `vicex.log` ([docs/PORTING.md](docs/PORTING.md#game-actions)).
- **Vehicles › Repair** goes through the game's health cheat, which repairs the vehicle the player is in (SET_VEHICLE_FIXED faulted inside the game). **Invincible vehicle** uses SET_ENTITY_CAN_BE_DAMAGED, **Clear area** the flags that clear people and vehicles (with 0 it cleared nothing).
- **Player › Super jump and Fly mode.** Super jump throws each jump the player starts high and a little forward (IS_PED_JUMPING, SET_ENTITY_VELOCITY). Fly mode holds the player, or their vehicle, in the air and moves it where the camera looks: W/S/A/D or the left stick, Space or X up, Ctrl or B down, Shift or A faster; once they stop flying they can't be hurt for ten seconds, for the fall.
- **Weapons.** GTA VI gives weapons as loadouts, named sets that replace what a character carries. **Weapons › Weapon set** gives one of twelve (the game's four cheat sets, SWAT, police officer, assault rifle, carbine, pump shotgun, tactical SMG, pistol, baseball bat), **Give all weapons** gives the heavy weapons cheat set with full ammunition, **Full ammo** fills every ammunition type and **Remove all ammo** empties them. How the game's scripts call them, and that they work, comes from modpapi/scripthook-vi ([docs/PORTING.md](docs/PORTING.md#game-actions)). Infinite ammo no longer needs dev mode.
- **Natives the game was seen running** (modpapi/scripthook-vi's `confirmed_in_game`) no longer need dev mode: Player › Invisible, Max wanted level; Vehicles › Speed boost; World › Clear area.
- **Teleport › To waypoint lands safely.** The player is held at the waypoint's own height (the map gives it) until the ground there loads, then set on it, and can't be hurt during the trip or a moment after.
- **Options only GTA VI has.** An adapter can now add options of its own to the menu's pages (`IGame::GameOptions`), saved like the others. GTA VI's, in dev mode until tried: Player › Police ignore you, Everyone ignores you, Bulletproof, Fireproof, Explosion-proof, No fall or crash damage, Melee-proof, Fast health regeneration, Max wanted level; Vehicles › Make it mine, Doors of your last vehicle, Max performance; Spawner › Spawn inside; World › No random police, Rain, Wind, Lightning, and Atmosphere (tropical storm, hurricane, heat wave, fog, drizzle).
- **Display › FPS counter** shows the game's own frame rate, the one darner puts in the window's title, instead of the menu's.
- **Watchpoints, for porting.** `vicex\watch.txt` sets the processor's watchpoints on the game's threads from inside the game, and `vicex\watch.log` gets the code, registers and stack of each hit ([docs/PORTING.md](docs/PORTING.md#watchpoints)).

## 0.1.0-preview.2 (unreleased)

The first options that change the game: the clock, tried in GTA VI build 1.0.2.1 through darner.

- **World › Time and Freeze time.** GTA VI's clock was found by reverse engineering build 1.0.2.1: ViceX finds it at start from three small functions of the game's code, changes the hour, and stops the clock with the same switch the game's scripts use. They show only when the clock is found, and do nothing until a story is loaded ([docs/PORTING.md](docs/PORTING.md#the-clock)).
- **Controller buttons kept from the game.** With darner's `DARNER_TRAINER=1` setting, the D-pad, A, B, LB and RB stop reaching the game while the menu is open, through the page darner shares with mod menus. Not tried in the game yet.
- **Waits for the game.** darner loads the mods before it starts the game, so ViceX now waits for the game to be loaded (up to two minutes) before it builds the menu.
- The probe and the clock share one way of reading and writing the game's memory, which skips memory darner guards.

## 0.1.0-preview.1 (unreleased)

The first version of ViceX for GTA VI on PC, as a mod for darner.

- **The menu, over the game.** Both styles (Obsidian and Hologram), settings, profiles, favorites, recent options, search and the help line, drawn in a see-through, click-through window over darner's game window. Tried in GTA VI build 1.0.2.1.
- **Keyboard and gamepad.** F5 (or the key chosen in Settings) opens the menu; the number pad works it without reaching the game. XInput gamepads open it with RB + D-pad right.
- **darner mod layout.** `vicex.dll` at the top of darner's mods folder starts `vicex\vicex_core.dll` through `ws_start` and `ws_stop`, the same layout as worldsmith. With `vicex\vicex.dev` present the loader reloads the core when a new build replaces it.
- **Game options hidden.** Player, vehicles, weapons, world, teleport and partner options stay hidden until each one is found in GTA VI and tried in story mode ([docs/PORTING.md](docs/PORTING.md)).
- **Porting probe.** With `vicex\probe.on` in the mods folder, F10 in the game records how its memory changes for three minutes, read-only, to find the game's clock; `tools/probe-clock.mjs` reads the recording ([docs/PORTING.md](docs/PORTING.md#the-probe)).
- **Download.** `npm run package` builds `ViceX-<version>-darner-mod.zip` with a README, terms and SHA-256 checksums, ready to unzip into darner's mods folder.
