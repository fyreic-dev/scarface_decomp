# SPEC-119: the band 0x004E8D60 to 0x004F7980: vehicle and character manager, profile, state, teleport and tutorial managers (triage)

Written by a reading session (examiner), separate from the writing session. Outside material searched: the
game-object layer source in the contributor's own copy. Every statement below was read in the PC 1.00.2
game; no scratch compiles; nothing here is confirmed by a match.

**Result in one line: none of the 34 functions on this list is in the material.** This address band holds
Scarface's world managers (`CVManager`, `PlayerProfileManager`, `StateManager`, `TeleportManager`,
`TutorialManager`) and the script-console functions that drive them. The material's game-object files
only call these managers (through `GetInstance` and friends); it has no definition of any of them, and
none of the game text these functions use ("PROFILE_CREATE", "EndTeleport();", "CharTemp_Shark",
"ArmouredCarDriver", "CheckBoundaryTeleport();" and the others) appears in it. So every function below is
described briefly from the game alone, to save the next reader the search; none is written up step by
step.

| Address | Size | Owner | What it is | Verdict | § |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x004E8D60 | 56 | `CVManager` (file-local) | inside a horizontal radius | N | 1.1 |
| 0x004E8EA0 | 488 | `CVManager` (file-local) | recursive search over a node graph | N | 1.1 |
| 0x004E9090 | 593 | `CVManager` | find a spot near the player | N | 1.1 |
| 0x004E93C0 | 526 | `CVManager` | can a character be culled | N | 1.1 |
| 0x004E95D0 | 335 | `CVManager` (by position) | distance test against cached player data | N | 1.1 |
| 0x004E9C60 | 254 | `CVManager` | pick a spawn record by distance | N | 1.1 |
| 0x004EA090 | 250 | `CVManager` | find a package by name and switch to it | N | 1.2 |
| 0x004EA420 | 111 | `CVManager` | set or clear ambient-spawn type bits | N | 1.2 |
| 0x004EA490 | 195 | `CVManager` | delete marked objects, ten per call | N | 1.2 |
| 0x004EAA10 | 100 | `CVManager` | stop the objects of five groups | N | 1.2 |
| 0x004EAFD0 | 151 | `CVManager` | move idle vehicles to the free set | N | 1.2 |
| 0x004EB1E0 | 123 | `CVManager` | pass each character its distance | N | 1.2 |
| 0x004EB360 | 682 | `CVManager` | make a character flee before culling | N | 1.3 |
| 0x004EB610 | 1,347 | `CVManager` | the same for a vehicle and its occupants | N | 1.3 |
| 0x004EC140 | 404 | `CVManager` | test a vehicle for reuse | N | 1.3 |
| 0x004ED760 | 143 | `CVManager` | fill a vehicle's seats, first form | N | 1.4 |
| 0x004ED7F0 | 137 | `CVManager` | fill a vehicle's seats, second form | N | 1.4 |
| 0x004ED880 | 1,197 | `CVManager` | create a character of a given kind | N | 1.4 |
| 0x004EE3D0 | 2,760 | `CVManager` | create a vehicle of a given kind | N | 1.4 |
| 0x004F1130 | 566 | `PlayerProfileManager` | profile creation and auto-save dialogs | N | 2 |
| 0x004F1370 | 532 | `PlayerProfileManager::RequestState` | load and save requests | N | 2 |
| 0x004F1E20 | 57 | `Script::ShowLoadingScreen` | post the loading-screen event | N | 3 |
| 0x004F4B00 | 137 | `CVM_GetCurrentSpawnRegion` | current spawn region name | N | 3 |
| 0x004F50D0 | 86 | script call templates | read a bool argument | N | 3 |
| 0x004F5570 | 487 | `Script::PauseGame` | pause the game | N | 3 |
| 0x004F5850 | 283 | `Script::TonyTeleport` | teleport the player | N | 3 |
| 0x004F5970 | 283 | `Script::TonyTeleportWithoutFadeIn` | the same without the fade-in | N | 3 |
| 0x004F6530 | 120 | `StateManager` (static) | request a state | N | 4 |
| 0x004F65B0 | 104 | `StateManager` (static) | release a state | N | 4 |
| 0x004F6DD0 | 475 | `TeleportManager` | end a teleport | N | 4 |
| 0x004F7290 | 129 | `TutorialManager` | map an id through a twenty-entry table | N | 4 |
| 0x004F7320 | 167 | `TutorialManager` | run a sequence's script | N | 4 |
| 0x004F7820 | 232 | `TutorialManager` | add a sequence, inner part | N | 4 |
| 0x004F7980 | 306 | `TutorialManager` | add a sequence (from `Script::TutorialAddSequence`) | N | 4 |

