# Compatibility

Confidence: **High** (verified in the game on that version), **Medium** (verified on an older version of the host), **Low** (reported by players, not by us), **None** (never tried).

| Host | Version | ViceX | What was verified | Date | How | Confidence |
|---|---|---|---|---|---|---|
| VODKA | 0.6.3 | 1.2.0 | Every option, one by one; 5 broken options fixed and retested | 2026-12-13 | developer + Claude in the game | High (on 0.6.3) |
| VODKA | 0.6.3 | 1.2.1-dev (f191f7f) | Loads, 93/93 functions found, Physique applies (log); **stutter** found | 2026-12-13 | developer in the game, vicex.log | Medium |
| VODKA | 0.6.3 | 1.2.1-dev2 (b05b7ed) | Not tried in the game | — | — | None |
| VODKA | 0.7.5 (2026-12-15) | 1.2.1 core (V2 stage 1, "2.0-stage1") | Loads: 93 of 93 game functions, ViceHook 0.3.5 present, menu built | 2026-12-15 | ViceX Dev inject, vicex.log (T-016) | Medium: load only, menu and options not yet tried |
| VODKA | 0.8.1 (2026-12-19) | 2.1.0 (test build of 22 December) | Loads: 116 of 116 game functions, menu built, beside ViceHook 0.27.1 and Fight Club | 2026-12-22 | isolated copy, to the loading screen, vicex.log (T-065) | Medium: load only |
| VODKA | 0.9.0 (2026-12-22), 0.8.1 (2026-12-19) | 2.1.0 (test builds of 23 and 24 December) | Loads: 116 of 116 game functions, menu built; copies its saves at the start; a copy put back with `restore-save.bat` starts (build of 22 December) | 2026-12-23 | isolated copy, to the title screen (T-066, T-067, T-068) | Medium: load only |
| vodka-continued | 1.0.2 (2026-12-24) | 2.1.0 | Loads: 116 of 116 game functions, menu built and used for 20 minutes, saves copied; the host's name wasn't known (it is in 2.1.1). Autopilot failed, as in every host | 2026-12-25 | a player's vicex.log | Medium (2.1.1 not tried there) |
| larp | 1.3.1-arc-rc.4 | 2.1.0 (test build of 22 December) | Loads: 116 of 116 game functions, menu built | 2026-12-22 | isolated copy, to the loading screen, vicex.log (T-065) | Medium: load only |
| darner | 2026.12.22.01 | 2.1.0 | Not tried. darner has a multiplayer mode since 2026.12.18.02 (F1, Online); ViceX 2.1.0 stays idle in it (tested with stand-in logs, not in a real session) | — | release notes | None |
| larp | 1.3.1 | 1.2.0 | Not retested with 1.2.0's fixes | — | — | Low |
| larp | 1.4 rc1 | 1.2.0 | Players report the menu doesn't open (also another trainer's) | 2026-12-15 | report | Low (negative) |
| darner | builds from 2026-12 | 1.2.0 | Not retested with 1.2.0's fixes | — | — | Low |
| CNF / CNFxDarner | — | 1.0.x | A player reports it doesn't work | 2026-12-06 | report | Low (negative) |
| LarpMoreBetter | — | ViceX | Tried in the game | 2026-12 | the developer's word; version and options not noted | Medium |
| Tequila | — | ViceX | Tried in the game | 2026-12 | the developer's word; version and options not noted | Medium |
| DarlingLucia | — | ViceX | Tried in the game | 2026-12 | the developer's word; version and options not noted | Medium |
| victory-bogdy | — | ViceX | Tried in the game | 2026-12 | the developer's word; version and options not noted | Medium |
| PengVIn (Linux) | — | 2.1.0, its own version | Not tried: the developers only have Windows. Published as a test version | — | — | None |

Shared vs host-specific code: the core and the game adapter are shared; host-specific pieces are input holds (`DarnerPadHold` for darner and larp's trainer page, `XInputPadHold` for VODKA), how the game image is named (`darner-image-*`, `larp-image-*`), and where each host's files and logs are (launcher). Game functions are checked by code bytes on every host at start, so a different game build hides options instead of calling the wrong code.
