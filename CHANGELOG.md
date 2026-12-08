# Changelog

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

- **A new window.** Home with a card for each host (installed and latest version, status, Launch), GTA Hub's latest releases and recent activity; a page for Darner and for LARP with the release notes, where the host is (found, or Locate…) and the install; Settings; Support (Fluxer, GTA Hub, logs, Copy diagnostics). Notifications, dialogs and short animations; Direct2D, redrawn only while something moves. Keys: F5 or Ctrl+R checks for updates, Ctrl+1–5 switches pages, Esc closes a dialog.
- **Copy diagnostics** puts what a bug report needs on the clipboard: the launcher's and each edition's version, the host's version (for example LarpCity's) and the end of each `vicex.log`, with your user folder hidden.
- **Check for updates.** Reads GTA Hub's public release lists (no account, no key, HTTPS only), for ViceX on both hosts and for the launcher. One check at a time; the result shows on each card and in the notifications. Optionally at every start. Betas only if you switch them on. When GTA Hub can't be reached, the last answer is shown, marked as such.
- **Nothing downloads without your yes.** Install and Update open a dialog with the version, the size and the notes first.
- **Safe installs.** Every download is checked against the release's `SHA256SUMS.txt` and the payload's edition and version; a cut download resumes; the new version is unpacked beside the old one and swapped in only when it's complete. Your settings, log and other files move across, the old version stays as the previous one, and **Restore previous** brings it back. An install whose `vicex.dll` is in use (the game running) isn't touched.
- **The launcher updates itself** the same way, restarts into the new version, and goes back to the old one if the new one doesn't start within 45 seconds.
- **Your older ViceX is kept.** On its first start the launcher finds the folder the single-exe ViceX unpacked to (`%USERPROFILE%\vicex`) and keeps it, settings included, as ViceX for the host it last ran in. Nothing is moved or deleted.
- Tried: checking the real GTA Hub, installing ViceX 1.0.3 for darner and 1.0.3-beta.2 for larp from it, and adopting a copy of a real 1.0.3-beta.4 folder; every install, update, restore, error and self-update case against a local stand-in for GTA Hub (`tests/launcher_integration.mjs`). Tried in the game: installed 1.1.0 for larp with the new window, pressed Launch with GTA VI running in LarpCity 1.2.5-rc.1, and ViceX loaded (menu, game functions, vehicles and translations). Not tried yet: darner with the new launcher, and the launcher's own update from GTA Hub (no launcher release existed to update to).

## 1.1.0 (2026-12-08)

The larp release. ViceX now runs on **larp** as well as darner, and this version gathers the four 1.0.3 betas with the fixes for what testers reported on them in the Fluxer community. Tried in the game through LarpCity 1.2.5-rc.1: the menu opens and works, and Add cash and Add bank money add money (vicex.log shows the balance going up). Back up your saves first: the options below marked "not tried in the game" can still go wrong.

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

- larp support is detected and wired, but **not tried in the game yet** — report what works on the Fluxer community.
- Everything else is the 1.0.3 build: single-file `ViceX.exe`, unpacked to `C:\Users\<you>\vicex\`.

## 1.0.3 (2026-12-10)

ViceX is now a single file. **ViceX.exe** carries the whole mod inside it: download it, run it, and it unpacks the mod to `C:\Users\<you>\vicex\` and injects it into GTA VI running inside darner by itself — no unzipping into `darner\mods`, no manual install. The mod itself is unchanged from 1.0.2.

- The launcher keeps your settings and log (`settings.ini`, `vicex.log`) untouched when it unpacks.
- If unpacking fails it says so and offers to try again.
- Antivirus note: an injector trips heuristic scanners — a VirusTotal flag on ViceX.exe is a known false positive; the file is clean.

## 1.0.2 (2026-12-10)

New: a build without the gym, outfits, bodyguards and vehicle liveries, and a menu that works with darner's new test build. The menu opens and works in the game; the options still go to the [Fluxer community](https://fluxer.gg/h3nLqh5s) to say which work — back up your saves first.

- **Body and clothes › Physique: your character's build without the gym.** Skinny, Slim, Average, Athletic, Toned, Muscular, Bodybuilder, Out of shape, Heavyset or Strongman, for Jason or Lucia, whoever you play. It sets the body's own muscle and weight shapes (arms, chest, back, belly, legs...) through the game's code, as the gym would, and leaves the others (breasts, hips, shoulders' width) as they are. It's kept with your settings and set again after each load, character switch or outfit change; Game's own makes ViceX stop changing it (load the save to see your gym build again). The shapes come from the zip's `vicex\body.txt`.
- **Body and clothes › outfits.** Random outfit, and the game's own outfits by name: Jason's (82), Lucia's (134) and Other outfits (137, made for anyone; not all fit). An outfit that isn't for the character you play says so. From the zip's `vicex\outfits.txt`.
- **NPCs › Bodyguard.** A security guard, a tactical team member, a gang member or a dirty cop appears in front of you, armed (Bodyguard weapon: assault rifle, pistol, shotgun or machine gun), can't be hurt, joins your group, follows you and fights whoever fights you; left far behind, they catch up. Up to six; **Dismiss bodyguards** sends them away.
- **Vehicles › Livery and Extras.** The paint design (1 to 10) of the vehicle you're in, when it has some, and its extras (roof, bars, spoiler...) one by one or all at once.
- **Fixed: Give all weapons gives the weapons again.** In 1.0.1 it gave none at all, and before that only guns. It now reads both of the game's weapon lists (knives, bats, golf clubs and the other melee and thrown weapons included, leaving out animals' attacks, vehicles' guns and bare hands) and gives them the way menyoo-dx12 does: a few on each frame, each through the inventory with its ammunition, and any the inventory refuses as part of a loadout. The first gun given is put in your hand, and vicex.log says how many the game took. Not tried in the game yet.
- **The menu's pages are grouped.** Body and clothes is inside Player, NPCs and Police inside World, Camera and HUD and ESP inside Display; Missions and Tools stay on the main menu.
- **Works with darner's new test build** (v2026.12.05.01-test): it reads the new window title and skips the new preload window, and the controller's menu buttons stay out of the game while the menu is open. That darner needs a build that loads `vicex.dll` from the mods folder (this one does); the previous darner works as before.
- 22 more of the game's functions (menyoo-dx12's findings for build 1.0.2.1), each checked by its first 32 bytes at start: an option whose functions don't check out stays hidden.
- The community moved from Discord to Fluxer: https://fluxer.gg/h3nLqh5s.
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
- **Translations anyone can fix or add.** The menu's texts are also in `vicex\lang` (one file per language, `English = translation`): ViceX reads them when it starts, so a fix shows without a new version, and a new file (from `template.txt`) adds a language to Settings › Language. Changes go to the public [ViceX-translations](https://git.gtahub.st/Draco/ViceX-translations) repository through pull requests, and each version ships the merged files.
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

- **One download, on [GTA Hub](https://gtahub.st/).** ViceX now comes as one zip, `ViceX-1.1.0-beta.zip`, with no installer and no setup exe: unzip it into darner's mods folder. The zip has `INSTALL - INSTALAR.txt` with the steps in English and Spanish; the README's install steps and the GitHub links are updated.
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