Owners were found from neighbouring named functions (the `CVManager` constructor is 0x004EC520 and its
scalar deleting destructor 0x004ED370; `GameLoadingManager::~GameLoadingManager` is 0x004EF320;
`StateManager`, `TeleportManager` and `TutorialManager` destructors follow at 0x004F6510, 0x004F6B00 and
0x004F7220), from callers, and from the repository's existing names. The `CVManager` instance is the
global at 0x00822AF8 (see LAYOUT-CharacterInVehicleSpawnObject and LAYOUT-CarAIBehavior); the
`StateManager` instance is at 0x008234E4.

## 1. `CVManager` (not in the material, from the game alone)

Members of the manager touched here: +0x2B a byte that switches off some work; +0x40 the free-vehicle set;
+0x7C and +0x84 (16-bit count) the spawn-object list; +0x8C and +0x94 (16-bit count) a second list;
+0xA0 the ambient-spawn type mask; +0xA4 a record passed to each spawn object; +0xB4 the character set
and +0xB8 the vehicle set (each a `GameSet` with its pointer array at +0x30 and 16-bit count at +0x38);
+0xD0 onward an array of seven-word spawn records; +0x39C a value passed when vehicles are freed; +0x3A8
a running index into the spawn-object list; +0x3BC a busy byte.

### 1.1 Distance and search helpers

- **0x004E8D60** (one argument, a point; callee removes it; returns a bool): true when the horizontal
  squared distance from the record at `this` to the point, summed x then z, is at most the square of the
  record's float at +0x1C. Called twice, from 0x004EB360 and 0x004EB610.
- **0x004E8EA0**: recursive walk over a node graph (calls 0x0044A9A0, 0x00449B10, 0x00449BD0 and itself;
  builds a local array of 12-byte elements with the array-construction helper 0x00401A90 and the empty
  per-element function 0x0046D130). Called from 0x004E9090 and from itself.
- **0x004E9090**: called from 0x004EAE80. Reads the player (0x00825A78), tests whether the player is in a
  vehicle and of which kind (the `int` at +0xC8 of the vehicle), consults the memory-segment collection
  (0x006E9820, twice), and calls 0x004E8EA0 with 20.0 and 0xFFFF.
- **0x004E93C0** (one argument): decides whether a character may be culled. Three function statics
  behind guard bits in the word at 0x00822B48: 400.0 at 0x00822B44, 361.0 at 0x00822B40 and 225.0 at
  0x00822B3C. Tests the player's sniping state (`CharacterObject::IsSniping`) and gun-up state
  (0x005731B0), the character's vehicle, and compares against 0.1 (0x00730C8C).
- **0x004E95D0**: four guarded statics in the word at 0x00822B64 (two squared heights from the record at
  +0x64 of `this`, one height minus 4.0, and a fourth bit with no value), a cached position (0x00822B4C to
  0x00822B54) refreshed when the key at 0x007C7ACC changes, then a squared distance from +0xA4. Its only
  caller is 0x00519E80; it is placed here by address.
- **0x004E9C60**: called from 0x004EE3D0. Loops over the seven-word spawn records from +0xD0 (stride 0x1C)
  that have their byte +0x10 set, compares each one's squared distance from a reference point with the
  square of (a radius minus 25.0, the float at 0x007495F0), and copies the chosen record's two words out.

### 1.2 Bookkeeping

- **0x004EA090** (two arguments, callee removes them): returns when the name is null or empty; otherwise
  searches the list from +0x08 to +0x0C with the C library's case-blind compare (through the import at
  0x0072F244), and when it finds a different package from the current one, switches to it. Called from
  slot 1 of the manager's table and from `Script::CVM_SetMainCharacterPackage`.
