# Compatibility

Confidence: **High** (verified in the game on that version), **Medium** (verified on an older version of the host), **Low** (reported by players, not by us), **None** (never tried).

| Host | Version | ViceX | What was verified | Date | How | Confidence |
|---|---|---|---|---|---|---|
| VODKA | 0.6.3 | 1.2.0 | Every option, one by one; 5 broken options fixed and retested | 2026-12-13 | developer + Claude in the game | High (on 0.6.3) |
| VODKA | 0.6.3 | 1.2.1-dev (f191f7f) | Loads, 93/93 functions found, Physique applies (log); **stutter** found | 2026-12-13 | developer in the game, vicex.log | Medium |
| VODKA | 0.6.3 | 1.2.1-dev2 (b05b7ed) | Not tried in the game | — | — | None |
| VODKA | 0.7.5 (2026-12-15) | 1.2.1 core (V2 stage 1, "2.0-stage1") | Loads: 93 of 93 game functions, ViceHook 0.3.5 present, menu built | 2026-12-15 | ViceX Dev inject, vicex.log (T-016) | Medium: load only, menu and options not yet tried |
| larp | 1.3.1 | 1.2.0 | Not retested with 1.2.0's fixes | — | — | Low |
| larp | 1.4 rc1 | 1.2.0 | Players report the menu doesn't open (also another trainer's) | 2026-12-15 | report | Low (negative) |
| darner | builds from 2026-12 | 1.2.0 | Not retested with 1.2.0's fixes | — | — | Low |
| CNF / CNFxDarner | — | 1.0.x | A player reports it doesn't work | 2026-12-06 | report | Low (negative) |
| VIctory and forks | — | — | Never tried | — | — | None |

Shared vs host-specific code: the core and the game adapter are shared; host-specific pieces are input holds (`DarnerPadHold` for darner and larp's trainer page, `XInputPadHold` for VODKA), how the game image is named (`darner-image-*`, `larp-image-*`), and where each host's files and logs are (launcher). Game functions are checked by code bytes on every host at start, so a different game build hides options instead of calling the wrong code.
