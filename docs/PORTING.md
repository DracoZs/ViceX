# Porting the game options

The menu works in GTA VI through darner. The options that change the game don't yet: each `IGame` function behind them has to be found in the game first, and that's the work this page tracks.

## Where things stand (December 2026)

- `game_scarlett_master.exe` (build 1.0.2.1) has about 100 MB of code and no names: no symbols, no class names, no script command names.
- The command identifiers known from earlier RAGE games don't appear in the file. Since 0.1.0-preview.3 ViceX calls the game's script natives on its own thread anyway ([below](#game-actions)), the way the mandy project found, with the hashes of modpapi/scripthook-vi's native database. Most options go through them.
- A few things work on the game's own structures, found by reverse engineering: the clock ([below](#the-clock)), the player's position ([below](#the-player)) and gravity. worldsmith, the first GTA VI mod for darner, works that way with vehicles.
- An option goes into the menu as soon as it has code. Since 1.0.0-beta every option shows, tried in story mode or not, and testers say which work.

What can't be done yet, and why: [below](#not-possible-yet).

## How an option gets turned on

1. Find what the function needs in the game, with test builds that look for it while the game runs and write what they find to `vicex.log`.
2. Implement the function in `src/gta6/Gta6Game.cpp` (today each one is an empty inline function in `Gta6Game.h`). It must fail safely: when it can't find what it needs, it does nothing and returns `false` where the function returns a result.
3. Try every option that uses it in story mode, in a save you have a copy of.
4. Add the options' keys to `kPorted` in `src/gta6/Gta6Game.cpp`, plus the main menu row of their page (`Main menu/Player`, …) when it's the first option on that page. Keys are `Page/Label`, as in the tables below.

`IGame::Supports` hides everything else. A page with nothing left on it disappears from the menu by itself.

An option that needs something found in the game at run time, like the clock, goes in a set of its own (`kClock`) that `Supports` lets through only once it's found. That's why ViceX waits for darner to load the game before it builds the menu.

## The probe

`src/gta6/Probe.*` is step 1's test build, inside the normal one. It does nothing unless `vicex\probe.on` exists in darner's mods folder. With it:

1. Start the game and play story mode. A line at the top of the screen says when the probe is ready.
2. While playing (not paused, not in a menu or a cutscene), press <kbd>F10</kbd> (darner, larp and VODKA open their own settings with it too: close them again). The probe takes three looks at the game's writable data six seconds apart, keeps the places that changed the way a clock could, and records them for three minutes. Keep playing until the line says it's done.
3. The recording is in `vicex\probe\clock-<date>-<time>.bin`, and `vicex.log` lists the best guesses for the minutes, with the numbers next to them.
4. `node tools/probe-clock.mjs <mods>\vicex\probe` reads the newest recording: the minutes, the hour and seconds next to them, and values that rise at the pace of a clock (seconds of the day, a fraction of the day…).

The probe only reads. It never writes to the game's memory, and it skips memory darner guards. `tests/probe_test.cpp` runs it against a stand-in image with a fast clock.

The first recording missed the clock: it kept only the first 40,000 small numbers by address, and the clock sits near the end of the game's data. The clock was found in the game's code instead (next section).

## Watchpoints

Finding a value in memory is half the work: what an option needs is the code that writes it, and the structure it comes from. `src/gta6/Watch.*` answers that with the processor's own watchpoints, from inside the game, so no debugger has to attach. It does nothing unless `vicex\watch.txt` exists in darner's mods folder; ViceX looks for it once a second.

```
# Up to four watches. rva: in the game's image; abs: an address in memory.
rva 0x74DD820 write 8      # writes of 8 bytes at image + 0x74DD820
abs 0x900001230 access 4   # reads and writes of 4 bytes at that address
hits 10                    # hits to log for each watch, 1 to 50 (10 if left out)
```

The length is 1, 2, 4 or 8 bytes, and the address must be a multiple of it. Each hit goes to `vicex\watch.log`: the value now, the address of the instruction just after the one that wrote (also as an rva when it's in the image), the registers and the top of the stack. A watch turns itself off after its hits. Changing `watch.txt` while the game runs turns the old watches off and sets the new ones; deleting it turns them all off within a second.

How it works: a vectored exception handler catches the processor's single-step exceptions that come from debug registers 0 to 3, records the hit into a fixed buffer (no allocation, nothing that can wait inside the handler) and lets the game carry on. A thread of ViceX's own sets the debug registers on every thread of the game, suspending each one for a moment, sets them on new threads as they appear, and writes the hits to the log. Nothing is written to the game's memory.

With `vicex\vicex.dev` present as well, new builds of ViceX load without restarting the game ([README](../README.md#building)), so a session of watches needs one restart at most. `tests/watch_test.cpp` runs the watcher on the test's own process: a thread writing two variables, a watch on each, `watch.txt` changed while it runs, and the writes still going after the watcher is gone.

## The clock

Found by reading the code of build 1.0.2.1. The format strings of the phone's clock (`"%d:%02d %s"`) lead to a function that formats minutes of the day, but its callers get those minutes from the interface, so the way in was code doing `hour * 60 + minute`. Five places multiply the same number by 60 and add the one after it, and one more multiplies it by 3600 and adds the next two: hour, minute, second.

What the game has (offsets in the image of 1.0.2.1):

| What | Where | Notes |
|---|---|---|
| The clock | `+0xAB5CDC0` | a date, then the time of day 16 bytes in |
| Time of day | `+0xAB5CDD0` | hour, minute, second, millisecond: 32-bit numbers |
| Clock update | `+0x15120B0` | every frame: adds a minute for each game minute of real time gone by, then works out the seconds and writes hour, minute and second back |
| Minute length | `+0x7F028E4` | real milliseconds a game minute lasts, divided by a speed (`+0x7F028E0`, 1.0); set to 5000 when a story starts, 0 before |
| Pause | `+0x92E0031` | a byte: while it (or `+0x8004560`) isn't 0, the update leaves the clock alone. Set and read by small functions of their own, as a script command would be: the scripts' `PAUSE_CLOCK` |
| Set the time | `+0x1AB9B20` | the game's own: checks the hour and minute, sets them, starts the minute afresh |
| Story start | `+0x30136E0` | 12:00 on 1 January 1970, minute length 5000, speed 1, pause off |

`GameClock` doesn't keep these offsets. It reads them out of three small functions, the way the game's own code reaches them, so a build where they move still works: minutes of the day (`imul eax,[hour],60 / add eax,[minute] / ret`), the pause check (`mov al,[pause] / or al,[other] / and al,1 / ret`, then a function that takes the clock's address) and the minute length. It looks where 1.0.2.1 has them first, then in all of the game's code; both give the same answer on 1.0.2.1, and a function found twice pointing at different places counts as not found.

- **Time** writes the hour and minute. The update reads them each frame, so the clock carries on from there. A write that lands between the game's read and its write is lost, so `Gta6Game` looks again for half a second.
- **Freeze time** sets the pause byte, and puts it back if the game clears it (a story starting, a mission). Turned off, the byte goes back to what it was.
- Before a story is loaded, the minute length is 0 and the clock is about to be reset: Time does nothing and says so in `vicex.log`.

`tests/clock_test.cpp` checks the search on bytes and runs it against a stand-in image whose clock runs fast.

## The player

Found with the watchpoints (above), from a copy of the player's position in the image's data that the game refreshes when the player has moved 2 m. Its writer reads the position from the local player's object, through a global the game's code reads in more than 1,600 places.

| What | Where (1.0.2.1) | Notes |
|---|---|---|
| Pointer to the player's object | `+0xAB56E38` | `GamePlayer` reads it out of the code that copies the position (`+0x1B62DBB`: `mov rsi,[player] / test rsi,rsi / je / vmovaps xmm0,[rsi+70h]`), first there, then anywhere in the game's code |
| The object's matrix | object `+0x40` | right, forward and up rows, then the position at `+0x70` |
| Positions | 16 bytes | local x, y, z, then the 32 m cell as two 16-bit numbers: world = local + 32 × cell (`+0x4DC3790` decodes them) |
| Component | object `+0x38` | its matrix at `+0x50`, position `+0x80`; points back to the object at `+0x48`. The game copies its matrix into the object every frame (`+0x11D0A0`) |
| Physics body | component `+0x20` | matrix at `+0x90`, position `+0xC0` at the feet; points back to the component at `+8`. The game copies it into the component every frame (`+0x53E8D30`). It can change: a new body after an arrest, for example |
| Script handle | object `+0x9C` | resolves through the game's handle table (`+0x4DD7540`) |

- **Coordinates** reads the object's position.
- **Teleport** moves the physics body, the component and the object by the same distance, each in its own cell, and only when the three point back at each other. Not tried in the game yet: the physics engine may keep a copy of its own.

`tests/player_test.cpp` checks the cells, the search on bytes, and moving a stand-in player.

## Game actions

`src/gta6/GameActions.*` runs ViceX's work on the game's own thread, where the game runs its own cheats. The way in was found and documented by the **mandy** project (Leonida's `game_actions`, `natives` and `docs/mod-menu.md`, GPL-3.0), which credits **kylepelham/El1xr** for the natives' call context and the form of a model's key; the native hashes are those of **modpapi/scripthook-vi**'s native database (CC BY 4.0). ViceX's code is its own; the facts it uses are theirs:

- **The hook.** An update step calls the cheat input function once a frame (`48 83 EC 28 E8 07 00 00 00 B0 01 ...`). ViceX points that `call` at a small stub near the game's code, which calls ViceX, which calls the cheat input as before. When the menu has asked for something, ViceX hands the game's deferred call (queue 4, a closure of four words: argument, function, copy, drop) a function of its own, as the game does for a typed cheat. The stub is never freed and its pointers are cleared when ViceX stops, so a late call does nothing of ViceX's.
- **The places**, each found by a short pattern exactly once: the cheat dispatcher and its table of 16 handlers (2 is health, which also repairs the player's vehicle; 7 to 15 spawn vehicles through one function that takes a model's key), the player's ped, the wanted level setter `(ped, level, lower, 1, 1)` and the lookup of a ped's wanted state, the weather force and clear functions and the table of weather types (0x38 bytes each, the joaat of the name first), and the global of the vehicle the player is in.
- **Natives.** Each handler starts by checking its argument count (`cmp dword [rcx+10h], 0`) and, on a negative one, stores its own 64-bit hash: ViceX reads that hash from every handler (6,805 in 1.0.2.1) and calls a native by it with a call context of argument slots, result slots and the count. Used: PLAYER_PED_ID, SET_ENTITY_INVINCIBLE, SET_ENTITY_COORDS, CLEAR_PLAYER_WANTED_LEVEL.
- **Spawned vehicles are the player's.** The game's vehicle spawn leaves the new vehicle as one the police count as stolen. Over the next seconds ViceX looks for it (the vehicle the player is in, or the nearest one with GET_CLOSEST_VEHICLE, flags 70, whose GET_ENTITY_MODEL is the key spawned) and calls SET_VEHICLE_IS_STOLEN (0), SET_VEHICLE_HAS_BEEN_OWNED_BY_PLAYER (1), SET_VEHICLE_INFLUENCES_WANTED_LEVEL (0) and CANCEL_ALL_POLICE_REPORTS on it.
- **Options through natives.** `Gta6Game` asks for a native once (`GameActions::Call`) or keeps it up every few frames while the trainer asks for the option (`Hold`), and undoes it when the trainer stops asking. Arguments are numbers, floats as their bits, or references the game's thread looks up: the player (PLAYER_PED_ID), the vehicle they're in, their last vehicle, the last one ViceX spawned, the player's position, the vehicle reference's address, and 32 bytes a native may write. Options that haven't been tried in the game show too, so testers can try them, but **a native called with arguments it doesn't take can stop the game for good, even though ViceX catches the fault** (in 1.0.2.1, GET_CLOSEST_VEHICLE with flags 0 did). Try natives with guessed arguments on a game you can restart.
- **A fault inside a native.** A handler takes the natives' lock (a recursive lock: the owner's thread id in the high half of its first word, all ones when free, and a count at +0x10) before its command and releases it after (`48 8B 01 FF 49 10 75 ?? 49 B8 00 00 00 00 FF FF FF FF ...`). A fault in between, caught by ViceX, left it taken, and the game froze waiting for it (SET_VEHICLE_FIXED did that in 1.0.2.1). ViceX finds the lock most handlers take at start (the `lea` a `call` follows in a handler's first bytes) and, after a fault inside a native, calls the game's release until the lock is back to how it was before the call, but only when the lock is its own thread's (the game keeps the owner's Windows thread id: darner's hooks call `GetCurrentThreadId`); a lock another live thread of the game holds is left alone, since the native may have faulted before taking it; that native isn't called again until the game restarts, and `vicex.log` gets its hash, where it faulted and the address it touched.
- **To waypoint.** IS_WAYPOINT_ACTIVE and _GET_WAYPOINT_COORDS give the place, height included; ViceX holds the player (or their vehicle) just above it with FREEZE_ENTITY_POSITION, unhurt, until GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD finds the ground there, then sets them on it.
- **Super jump and Fly mode.** Super jump: while a ped jumps the game sets its speed again each update, so a push (APPLY_FORCE, type 1) lasts one update and the rise is the push less about 10 m/s for each second in the air. ViceX measures the rise and corrects the push each update until the height asked for (`JumpFlight.h`). Fly mode: FREEZE_ENTITY_POSITION, then SET_ENTITY_COORDS each update along GET_GAMEPLAY_CAM_ROT (order 2: pitch, roll, heading, in radians), from a position ViceX keeps itself so the entity doesn't drift.
- **Weapons.** Giving one weapon goes through a native that returns a task, which can't be called outside a script; what works is _GIVE_WEAPON_COLLECTION_TO_PED, called as the game's scripts call it: (ped, joaat of a loadout's name, joaat("LoadOut")). Its handler passes the ped and the two hashes straight to the game's function. A loadout replaces what the ped carries, and the weapons arrive a few seconds after the call. SET_PED_AMMO_BY_TYPE (ped, joaat of the ammunition type, amount, 0) raises one type up to what the ped can carry, and _REMOVE_ALL_PED_AMMO empties them all. All of this, the loadout and ammunition names included, comes from **modpapi/scripthook-vi** (its trainer's notes, checked in the game, and its names table, CC BY 4.0); ViceX's code is its own. The four `LOADOUT_CHEAT_*` sets are names whose hash the game uses, not yet seen giving weapons.
- **A model's key** is the low half of MurmurHash3 x64 128 (seed 0) of its lower-cased name. Model names come from the game's data, so they aren't in this repository: Spawn vehicle reads `vicex\vehicles.txt`, or worldsmith's `vehicles.txt` in the mods folder.
- **The story's other character.** VI_GET_SECONDARY_PLAYER_PED (no arguments) gives the ped of the character the player isn't playing, as the game's scripts use it next to PLAYER_PED_ID; modpapi/scripthook-vi's database notes it parked far away, at (4000, 4000, 2500), while the game doesn't need it. Teleport › To the other character and Partner › Bring the other character refuse while it's that high.
- **The clock's speed.** World › Clock speed writes the length of the game's minute in milliseconds, which sits in the clock found [below](#the-clock), and puts back the game's own when ViceX stops.

**Angles are in radians** in every native tried (measured on 2026-12-31: headings go from 0 to 2π, 0 is +y and they grow to the left; SET_ENTITY_HEADING ignores 90). `Angles.h` has the arithmetic; ViceX shows and writes degrees.

## People and vehicles nearby

**Since 1.1.0-beta ViceX doesn't use these natives**: in build 1.0.2.1 they fault, which left the ESP empty and the NPCs options doing nothing. It walks the game's entity pools instead ([below](#the-games-own-functions)): every used slot of the people or vehicle pool within the range, nearest first, each turned into a script reference for the natives that act on it. What follows is how the natives were read before.

GET_PED_NEARBY_PEDS (ped, a slot, a ped to skip: -1) and GET_PED_NEARBY_VEHICLES (ped, a slot) don't fill an array the caller passes, as in earlier games: they write the address of a script array of the game's into the slot. In build 1.0.2.1 that array keeps its count at +8, its capacity at +0xC, the size of one element at +0x10 and its elements from +0x28, each a 16-byte reference (the game's array append). ViceX reads it with its guarded reads, writes its header to `vicex.log` once, leaves out the player, and keeps the ones within the range asked for (GET_ENTITY_COORDS). The NPCs page, the ESP and the forcefield are built on it; actions on people and vehicles leave out the player's vehicle and the other character.

- **ESP.** Every second update ViceX puts each one's top and bottom on the screen (GET_SCREEN_COORD_FROM_WORLD_COORD), and reads its health and most health, its relationship group (police: `cop`), whether it fights the player (IS_PED_IN_COMBAT), whether it's dead, and a vehicle's model. The boxes, bars and names are ViceX's own drawing, over the game.
- **Forcefield.** Every third update, SET_ENTITY_VELOCITY away from the player for each one within the radius.
- **Attitudes and Riot mode.** SET_RELATIONSHIP_BETWEEN_GROUPS (1 respect, 3 neutral, 5 hate) between the player's group and the police's, the criminals', the military's and the others the game's scripts use. ViceX sends a dozen a frame, since the game's thread takes 32 requests at a time.

## Shots

ViceX works out where a shot lands itself. A shot is IS_PED_SHOOTING, which stayed 0 in LarpMoreBetter 0.8.1 while a pistol fired, or the time the weapon in hand keeps of its last shot (CWeapon+0x310) moving on (`ShotClock.h`; once that time has moved, only it counts for that weapon). Letting go of a GROUP_THROWN weapon isn't one. At each one it draws a line of 1000 m from GET_GAMEPLAY_CAM_COORD along GET_GAMEPLAY_CAM_ROT (order 2: pitch p and heading h, in radians, give the direction (-sin h · cos p, cos h · cos p, sin p)) and tests it against the world with START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE (from, to, flags all ones, the player to leave out, 7) and GET_SHAPE_TEST_RESULT. The point it hands back is used only once it checks out as lying on that line (`PointOnRay`), since how the native writes its vector isn't certain; the first time it doesn't, `vicex.log` gets its bytes. Explosive ammo calls ADD_EXPLOSION there with the type chosen and a little camera shake, Fire ammo with the fire type and none, and Teleport gun moves the player, or their vehicle, half a metre above it; one effect every few updates, however fast the weapon fires.

## The game's own functions

Some of what the community asked for has no native that works in build 1.0.2.1: the weapon natives do nothing, the nearby natives fault, and there's none for the neons, the grip, the fuel or the stats. The game's own functions do it. Where they are in 1.0.2.1 comes from the findings menyoo-dx12 documented (its table of offsets, with what each takes); ViceX uses them as facts, checks each one's first code bytes against the game at start (`direct::Functions::Check`, `src/gta6/GameDirect.*`), and calls them from code of its own (`src/gta6/GameActionsDirect.cpp`) on the game's thread, each call inside a guard: a fault disables that function until the game restarts and is written to `vicex.log`. An option shows only when what it needs checked out (`Gta6Game::Have`). `vicex.log` says at start how many matched and which didn't.

Offsets are from the start of the game's image (`game_scarlett_master.exe` 1.0.2.1); none of this has been tried in the game by ViceX yet.

- **Entities and their references.** An entity keeps its model info at +0x20, its id at +0x9C (low 17 bits an index, all ones for none) and its position at +0x70: three floats and a word of two signed 16-bit cell numbers, each cell 32 m (as the player's, [above](#the-player)). `+0x2A6520(entity, u64 out[2], 2)` gives its script reference, the same two words ViceX's natives take.
- **Entity pools.** Pointers to the people, vehicle and object pools at `+0xABB6918`, `+0xABBE8C8` and `+0xABBE2E8`. A pool keeps its storage at +0, the size of a slot at +8, how many slots at +0xC, a word of flags per slot at [+0x28] and a mask at +0x30: a slot is used when its flag has all the mask's bits (or, with no mask, isn't 0).
- **The camera.** Its right, forward and up axes are float[4] each at `+0xA02CF40`, its position packed at +0x30 of them, its vertical field of view in degrees at `+0xA02CF90`. The ESP puts a point on screen with them: x = 0.5 + (d·right) / (depth · tan(fov/2) · aspect) / 2, y = 0.5 − (d·up) / (depth · tan(fov/2)) / 2, d the point less the camera's position and depth d·forward.
- **The model table.** The map from a model's key to its index is split into buckets of 0x58 bytes from `+0x76D5CD0` (how many keys at +0xC, the keys at +0x10, the indices at +0x20); the array of model infos at `+0x76D5C98`, `+0x76D5CA0` apart. A model info whose byte at +0x99 has 5 in its low three bits is a vehicle, and its vehicle type is the byte at +0x1DC: 0 car, 1 plane, 2 quad, 5 helicopter, 6 blimp, 7 motorbike, 8 bicycle, 9 to 11 boats, 12 to 14 trains. The spawner groups by it.
- **Weapons.** `+0x50AB0D0(id)` gives a ped's inventory (weapons at +0x190). `+0x2EE4C60` adds a weapon from a description of 0x90 bytes and `+0x2EE4FF0(inventory+0x190, &transaction, weapon, amount, reason)` its ammunition; `+0x4AA54E0(ped)` removes every weapon and `+0x2ED7180` a category of them; `+0x19B0140` gives one of the game's loadouts by its hash (reason 0x066532DD). The weapons carried: `+0x51CADA0(id)` gives the weapon manager, `+0x50975B0(manager+0x1410, 0)` the weapon in hand; `+0xDFA360(weapon, count, -1)` fills its clip (its most at +0x11A0). Infinite ammunition and clip: `+0x1DB4130` and `+0x2EE5150` on the inventory, `+0x1018080` on a weapon; no reload is bit 11 at +0x15D4 of the ammunition component (`+0x4EDB7B0(id)`). The player's damage: `+0x282F270(ped)` gives the damage component, its multipliers at +0xCB8 and +0xCB4 (ViceX keeps them between 0.1 and 100; One-hit kill is 100).
- **Explosions.** `+0x2518FE0(args, 0, 0)` with an argument block of 0x160 bytes whose part at +0x90 is made by `+0x1C58180`; without them, ADD_EXPLOSION as before.
- **Wanted level and bounty.** `+0x2367480(ped, level, 1, 1, 1)` sets the wanted level (6 once the most, at `+0xA0206CC`, is 6); `+0x2AF50A0()` clears the bounty; the network player (`+0xE4F330(id, 0, 0)`) keeps a floor at +0xB224 and the wanted component (`+0xD01E10(id)`) the level at +0x5F2C. No witnesses sets ped flag 380 on the player and 113 (can't witness) on the people within 85 m; a ped's flags are kept twice, in two bit tables at +0x10 and +0x9C of `+0x4EF6280(id)`.
- **Vehicles.** Fuel: `+0x50572A0(id)` gives the fuel component, its tanks counted at +0xC4 and listed at +0xC8; `+0x3D31940(count, tanks, 1.0)` fills them and `+0x4AA5B50(ref, rate)` sets how fast fuel goes. Neons: the engine component (`+0x4DB7A10(id)`) keeps their state at +0x278, `+0xFB00B0` applies it, and `+0x4AA19C0(ref, r, g, b)` sets their color (cars, quads and motorbikes only). Drift: `+0x4AA4A00(ref, on)` reduces the grip.
- **Vision.** `+0x3C248E0(on)` night vision, `+0x3C236B0(on)` thermal.
- **The criminal profile.** The stats interface is at [`+0xA922F98`], its map at +8: groups of 16 entries (0x190 bytes: 16 control bytes, then entries of 0x18 bytes, three hashes, base, permutation and prefix, then the stat at +0x10). A stat's name is at +0xA8 of its type and its base type at +0xD8 (2 a float). `+0x12D0610` says whether a stat id is valid, `+0xCA3610` and `+0xAFF980` read it, `+0x332F990` and `+0x332F9D0` set it. ViceX lists the stats named Criminal, CrimeCountLifetime, HeatCleared, TimeInWantedLevel, EvadedWantedLevel, ReachedWantedLevel, Busted, Kills, Stolen, RobbedTills, RobbedSafes, Holdups and HonorCurrent, and those whose name has a word about crime in it (wanted, bounty, heat, busted, robbed...), 256 at most.
- **Spawned vehicles on the ground.** Not from menyoo-dx12: the game's own spawn leaves the vehicle 2 m up. ViceX moves it to 5.8 m in front of the player (GET_OFFSET_IN_WORLD_COORDS), at the ground's height there (GET_GROUND_Z_AND_NORMAL) plus 0.6 m, turned the player's way, then SET_VEHICLE_ON_GROUND_PROPERLY, unfreezes it and gives it a small push down.

## From worldsmith

worldsmith, the first GTA VI mod for darner (its author lets anyone use and change it), gives cash, paints vehicles, takes trackers off them and makes a car the player's active car by calling the game's own code. These are facts read from its DLL and checked against `game_scarlett_master.exe` 1.0.2.1; ViceX's code for them is its own. Each function is checked by its first code bytes at start, and its option stays off if they differ. All four are in dev mode until tried.

- **The inventory.** The player's ped keeps its id (low 17 bits an index, all ones for none) at +0x9C. `+0x50AB0D0(id)` gives the character's inventory owner.
- **Add cash.** The story wallet is at +0x198 of the inventory owner. `+0x11FC930(wallet, &done, 0x7C407083, amount, 0xBC9403C8, &flag)` adds to it; `done` starts as the "no transaction" value at `+0xAB3CD80` and changes when the game took it.
- **Paint.** A vehicle's body is at +0x28 of it; `+0x4F56F90(body)` gives its paint, which keeps the primary colour as three floats from 0 to 1 at +0x124 and the secondary at +0x134. Rainbow paint changes them a few times a second.
- **Remove tracker.** `+0x4E68150(vehicle id)` gives the vehicle's item container: a count at +0x304 (at most 0x200) and the items' pointers at +0x308; an item's key is at +0x20 and its handle at +0xC of the object at +0x10. `+0x4691A0(container, handle)` removes one, then `+0x82C970(container+0x10, vehicle, 0xB, container+0x60)` tells the game. The trackers' keys are the ones the game's own removal takes (`0xBAF45734DD937C4E(vehicle, item)`, as Pay 'n' Spray's script calls it), which ViceX uses first. A vehicle the game has just made has no list yet and that removal faults on it, so ViceX waits for a list that has stopped growing, takes the trackers off, and reads the list again before it says so (`TrackerWork.h`).
- **Make it mine.** The inventory's items are in a table at [owner+0x10]: groups of 16 at +0x68 (how many groups at +0x60), 0x190 bytes each, 16 control bytes (high bit: empty) and then 16 entries of 0x18 bytes, the item's pointer 0x10 into each. An item's key is the 16 bytes at +0x20, its parent at +0x30, its type at +8 of the object at +0x38, its slot at +0x40, and a car record keeps 0x38 bytes of data at +0x50 (the character at +8 of them, the car's id at +0xC, the game's record at +0x18) and whether it's active at +0x44. Types and slots are joaat hashes of names: the character's personal storage (0x9D966C16), `garage_<n>`, `slotid_vehicle_<n>` (0 to 39) and `vehiclespec_<model>_base_spec_item`.
  - An item is made in a transaction: `+0x2EC2410(owner, 0xBC9403C8, 0, 0)` begins it, `+0x2EBA520(request, type, 1, &parent key, slot, 0, 0xBC9403C8, &out, 0, 1)` fills a request of 0x240 bytes, `+0x15A4F20(transaction, request, 0)` adds it, `+0xBFE920(request)` ends the request and `+0xDAABA0(owner, &0, &transaction)` commits. The item shows up in the table within a few tenths of a second. Dropping one is the same with reason 0x3B8F078A and `+0x1D82990(transaction, op, 0)`, the op of 0x40 bytes holding the reason at +0x10, the item's key at +0x18, the item's word at +0x18 at +0x28 and its type at +0x30.
  - The car's record: the character is VI_GET_PLAYER_CHARACTER_HASH (Jason 0x072B3FF4, Lucia 0xD058819F). A car carries its id in the decorator 0x45EEBD7D (set if it has none); native 0xB06B500DCD937238(vehicle, true) gives the game's record of it. The new record goes in the slot of the character's old active car, or else slot 1 (Jason) or 2 (Lucia), or the first free one. The old active car's record is dropped (its parts first) and made again, with its parts and data, at the first free spot of a garage (spot 0 of a garage for one, 1 to n-1 of the others), parked; its copy in the street, found by the decorator, is deleted. Then DECOR_SET_BOOL(vehicle, 0x05C88851, true), and for the character (0x0D37D8C8 Jason, 0xD283E361 Lucia) natives 0x65F45909812A5248(character, vehicle), 0xC663AE0D5D968A80(character, 9, then 7, then 8) and 0x480014E54CD33903(character, true).
  - **This changes the save.** If something fails after the old record is dropped, that car is gone from it: back up the save before trying it.
- **The criminal profile's level** is the story character's temperament, one float per character, through unnamed script natives that take the joaat of the name (jason 0x257E5BAC, lucia 0x2FE5AF54): 0xDBC5FD94E329B1B7 reads the value and 0x4FA3A918D3A62600 writes it; 0x6FD083FFCF8D1155 gives the level (2 Psychopath, 4 Violent, 5 Hardened, 7 Professional, 6 no record); 0x8E7E5529D775CC9F reads and 0xB99BA0E3611EFFBB writes the condition (0 none, 1 or 2 cracked: Psychopath, 3 Irredeemable), which overrides the level. Bands measured in the game: up to -71 Psychopath, to -41 Violent, to -11 Hardened, above that Professional; the value isn't clamped. Criminal profile › Level writes condition 0 and then the band's center (+4, -26, -56, -86; Irredeemable: -86 and condition 3), above -90, where the story cracks the character. The game moves it on crimes (0x4049F64BD9922282 adds to it) and drifts it back, so Keep level writes it again every 0.5 s when it's off its band. `gta6/Temperament.h` has the numbers.
- **Relationship, missions, sea level and more** (menyoo-dx12's RVA table for 1.0.2.1, `GameDirect.h`): the relationship manager is a pointer at `+0xA94B7A8` (broken off: byte +0x190, held: byte +0x191); its tier and score are set with `+0x2853590(tier)` and `+0x2851BD0(score, 0)`, the score in the middle of its tier from the thresholds `+0x2851CE0(hash)` gives (`gta6/Relationship.h`). Mission stages: `+0x1B96760(manager at +0x74FC240, channel 0x01C46AD2, {0xB841988C, 0, event, 0, 0, 0})` with the events 0xB0D1F534 (skip stage), 0x1BA4EF77 (restart stage), 0x686063B4 (restart mission) and 0xC9738CD6 (quit); `+0x289E1E0()` is the mission running (0 none). The sea: the water manager at `+0x92DB3B0` (loaded: byte +0x130) has its quads at +0 (u16 count at +8, 0x2C bytes each, height at +0x18) and a culling grid of 60 x 68 cells of 12 bytes at +0x138; ViceX moves both from their heights as first read and clears byte +0xC150 so they're sent again.
- **Natives in a script thread.** worldsmith runs its natives inside one of the game's script threads: it puts a jump at the start of PLAYER_PED_ID's handler (`push rsi; push rdi; push rbx; sub rsp,30h`), which the game's scripts call all the time, to a stub of its own that runs what it has queued and then those seven bytes. ViceX does the same, through a slot it clears when it stops, and the handler's bytes go back when it stops. Its work runs in one place at a time: the update's or a script thread's.
- **Spawn person.** Neither worldsmith build on hand makes people (their spawn makes props and vehicles). NPCs › Spawn person and Bodyguards call VI_CREATE_PED_ASYNC from a script thread of the game (the hook on PLAYER_PED_ID's handler), the way ViceHook does (`docs/SPAWNING.md` and `src/spawn.cpp` of github.com/ACDevkit/vicehook, MIT): fourteen cells as the game's own calls fill them (`direct::PedTaskCells`), the last one the token of the person task's type in the calling script's program (`direct::TaskToken`: the program's type ranges at +0x144/+0x148, records of 136 bytes with the type at +0x10). The task the native hands back is held at once (`Fn::TaskPin`, game+0x381A110), polled each time that same script thread comes by (its status byte at +0x12 is 5 when done, an error object at +0x20, the new person's reference at +0x28; `direct::ReadTask`, through the task's strong slot, `direct::StrongObject`), and let go (`Fn::TaskUnpin`, game+0x205D410) only once done: letting a running task go breaks the game's heap. The game's TLS slot is found once (the block whose script context at +0x1478 gives a program with type ranges; slot 18 under larp 1.3.1). The new person comes out invisible, so ViceX shows them (SET_ENTITY_VISIBLE) and keeps them (SET_ENTITY_AS_MISSION_ENTITY) from that script thread. **Tried 2026-12-12 on larp 1.3.1:** the game made a person and a bodyguard, found by the task's reference 3 m in front of the player, and the game didn't close; but they were invisible, and SET_ENTITY_AS_MISSION_ENTITY faulted when called outside a script thread. Showing them from the script thread isn't tried in the game yet. The command console and actions.txt still never call VI_CREATE_PED_ASYNC (`NeverCalled`).

## Not possible yet

Each of these needs a native that modpapi/scripthook-vi's database doesn't have for build 1.0.2.1, or something the game's data holds that ViceX doesn't know yet. Spawn person and Bodyguards are no longer here: they go through VI_CREATE_PED_ASYNC as a held task ([above](#from-worldsmith)).

| Options | Why not |
|---|---|
| `Display/Hide game HUD` | No native that hides the HUD or the radar is known. |
| `Player/Explosive melee` | No SET_EXPLOSIVE_MELEE_THIS_FRAME. |
| `Vehicles/License plate` | No native or function that sets the plate's text is known. |
| `Player/Fast swim` | No swim speed native. |
| `Partner/Call partner`, `World/Spawn animal` | They wait for NPCs › Spawn person to be seen working; the models are the game's data. |
| ESP skeleton | GET_PED_BONE_COORDS is there, but GTA VI's bone numbers aren't known. |
| Free camera | CREATE_CAMERA is there, but the camera types it takes aren't known, and guessing can freeze the game. |

## The plan

★ marks the first batch: the options players reach for first. The rest follows in updates.

The last column holds the names of the RAGE script commands that did the same job in earlier games. GTA VI doesn't expose them, but they describe what to look for: for example, `SET_CLOCK_TIME` means the game keeps the time of day as hours and minutes somewhere it can be changed.

### Screen and input

| `IGame` function | Options | Status | What to look for |
|---|---|---|---|
| `AspectRatio`, `DrawBox`, `DrawLabel`, `MeasureLabel`, `DrawIcon`, `DrawHeaderImage` | the whole menu | **Done**: drawn by ViceX's own window over the game | |
| `RequestText` | `Main menu/Search` | **Done**: ViceX's own text box | |
| (gamepad) | | **Done**: Xbox controllers with XInput, PS4 and PS5 ones from the device (`Pads`, `SonyPad.h`) | |
| `BlockGameInputThisFrame` | (none: keeps menu keys from the game) | **Controller, with darner's `DARNER_TRAINER=1`**: darner holds the D-pad, A, B, LB and RB while ViceX says on darner's shared page that the menu is open (`DarnerPadHold`; without a page, ViceX holds them where the host reads them: `XInputPadHold`, `SdlPadHold`, `HidPadHold`); not tried in the game yet. Keys: use the number pad | `DISABLE_CONTROL_ACTION` |
| `HideHudThisFrame` ★ | `Display/Hide game HUD` | | `HIDE_HUD_AND_RADAR_THIS_FRAME` |

### Player

| `IGame` function | Options | What to look for |
|---|---|---|
| `SetPlayerInvincible` ★ | `Player/God mode` | `SET_PLAYER_INVINCIBLE` |
| `ClearWantedLevel` ★, `SetWantedLevel` ★ | `Player/Never wanted`, `Player/Wanted level` | `SET_PLAYER_WANTED_LEVEL`, `SET_PLAYER_WANTED_LEVEL_NOW` |
| `WantedLevel` ★ | `Settings/Chase colors when wanted` | `GET_PLAYER_WANTED_LEVEL` |
| `HealPlayer` ★ | `Player/Heal and armor` | `SET_ENTITY_HEALTH`, `GET_ENTITY_MAX_HEALTH`, `SET_PED_ARMOUR` |
| `SetNeverRagdoll` | `Player/Never ragdoll` | `SET_PED_CAN_RAGDOLL` |
| `RestoreStaminaThisFrame` | `Player/Unlimited stamina` | `RESTORE_PLAYER_STAMINA` |
| `SuperJumpThisFrame` | `Player/Super jump` | `SET_SUPER_JUMP_THIS_FRAME` |
| `SetFastRun` | `Player/Fast run` | `SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER` |
| `SetFastSwim` | `Player/Fast swim` | `SET_SWIM_MULTIPLIER_FOR_PLAYER` |
| `ExplosiveMeleeThisFrame` | `Player/Explosive melee` | `SET_EXPLOSIVE_MELEE_THIS_FRAME` |
| `SetInvisible` | `Player/Invisible` | `SET_ENTITY_VISIBLE` |
| `CleanPlayer` | `Player/Clean up` | `CLEAR_PED_BLOOD_DAMAGE`, `RESET_PED_VISIBLE_DAMAGE`, `CLEAR_PED_WETNESS` |
| `SetUnlimitedBreath` | `Player/Unlimited breath` | `SET_PED_MAX_TIME_UNDERWATER`, `SET_PED_DIES_IN_WATER` |
| `FlyThisFrame`, `StopFlying` | `Player/Fly mode` | `GET_GAMEPLAY_CAM_ROT`, `SET_ENTITY_VELOCITY`, `SET_ENTITY_COLLISION`, `FREEZE_ENTITY_POSITION` |
| `AddCash` | `Player/Add cash` | `STAT_GET_INT`, `STAT_SET_INT` (the story wallet) |

### Partner

| `IGame` function | Options | What to look for |
|---|---|---|
| `PartnerLooks`, `SpawnPartner`, `HasPartner` | `Partner/Call partner` | `CREATE_PED`, `SET_PED_AS_GROUP_MEMBER`, `SET_PED_COMBAT_ATTRIBUTES`, `GIVE_WEAPON_TO_PED`; a list of GTA VI character models |
| `SetPartnerInvincible` | `Partner/Partner invincible` | `SET_ENTITY_INVINCIBLE` |
| `DismissPartner` | `Partner/Dismiss partner` | `DELETE_PED` |

### Vehicles

| `IGame` function | Options | What to look for |
|---|---|---|
| `VehicleCatalog` ★, `SpawnVehicle` ★ | `Vehicles/Spawn vehicle` and the spawner's `Spawner/<category>` rows | `REQUEST_MODEL`, `HAS_MODEL_LOADED`, `CREATE_VEHICLE`, `SET_PED_INTO_VEHICLE`; a list of GTA VI vehicle models (64-bit model hashes) |
| `RepairVehicle` ★ | `Vehicles/Repair` | `SET_VEHICLE_FIXED`, `SET_VEHICLE_DEFORMATION_FIXED` |
| `SetVehicleInvincible` ★ | `Vehicles/Invincible vehicle` | `SET_ENTITY_INVINCIBLE` |
| `VehicleSpeed` ★ | `Display/Speedometer`, `Display/Speed units` | `GET_ENTITY_SPEED` |
| `FlipVehicle` | `Vehicles/Flip upright` | `GET_ENTITY_UPRIGHT_VALUE`, `SET_ENTITY_ROTATION`, then `SET_VEHICLE_ON_GROUND_PROPERLY` (which alone keeps the lean): `src/gta6/Upright.h` |
| `CleanVehicle` | `Vehicles/Wash` | `SET_VEHICLE_DIRT_LEVEL` |
| `UpgradeVehicle` | `Vehicles/Max performance`, `Spawner/Spawn with max performance` | `SET_VEHICLE_MOD_KIT`, `SET_VEHICLE_MOD`, `TOGGLE_VEHICLE_MOD` |
| `BoostVehicle` | `Vehicles/Speed boost` | `SET_VEHICLE_FORWARD_SPEED` |
| `PaintVehicle`, `RainbowPaintThisFrame` | `Vehicles/Paint`, `Vehicles/Rainbow paint` | `SET_VEHICLE_CUSTOM_PRIMARY_COLOUR`, `SET_VEHICLE_CUSTOM_SECONDARY_COLOUR` |
| `SetNeon` | `Vehicles/Neon lights` | `SET_VEHICLE_NEON_ENABLED`, `SET_VEHICLE_NEON_COLOUR` |
| `SetPlate` | `Vehicles/License plate` | `SET_VEHICLE_NUMBER_PLATE_TEXT` |
| `DeleteVehicle` | `Vehicles/Delete vehicle` | `DELETE_VEHICLE` |
| `SetBulletproofTires` | `Vehicles/Bulletproof tires` | `SET_VEHICLE_TYRES_CAN_BURST` |
| `SetSeatbelt` | `Vehicles/Seatbelt` | `SET_PED_CONFIG_FLAG` |
| `SetStayOnBike` | `Vehicles/Stay on bike` | `SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE` |
| `SetDriftMode` | `Vehicles/Drift mode` | `SET_VEHICLE_REDUCE_GRIP` |
| `HornBoostThisFrame` | `Vehicles/Horn boost` | `IS_HORN_ACTIVE`, `SET_VEHICLE_FORWARD_SPEED` |
| `EnterLastVehicle` | `Teleport/Last vehicle` | `GET_PLAYERS_LAST_VEHICLE`, `SET_PED_INTO_VEHICLE` |

### Weapons

| `IGame` function | Options | What to look for |
|---|---|---|
| `GiveAllWeapons` | `Weapons/Give all weapons` | `GIVE_WEAPON_TO_PED`; a list of GTA VI weapons |
| `RemoveAllWeapons` | `Weapons/Remove all weapons` | `REMOVE_ALL_PED_WEAPONS` |
| `SetInfiniteAmmo` | `Weapons/Infinite ammo` | `SET_PED_INFINITE_AMMO_CLIP` |
| `ExplosiveAmmoThisFrame` | `Weapons/Explosive ammo` | `SET_EXPLOSIVE_AMMO_THIS_FRAME` |
| `FireAmmoThisFrame` | `Weapons/Fire ammo` | `SET_FIRE_AMMO_THIS_FRAME` |
| `SetOneHitKill` | `Weapons/One-hit kill` | `SET_PLAYER_WEAPON_DAMAGE_MODIFIER`, `SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER` |
| `TeleportGunThisFrame` | `Weapons/Teleport gun` | `GET_PED_LAST_WEAPON_IMPACT_COORD` |

### World

| `IGame` function | Options | What to look for |
|---|---|---|
| `SetTime` ★ | `World/Time` | **Done** ([the clock](#the-clock)), tried in the game |
| `FreezeTime` ★ | `World/Freeze time` | **Done** ([the clock](#the-clock)), tried in the game |
| `WeatherTypes` ★, `SetWeather` ★ | `World/Weather` | `SET_WEATHER_TYPE_NOW_PERSIST`; GTA VI's weather types |
| `SetTimeScale` | `World/Game speed` | `SET_TIME_SCALE` |
| `SetGravity` | `World/Gravity` | `SET_GRAVITY_LEVEL` |
| `SetBlackout` | `World/Blackout` | `SET_ARTIFICIAL_LIGHTS_STATE` |
| `TrafficOffThisFrame` | `World/No traffic` | `SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME` |
| `PedestriansOffThisFrame` | `World/No pedestrians` | `SET_PED_DENSITY_MULTIPLIER_THIS_FRAME` |
| `SetRiotMode` | `World/Riot mode` | `SET_RIOT_MODE_ENABLED` |
| `ClearArea` | `World/Clear area` | `CLEAR_AREA` |
| `WeatherScenes`, `ApplyWeatherScene` | `World/Atmosphere` | weather, time, `SET_WIND_SPEED`, `SET_RAIN` |
| `Animals`, `SpawnAnimal` | `World/Spawn animal` | `CREATE_PED`, `TASK_WANDER_STANDARD`; GTA VI's animal models |

### Teleport and display

| `IGame` function | Options | What to look for |
|---|---|---|
| `PlayerPosition` ★ | `Teleport/Save location`, `Display/Coordinates` | `GET_ENTITY_COORDS` |
| `TeleportTo` ★ | `Teleport/Go to location` | `SET_ENTITY_COORDS_NO_OFFSET`, `REQUEST_COLLISION_AT_COORD` |
| `TeleportForward` ★ | `Teleport/Forward` | `GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS` |
| `TeleportToWaypoint` ★ | `Teleport/To waypoint` | `GET_FIRST_BLIP_INFO_ID`, `GET_BLIP_INFO_ID_COORD`, `GET_GROUND_Z_FOR_3D_COORD` |
| `Landmarks` ★ | `Teleport/Landmarks` | `vicex\locations.txt` (gtadb.org's landmarks, CC BY 4.0, through `tools/make-landmarks.mjs`); z 0 lands on the ground as at a waypoint |
| (frame time) | `Display/FPS counter` | the game's own frame time (`GET_FRAME_TIME`): ViceX's loop runs at its own pace, so it can't count the game's frames |

### Already on

Everything that needs nothing from the game: `Main menu/Favorites`, `Main menu/Recent`, `Main menu/Search`, `Main menu/Settings`, `Main menu/Display`, `Display/Help line`, and everything under `Settings/`, `Hologram/` and `Profiles/` except `Settings/Chase colors when wanted`.