- **0x004EA420** (a bool and a mask; callee removes them): clears the mask's bits from +0xA0 when the bool
  is true, sets them otherwise; then for each spawn object whose type (virtual slot +0xB4) shares a bit
  with the mask, copies the bool into bit 0 of the object's byte +0x77. Called from
  `Script::CVM_SetAmbientSpawnObjectsEnabled`.
- **0x004EA490** (one argument): calls 0x00604420 with it; walks the spawn-object list downward from the
  index at +0x3A8 (reset to the last entry when out of range), ten objects per call, calling each one's
  slot +0x98 with the record at +0xA4 while the byte at 0x007C7A98 is held at 0, and deleting
  (`ScriptObject::Delete`) those with bit 0x10 of byte +0x77; then calls slot +0x88 on each member of the
  second list with the same record.
- **0x004EAA10**: for five groups (the pointers just below +0x68, stepping down by 8), for each member
  whose slot +0xEC returns 2 and slot +0x94 returns true, calls slot +0x98 with 0. Also called from
  `Script::SetFastTuningMode`.
- **0x004EAFD0**: unless +0x3BC is set, moves each vehicle of the vehicle set whose record (+0x1A0) has
  the low seven bits of byte +0x16 clear into the free set (+0x40), through the sets' slots +0x78 and
  +0x74 and 0x0057ACF0 with (+0x39C, 1); and unless +0x2B is set, resets the vehicle's object at +0x1AC
  (0x00401C20, then 0x00401EB0 with 11 and 0).
- **0x004EB1E0** (one argument, a point; callee removes it): for each character of the character set,
  calls its slot +0xB0 with the squared distance from its position (+0x64) to the point (summed z, then x,
  then y), then clears two bytes and sets the largest float in the record reached through +0xB4 and +0x0C.

### 1.3 Culling

- **0x004EB360** and **0x004EB610**: send a character (the larger one: a vehicle and each occupant) away
  before removal. They build a command sequence named "FleeForCulling" with `AICommandSequencer::Begin`,
  `Cmd_FleeFromObject` from the object named "MainCharacter", `Wait_Indefinite`, `End` and `Execute`, and
  delete the object with `ScriptObject::Delete` when that is not possible. The vehicle form also measures
  distances (`math::Vector::MagnitudeSqr`) and fades objects in (`GameSimObject::FadeIn`).
- **0x004EC140** (three arguments, callee removes 12 bytes): five callers; tests a vehicle (0x005755D0,
  0x00636650, 0x00637370) and its occupants through their virtual slots before reuse.

### 1.4 Creation

- **0x004ED760** and **0x004ED7F0**: for each seat of a vehicle (seat tests 0x00580B20 and 0x00580B90),
  create an occupant with 0x004ED390, passing the vehicle's position (+0x64) and direction (+0x54) by
  address; the first form passes two more values through, the second passes four zeros.
- **0x004ED880**: allocate and construct a character by kind with `AllocateInHeap`: `Civilian`,
  `CivilianInterior`, `DeadBody`, `ScriptCharacter`, `GangMember`, `DWStreetDealer`, `DWHenchman`; uses
  the texts "Civilian", "traffic_spawn" and "CharTemp_Shark".
- **0x004EE3D0**: allocate and construct a vehicle by kind: `TrafficCar`, `ScriptCar`, `BoatObject`,
  `HelicopterObject`, `AirplaneObject`, with a `RoadPath`; uses "TrafficCar", "Civilian",
  "ArmouredCarDriver" and "traffic_spawn", and calls 0x004E9C60 and 0x004ED760/0x004ED7F0.

## 2. `PlayerProfileManager` (not in the material, from the game alone)

- **0x004F1130**: called from 0x004F1A90. Profile creation and the auto-save choice: system dialogs
  (`SystemDialogBox::OpenSystemDialog`, three times) with "[PROFILE_CREATE] %s", "[PROFILE_DEFAULT]",
  "[BUTTON_GRAPHIC_X][CONTINUE]" and "[BUTTON_GRAPHIC_CIRCLE][RETRY]", and console text
  "SetAutoSaveEnabled( %i );" and "SGS_SetCurrentSlot(%i);".
- **0x004F1370**, `PlayerProfileManager::RequestState` (the repository's name; eight callers): load and
  save requests, with the trace texts "PlayerProfileManager::RequestState ePROFMGR_LOAD" and
  "PlayerProfileManager::RequestState ePROFMGR_SAVE" and the dialog "[SAVE_PROGRESS_QUERY]".

## 3. Script-console functions (not in the material, from the game alone)

- **0x004F1E20**, `Script::ShowLoadingScreen`: tests its name argument with 0x004C05C0 and the byte at
  0x00822BFC, then posts event 0xD8 with (the test's result, 0) through 0x00430570 and 0x004310C0.
- **0x004F4B00**, `CVM_GetCurrentSpawnRegion`: copies the current region's name (the object at 0x0082C020,
  its +0xA4, that record's +0x04) into the 256-byte buffer at 0x007FCDC8 with 0x006DE9B0, then strips
  trailing characters for which the C library test through the import at 0x0072F118 is true, and
  underscores, and returns the buffer.
- **0x004F50D0**: shared by the script call templates (five callers): takes the next value from the
  console argument stack (0x00811FE0 to 0x00811FE8) and turns it into a bool, through 0x004C05C0 when
  there are at least two left.
- **0x004F5570**, `Script::PauseGame`: evaluates "ScheduleAlways( 33, PauseGame, true );",
  "CheckBoundaryTeleport();", "GetCurrentMissionName();" and "HUD_IsMissionInAnyCrazyStates();", compares
  the mission name with "T01" and "mission_finish", and may open the "[LOOK_TUTORIAL_COMBAT_SKIP]" dialog.
- **0x004F5850**, `Script::TonyTeleport`, and **0x004F5970**, `Script::TonyTeleportWithoutFadeIn`: read
  three floats from the arguments (0x004C11A0, three times) and call the teleport manager's 0x004F6840 and
  0x004F6880. The two bodies are the same size.

## 4. State, teleport and tutorial managers (not in the material, from the game alone)

- **0x004F6530** and **0x004F65B0** (one argument, a state number; static, the instance read from
  0x008234E4): state 4 goes straight to 0x004F63E0; state 12 writes the game time (+0x34 of the object at
  0x0080AC04) and a byte, 1 for the first and 0 for the second, into a ring of twenty eight-byte records at
  +0x134, the index at +0x1D4 advancing modulo 20; any other state goes, in the first, into a queue at
  +0x14 (at most ten, count at +0x3C) and on by a tail jump to 0x004F6320, and in the second to
  0x004F6450.
- **0x004F6DD0**, a `TeleportManager` member (caller 0x004F7109): finishes a teleport; tests whether the
  player is seated in a vehicle, evaluates "EndTeleport();" and, when "$gAutoStartPending" says so,
  "SGS_AutoSave();".
- **0x004F7290** (one argument): looks the id up in a table of twenty (id, text) pairs at 0x00823580; when
  found, compares the text against all twenty texts with the case-blind compare and returns the matching
  id; otherwise returns the argument unchanged.
- **0x004F7320**: formats "%s();" and evaluates it (0x00491A70), with HUD calls 0x005D03C0, 0x005D07A0 and
  0x005D7DB0, and frees a buffer with `OperatorDelete`.
- **0x004F7820** and **0x004F7980**: add a tutorial sequence. The outer one (from
  `Script::TutorialAddSequence`) allocates with `OperatorNew` and calls the inner one, which uses
  0x004F7290 and the C library string functions through the imports at 0x0072F1E8 and 0x0072F204.

## 5. What to check first when building

- None of these can be written from the material; they need the disassembly alone, or another source.
- The `CVManager` functions share one large object; a LAYOUT page for it, built from its constructor
  0x004EC520, would be the first useful step for whoever takes them on.
- This band contradicts the sample's expectation: in the 0x004E to 0x004F part of the game-object range,
  the world managers come first, and the material does not have them.
