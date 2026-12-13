# SPEC-025: game objects, round 4 (vehicle AI, cover, vehicle camera, intersections, tape player)

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-10.
**Outside material read:** the same game-object layer C++ source as SPEC-021, SPEC-022 and SPEC-024, in a
later repackaged form: this round its car, boat and vehicle-AI files, the AI behaviour, cover state and cover
object files, the water manager's boat path, the boat object, the vehicle camera, the intersection object, and
the tape-player and intimidation HUDs (including the two HUD "overlay" files that hold part of those classes).
It does **not** contain the engine libraries (math, containers, script objects, the engine vehicle and its
collision records, the path manager and nav meshes, the state-prop manager, the front end); where a function
uses one of those, this page describes only what the game's bytes show.
**Checked against:** the PC 1.00.2 game's own code at the addresses given (disassembled from the repository's
copy of `Scarface.exe`). Where the material and the game disagree, this page says what the game does and
marks it "the game differs here".
**Scratch compiles:** none this round.
**For the implementer:** build from this page, SPEC-021, SPEC-022, SPEC-024, the repository and your own copy of
the game. Do not open the material. Class names are the game's own run-time type names or names that
`reports/names.json` / the repository already has; functions are named by address; members by offset; the
wording is the examiner's own. Float constants are given as value and bit pattern, with an address where the
game reads them from memory.

Conventions of SPEC-024 hold: "a script handle" / "a script-object pointer" is a 32-bit member holding an id that
is turned into the object with `LookUpHandle` (0x00443A00) at **every** use (conversion to a pointer, `->`, and
comparison with `NULL` all expand to that call); "a scoped heap with N" is SPEC-024 0.3; "the frame-time record"
is the engine's per-frame time argument (+0x00 microseconds `unsigned int`, +0x04 milliseconds `unsigned int`,
+0x0C the step in seconds, float); its non-inline constructor 0x00437770 takes `(unsigned int microseconds = 0,
float scale = 1.0f)`.

---------------------------------------------------------------------------------------------------

# 0. Coverage, and facts that apply throughout

## 0.1 Coverage of the target list (241 functions; the classes asked for first)

| Class (repository tag) | In the material | Targets | Described here |
| :--- | :--- | ---: | ---: |
| `CarAIBehavior` | yes | 25 | 13 (Part A) |
| `AIBehavior` | yes | 14 | 3 (Part B) |
| `AICoverState` | yes; three of the eight are `CoverObject` members (also in the material) | 8 | 6 (Part C) |
| `BoatAIBehaviour` | yes; 0x0055BB80 is the boat path's and 0x00633E80 the boat object's (both in the material) | 15 | 9 (Part D) |
| `GenericVehicleCamera` | yes | 7 | 6 (Part E) |
| `IntersectionObject` | yes; 0x00449FE0 (a nav-mesh member) and 0x004B1C20 (the state-prop manager's "set state") are not its own and not in the material | 7 | 4 (Part F) |
| `HUDTapePlayer` | yes (two source files) | 15 | 9 (Part G) |
| `IntimidationHUD` | yes (two source files) | 8 | 2 (Part H) |
| `HelicopterAIBehavior` | yes | 3 | 0 (all three are 971 … 3548 bytes) |

**52 functions** are described. Not described (too large for this round, or needing engine text the material
lacks): `CarAIBehavior` 0x00450190 (a road-path helper of the path manager, not the car AI's), 0x0054C6E0,
0x0054E5B0, 0x00550970 (set sleeping), 0x00550E10, 0x00551420, 0x005523F0, 0x00552700, 0x00552CA0, 0x00553450,
0x005539D0, 0x00554390 (process); `AIBehavior` constructor 0x00508FC0 and destructor 0x00508740, their member
helpers 0x004F91D0 / 0x004F9270 / 0x00501360 / 0x00506850 (embedded-record constructor and destructor and two
engine container destructors), 0x004FEE90, 0x0050B680, 0x0050CEB0, 0x00521070, `initPersistFields`;
`AICoverState` 0x0050A3E0 (the state machine) and 0x0051B390 (a cover-manager search); the boat AI's 0x00548C60,
0x00548DF0, 0x005490A0, 0x00549E00, 0x0054AC10, 0x0054AE90; the vehicle camera's 0x005670B0 (6114 bytes); the
intersection's 0x00559BE0; the tape player's activate, button handler, play-a-song, hard-coded mixes and
0x005BCAB0 / 0x005BD150; six intimidation-HUD functions.

## 0.2 Facts used throughout

1. **Engine container sizes are `short`s.** The road path's count (path +0x0C), a game set's count (set +0x38)
   and the boat path's node count are 16- or 8-bit members; their inline getters return them widened
   (`short` → `int` for the road path and the set; the boat path's `unsigned char` returned as `int`). The road
   path's and the set's element operators take the index as a `short` (the game sign-extends the low word of
   an `int` loop counter at every access).
2. **Division by a constant becomes a multiply** by the reciprocal in this build (÷3.6 → ×0x3E8E38E4, ÷3 →
   ×0x3EAAAAAB, ÷8 → ×0.125), and constant factors are folded even across a member (25 × s × 1.75 → 43.75 × s).
   Write the material's division and products; the compiler does the rest.
3. **The math library's minimum / maximum on floats** are sometimes the out-of-line template instances 0x004029D0 /
   0x004029F0 (`__cdecl`, two `const float&`, return float) and sometimes expanded; where this page says
   "called", the game calls them and every argument that is not already an lvalue is a stack temporary.
4. **Vector inline "clear"** stores z, y, x in that order; the three-float constructor stores x, y, z.
5. **The active-object template** 0x00636650 (a vehicle object's "active object" template getter; one instance
   serves every active-object type) and 0x00637370 (the active vehicle's "character with role", one `int`) are non-inline calls; the
   "driver" of a vehicle is `static_cast<CharacterObject*>` of 0x00637370 (0) on 0x00636650.
6. **Second-base overrides** (G.3): a virtual introduced by the second or third base is written as a normal
   override; the compiler gives it the sub-object's `this` and subtracts the offset itself.

---------------------------------------------------------------------------------------------------

# Part A: `CarAIBehavior` (vtable 0x0074619C, 38 slots)

## A.0 Class facts

* Base: `VehicleAI` (constructor 0x00558FA0 `(const char* name, allocator)`, destructor 0x00558FF0), which
  derives from `ScriptObject`. `VehicleAI`'s own members: +0x20 the vehicle's id (`unsigned int`), +0x24 the
  engage-target id (`unsigned int`), +0x28 the desired speed in km/h (float), +0x2C the physics level of
  detail (an enum). `VehicleAI` has an inline "desired speed in m/s" getter: the km/h member **divided by**
  3.6f (the compiler turns the division by a constant into a multiply by 0x3E8E38E4 at 0x00745E2C; write the
  division) and an inline "get engage target" that calls its non-inline target lookup 0x00559010
  (`GameSimObject* (spawn-type& out, unsigned int id)`, `ret 8`) with (out, the engage-target id).
* The vtable: slots 0 … 28 are `ScriptObject`'s (slot 19, +0x4C, is 0x00550970, "set sleeping", a virtual
  `bool (bool)` that `ScriptObject` already declares); the vehicle-AI virtuals follow in this order: slot 29
  (+0x74) sense (empty, inherited), 30 (+0x78) process (0x00554390, `bool (const frame-time record&)`), 31
  (+0x7C) process while sleeping (0x00550DE0), 32 (+0x80) set level of detail (0x0054BED0, matched), 33 (+0x84)
  desired level of detail (0x0054C160, matched), 34 (+0x88) can be culled (inherited), 35 (+0x8C) a nav mesh
  was unloaded (0x0054E4C0), 36 (+0x90) the engine's AI state type (0x0054BEE0), 37 (+0x94) initialise the
  vehicle members (0x0054DAC0).
* The car-AI state enumeration (+0xA8): 0 none, 1 parked, 2 traffic, 3 race, 4 chase, 5 tail, 6 flee, 7
  patrol, 8 crashed, 9 crashed without flipping. The evasion-state enumeration: 0 none, 1 U-turn, 2 J-turn, 3 hard reverse, 4 race finish, 5 race donut, 6 reverse.
* The engine-vehicle AI state type returned by slot 36: 0 player, 1 mission, 2 traffic, 3 crashed, 4
  destroyed. The engine vehicle's destruction state (an `int` at engine +0x578): 3 burning, 4 destroyed; the
  engine vehicle's "player controlled" flag is the `bool` at engine +0x5BA (inline getter).

### Layout (declaration order; all offsets checked against the constructor)

| Offset | Type | Purpose / initial value |
| :--- | :--- | :--- |
| +0x30 | enum (public; declared in the class's public section, before the private members) | avoidance mode: 2 ("full") |
| +0x34 | `RoadPath` (0x48 bytes; constructor 0x0044DBC0 `(allocator, capacity)`, destructor 0x0044DC10; it has a vtable: slot 1, +4, is "is valid") | the road path; constructed from the path allocator 0x0B (the constructor's second parameter, 0x19, is a default) |
| +0x7C | vector | destination, from (0, 0, 0) |
| +0x88 | vector | last steering heading, from (0, 0, 1.0f) |
| +0x94 | `WheeledVehicleObject*` | my vehicle, `NULL` |
| +0x98 | engine-vehicle pointer | `NULL` |
| +0x9C | wheeled engine-vehicle pointer | `NULL` |
| +0xA0 | pointer to the wheeled intention record | `NULL` |
| +0xA4 | script-object pointer to an `IntersectionObject` (4 bytes; constructor from a pointer is the non-inline 0x004BF590; no destructor) | headed intersection, from `NULL` |
| +0xA8, +0xAC, +0xB0, +0xB4 | enums | car-AI state, state before crashing, evasion state, collision state: all 0 |
| +0xB8, +0xBC | `int` | collision flags, evasion flags: 0 |
| +0xC0 | `int` | closest waypoint: 0 |
| +0xC4 | `bool` | stop for the main character: `false` |
| +0xC8 | script-object pointer to a `VehicleObject` | from `NULL` (0x004BF590) |
| +0xCC | script-object pointer to a `PathGroup` | scripted waypoints, from `NULL` (0x004BF590) |
| +0xD0 | `unsigned int` | waypoints version: 0 |
| +0xD4, +0xD8, +0xDC | `int` | number of laps 1, current lap −1, race waypoint 0 |
| +0xE0 | float | race difficulty 1.0f |
| +0xE4 | an engine small vector of `int` (12 bytes: data pointer +0xE4, allocator `int` +0xE8, then four 16-bit words +0xEC size, +0xEE, +0xF0 capacity, +0xF2) | race path solution; constructed inline from the path allocator 0x0B: the game stores 0, 0x0B, 0, 0, 8, 0. Its destructor is inline: `OperatorDelete` (0x0043CE70) of the data pointer, then pointer 0 and the words +0xEC, +0xEE, +0xF2 zeroed |
| +0xF4 | `int` | race path node: 0 |
| +0xF8 … +0x13C | floats, in this order | lane shift 0; maximum cornering 14.0f (0x41600000); intersection approach distance −1.0f; distance left on the path segment = the math library's largest valid float (0x5368D4A5); speed variance 0; evasion-state timer 0; change-lane timer 0; **lowest speed cap (+0x114, not in the list)**; state timer 0; crashed-controls time 0; collision stun time −1.0f; stun impact scale 1.0f; stuck timer 0; ram timer 0; last goal speed 0; traffic-jam timer 0; stopped-for-the-main-character timer 0; horn timer 0 |
| +0x140, +0x144 | `int` | override-stop-until time 0, next ray-cast time 0 |
| +0x148, +0x14C, +0x150 | `int` | sleeping start and end road-graph cells −1, −1; wake-up rest-motion counter −1 |
| +0x154 | the engine's expiry-timer record (constructor 0x00409CE0, no arguments; "is expired" 0x00401220 `bool`; "time since expiry" 0x00401240 `int`; "ensure expired" 0x00401230; "set randomly within range" 0x00401460 `(int minimum, int maximum)`) | honk / taunt timer |
| +0x158 | an engine dynamic array of floats with a static allocator number 9 (16 bytes: begin +0x158, end +0x15C, capacity end +0x160, 4 more bytes) | speed caps; default-constructed (the game stores 0 to the three pointers) |
| +0x168 | 64-bit collision bit mask (two dwords) | not in the list |
| +0x170 | `bool` | obstacle directly ahead: `false` |
| +0x171 | one-bit `bool` bit-fields, byte 1: bit 0 at end of path, 1 avoiding, 2 pulling over started, 3 obeying speed limits, 4 going to a destination, 5 arrived, 6 approaching the destination, 7 sleeping | all `false` (the compiler stores the whole byte 0) |
| +0x172 | bit-fields, byte 2: bit 0 has done the terrified scream, 1 stuck, 2 traffic car fleeing, 3 fleeing gunfire, 4 burning car ahead, 5 burning car behind | all `false` (`and byte, 0xC0`) |

Size 0x174. Every bit-field is declared `bool name : 1`; there are 14 of them, so they take two bytes.

## A.1 0x00550610: constructor (681 bytes, `ret 8`)

`CarAIBehavior(const char* name, allocator)`; both have defaults in the declaration (`NULL`, the default
allocator).

1. Base `VehicleAI` with (name, allocator); then the members in declaration order through the initialiser list
   with the values of the table above. The only members not in the list are the lowest speed cap (+0x114),
   the expiry timer (+0x154, default constructor), the speed-cap array (+0x158, default) and the collision mask
   (+0x168). In the material the list names the override-stop and ray-cast times (+0x140, +0x144) between the
   change-lane timer and the state timer; the order in the list does not change the code.
2. Body, in this order:
   1. The road path's "clear" (0x0044D820, one `bool` parameter that defaults to `false`; the game pushes 0).
   2. The collision mask `=` 0x004216C0 ("CollisionTargetingVehicleRayBehaviourGroup", 0x0072F578) — the
      collision manager's `__cdecl` "bit mask of a behaviour-type group", which returns the 64-bit mask in
      `edx:eax`.
   3. A scoped heap (SPEC-024 0.3) with **the constructor's allocator argument** (not a constant).
   4. The speed caps' "reserve" with 4 (inline engine container; the game: `radMemoryAlloc` (0x006DC390) with
      (9, 16); begin `=` the result; if it is not null, end `=` begin and capacity end `=` begin + 16 bytes,
      otherwise end and capacity end `=` 0).
   5. 0x0054D010 on `this` (the non-inline "calculate the lowest speed cap").
   6. The expiry timer's "ensure expired" (0x00401230).

Exception frame (handler 0x00713787): state 0 after the base, 1 after the road path, 2 after the small vector,
3 after the speed-cap array, 4 while the scoped heap lives, back to 3 after it.

## A.2 0x005508D0: destructor (159 bytes)

Virtual; the body is empty (the material's two lines in it are debug-only). Everything in the game is the
compiler's: vtable store; the speed-cap array's inline destructor (end `=` begin; `if` begin, the allocator
free 0x006DC430 with (9, begin)); the small vector's inline destructor (A.0); `RoadPath`'s destructor; then
`VehicleAI`'s destructor. States 2, 0, −1.

## A.3 0x0054BEE0: the engine's AI state type (slot 36, 103 bytes)

`int (void) const`, virtual.

1. A local result `=` 2 (traffic).
2. `if` (the engine-vehicle pointer (+0x98)) — a block with one `if / else if` chain, each arm assigning the
   result:
   * destruction state `==` 4 → 4;
   * `else if` destruction state `>=` 3 → 3 (the destruction state is read through the same inline getter
     twice; the game reads it once);
   * `else if` (the player-controlled flag `||` the state `==` 9) → 0;
   * `else if` (state `==` 8) → 3;
   * `else if` (state `==` 3 `||` 4 `||` 5 `||` 6 `||` 7, five `==` tests joined by `||`) → 1;
   * `else` → 2.
3. `return` the result.

## A.4 0x00550DE0: process while sleeping (slot 31, 48 bytes, `ret 4`)

`bool (const frame-time record& time)`, virtual.

A local `bool` moved `= false`; a `switch` on the state (+0xA8) whose **first** case is flee (6) and second
race (3), each with its own block: 0x0054E5B0 on `this` with `time` (the non-inline "update a fleeing car while
sleeping"), moved `= true`, `break`; a `default` that only breaks. `return` moved.

## A.5 0x005503E0: the terrified scream (177 bytes)

`void (void)`, non-virtual.

1. A function-scope `static float` (**not** `const`) initialised from the math library's inline cosine of the
   inline degrees-to-radians (× π/180, 0x0072F3C8) of 0x004920E0 — the console's `__cdecl` "get float
   variable" with ("gCarRollAngleToTriggerScream" (0x00746178), and a second parameter that defaults to 0).
   Guard 0x00824D84 bit 0, value 0x00824D80; exception-frame state 0 around it (handler 0x0071373D). The cosine
   is the `fcos` instruction (an intrinsic inline of the math library). (Two debug-only lines come first in
   the material.)
2. A local float **current** `=` 0x004E6080 on the wheeled engine vehicle (+0x9C) (its non-inline "roll dot
   product", returns float).
3. `if` (`!` the scream bit (+0x172 bit 0) `&&` current `<=` the static): 0x0054D950 (A.6) on `this` with
   ("death_00" (0x0074616C), 0 — the "can interrupt: yes" enumerator); then the scream bit `= true`.

## A.6 0x0054D950: request a driver sample (212 bytes, `ret 8`)

`void (const char* sample, int can-interrupt)`, non-virtual. The enumeration: 0 yes, 1 no.

1. A local `CharacterObject*` **driver** `=` the behaviour's "driver" member (non-inline in the source,
   defined earlier in the file, expanded here): 0x00636650 on the vehicle (+0x94) (the vehicle's "active
   object" getter, non-inline) and then 0x00637370 on that with 0 (the active vehicle's "character with role",
   non-inline), the result `static_cast` to `CharacterObject*`.
2. A local `bool` **can interrupt** `=` (can-interrupt `==` 0).
3. `if` (driver `&&` (can interrupt `||` `!` 0x005720D0 on the driver (the character's non-inline "is
   speaking")) — a block (a debug overlay call inside a non-release test comes first; compiled out):
   1. A local of the sound manager's vocal-request record, default-constructed (0x0041A5A0; destructor
      0x0041A6E0 at the end of the block).
   2. Its name member (+0) `=` a temporary built from `sample` by the engine's name-string constructor
      0x006EB7A0 (`const char*`, and a second parameter defaulting to 0), assigned by 0x006EB9D0 and destroyed
      by 0x006EBBD0 (in the material this temporary is the result of a one-line conversion helper; the game
      shows only the constructor, so writing the temporary directly is equivalent).
   3. Its priority (+0x10) `=` 1 ("high").
   4. Its handling (+0x2C) `=` (can interrupt `?` 1 ("interrupt") `:` 0 ("none")) — a conditional expression.
   5. 0x00571F50 on the driver with the record (by reference; the character's "request a vocal").

Exception states: 0 for the record, 1 for the temporary, back to 0, then −1 before the record's destructor.

## A.7 0x0054DA30: taunt (137 bytes)

`void (void)`, non-virtual.

`if` (the timer (+0x154) is expired) — a block:

1. Two local `int`s, **minimum** `=` 5000 and **maximum** `=` 15000, each in its own declaration.
2. `if` (the timer's time since expiry `>` 5000): minimum `=` 2000; maximum `=` 5000.
   `else`: a local driver pointer (the "driver" member of A.6, expanded); `if` (driver): A.6 on `this` with
   (the raw text of the name returned **by value** from 0x00574900 on the driver (the character's "best car
   provocation sample"; the result is a temporary of the engine's fixed-size name type with no destructor,
   and its raw-text getter is inline and returns the record's own address), 1 ("no")).
3. The timer's "set randomly within range" with (minimum, maximum).

## A.8 0x0054E4C0: a nav mesh was unloaded (slot 35, 231 bytes, `ret 4`)

`void (NavMesh* mesh)`, virtual.

1. `if` (the vehicle's virtual "is sleeping" (vehicle vtable +0x48)) `return;`
2. Two local `bool`s: **can salvage** `= true`, **affected** `= false`.
3. `for` (`int` i `= 0`; i `<` the road path's size; i`++`): `if` (path element [i]'s nav mesh `==` mesh) {
   affected `= true`; `if` (i `>=` the closest waypoint (+0xC0)) can salvage `= false`; }.
   The road path's size is an inline getter returning the 16-bit count at path +0x0C (this +0x40), a
   `short`; its element operator is inline, takes the index as a `short` (the game sign-extends the low word of
   `i`), and returns the element of 0x14 bytes from the array pointer at path +0x04 (this +0x38). An element
   holds the position (vector, +0x00) and the nav mesh pointer (+0x0C).
4. `if` (affected):
   * `if` (can salvage): the at-end-of-path bit (+0x171 bit 0) `= true`; a local frame-time record,
     default-constructed by the non-inline constructor 0x00437770 (its two parameters default to 0 and 1.0f;
     the game pushes 0x3F800000 then 0); the virtual process (slot 30) on `this` with it, called unqualified.
   * `else if` (state `==` 4 `||` state `==` 3 `||` state `==` 6): 0x004E8990 on the `CVManager` instance
     (0x00822AF8, inline getter) with the vehicle (+0x94) (the manager's "put to sleep").
   * `else`: the non-inline "set the car-AI state" member (defined later in the file) with 1 (parked). The
     game expands it and folds it to: state `= 1`, state timer (+0x118) `= 0`, ram timer (+0x12C) `= 0`.

## A.9 0x0054CD70: check for stuck conditions (218 bytes, `ret 4`)

`void (const frame-time record& time)`, non-virtual. The record's float +0x0C is the step in seconds.

1. `if` (the stuck bit (+0x172 bit 1)) `return;`
2. `if` (state `==` 3 `||` 4 `||` 5 `||` 6 `||` 7) — a block:
   1. A local float **desired** `=` the math library's inline minimum of (the last goal speed (+0x130), the
      inline m/s getter of A.0).
   2. A local `const` reference to the engine vehicle's motion state (an embedded record; inline getter); a
      local `const float` **my speed** `=` the math library's inline absolute value of its heads-up speed z (engine
      +0x23C) — the bit-mask form (`and 0x7FFFFFFF` on a stack copy).
   3. A function-scope `const static float` 8.0f (constant-folded; the game multiplies by 0.125 at 0x00746134).
      A local float **clamp** `=` minimum (10.0f, desired `/` that constant) (10.0 at 0x00763E28).
   4. `if` (my speed `<` clamp) the stuck timer (+0x128) `+=` step; `else` the stuck timer `= 0.0f`.
   5. A function-scope `const static float` 0.7f; `if` (stuck timer `>` it (0x0072FA0C)): stuck bit `= true`;
      stuck timer `=` the file's `const static float` "get-unstuck time" 1.25f (0x3FA00000).

## A.10 0x0054EAD0: update getting unstuck (417 bytes, `ret 4`)

`void (const frame-time record& time)`, non-virtual.

`if` (stuck timer (+0x128) `> 0.0f`) — a block; `else`: stuck timer `= 0.0f`; stuck bit `= false`.

**Correction, 13 December 2026 (from the writing session's compile, confirmed on the game by the reading
session):** in the game the other branch clears the stuck bit first (one "and" with 0xFD on the byte at
+0x172) and stores zero to the stuck timer second. Written in that order the branch matches. The material has
the two statements the other way round; the game is what counts.

The block:

1. stuck timer `-=` step.
2. `if` (the road path's virtual "is valid") — a block:
   1. Two floats (distance, distance along the segment) in one declaration, then a vector **closest point**
      (default-constructed, uninitialised), then closest waypoint (+0xC0) `= 0`, then 0x0054D110 on `this`
      (the non-inline "find the closest point on the road path": `bool (const vector& position, const int
      look-ahead, int& closest waypoint, float& distance, vector& closest point, float& distance along)`) with
      (the vehicle's position (vehicle +0x64, inline getter returning a reference), the path's size (the
      `short` converted to `int`), the closest-waypoint member, distance, closest point, distance along).
   2. A local vector **steer at** `=` closest point `-` the vehicle's position; its out-of-line "normalise
      safely" (0x006605D0; returns float, dropped).
   3. A local `const` reference **state** to the engine vehicle's motion state; a local vector **test** `=` its
      heads-up heading (engine +0x21C); test's inline cross product with steer at (in place; only its y is used
      afterwards).
   4. `if` (test.y `> 0.0f`) the intention's steering (+0x00) `= -1.0f`; `else` `= 1.0f`.
   5. Four stores through the intention pointer (+0xA0, re-read each time): thrust (+0x04) `= -1.f`; brake
      (+0x08) `= 0.f`; emergency brake (+0x0C, `bool`) `= false`; want to reverse (+0x0D, `bool`) `= false`.
   6. `if` (stuck timer `<` the get-unstuck time `/ 2.0f` (folded to 0.625 at 0x00746158)): thrust `= 1.f`;
      then `if` (test.y `> 0.0f`) steering `= 1.0f`; `else` steering `= -1.0f`.

### A.10, answers to the writing session (13 December 2026)

The writing session reached 406 of 417 bytes; only the stack frame differed. Facts about the game's frame
and about how the source is shaped, each checkable on the game:

* **The frame.** It is 0x1C bytes. After the one saved register, the distance float is at +4, the "steer at"
  vector at +8 and the closest point at +0x14. The second float of the shared declaration, the distance
  along the segment, has no slot in the frame at all: the game passes the address of the function's own
  argument slot for it (the slot that held the frame-time reference, which has already been read into a
  register by then).
* **One block.** The two floats, the closest point, "steer at", the motion-state reference and the test
  vector are all declared directly in the one block that the "road path is valid" test guards. None of them
  sits in a nested block. The two floats share one declaration, the distance first; the closest point is
  declared next, with no initial value; then the closest-waypoint member is set to zero; then comes the call.
* **Nothing but library inlines is expanded.** The search for the closest point is the out-of-line call
  0x0054D110. The side test is not a separate function in the source: it is written out in this function.
  What is expanded in place: the vector subtraction that initialises "steer at" (the game loads the three
  differences in the order z, y, x and stores them x, y, z), and the vector type's in-place cross product, a
  member that takes the other vector by `const` reference and overwrites its own object.
* **The heading is a copy through a reference.** A `const` reference to the engine vehicle's motion state is
  bound first; the test vector is then declared and initialised by copying that record's heads-up heading
  (engine +0x21C). No getter returns it by value. The game copies all three words into the +0x14 slot, the
  slot the closest point no longer needs after the subtraction.
* **Only one component of the cross product exists in the game.** Of the in-place cross product the game
  computes only y: the copied z times "steer at" x, minus "steer at" z times the copied x. That value is
  never stored to memory. It stays on the float stack, is compared with zero without popping for the first
  steering choice, is still there across the five stores to the intention record and the compare of the
  stuck timer with 0.625, and is then either popped unused (when the timer is not below 0.625) or compared
  with zero again, this time popping, for the second steering choice. So both tests read the vector's y
  member after the in-place call, and nothing else of the test vector is read.
* The closest point and the test vector share a slot because their lifetimes do not overlap; no source
  construct asks for it. A frame that gives each vector its own slot suggests the attempt keeps one of them
  live longer than the game does: for example by naming the closest point again after the subtraction, by
  computing the cross product into a third vector, or by taking the address of the test vector for an
  out-of-line call.

## A.11 0x00551370: update a patrolling car (171 bytes, `ret 4`)

`void (const frame-time record& time)`, non-virtual.

1. A local **`unsigned int`** old closest `=` the closest waypoint.
2. `if` (the road path is valid (virtual)) 0x0054F390 on `this` (the non-inline "follow the road path", `(const
   frame-time record&, bool avoid obstacles, int look-ahead)`) with (time, `false`, 5 — the file's `static const
   int` flee look-ahead).
3. A local **`unsigned int`** path size `=` the road path's size.
4. `if` (closest waypoint `==` path size `- 2`) — a block:
   1. A local `const` vector reference **position** `=` the vehicle's position; a local `int` **closest** `=`
      the closest waypoint; then, uninitialised and each in its own declaration, float **distance**, vector
      **closest point**, float **distance along**.
   2. 0x0054D110 with (position, 0, closest, distance, closest point, distance along).
   3. `if` (closest point's out-of-line "equals within a tolerance" (0x00660770) with (path element [path size
      `- 1`]'s position, 0.01f (pushed as 0x3C23D70A))): closest waypoint `= 0`.
5. 0x0054C2B0 on `this` (the non-inline "call the arrive-at-waypoint callbacks", `(int old, int new)`) with
   (old closest, closest waypoint).

## A.12 0x0054C370: check for crash collisions (514 bytes)

`bool (void)`, non-virtual.

1. A local `bool` **crashed** `= false`. (Debug-only statics come first in the material; compiled out.)
2. A local spawn type (uninitialised); a local `GameSimObject*` **target** `=` the inline "get engage target"
   with it (A.0).
3. A local `const` reference **collision** `=` the engine vehicle's object-collision state (an embedded record
   at engine +0x88; inline getter). A local `const` engine-vehicle pointer **other** `=` 0x004DE6E0 on it (the
   record's non-inline "other vehicle").
4. `if` (collision's "was in collision" bit-field (record +0x78, bit 1) `&&` other `&&` (other's
   player-controlled flag (+0x5BA) `||` 0x004D1690 on other (its non-inline "game object") `==` target) `&&`
   0x004D08A0 on other (its non-inline "AI state type") `!=` 2) — a block:
   1. A local vector **other velocity** `=` collision's previous other-vehicle velocity (record +0x5C).
   2. Two function-scope `const static float`s, 5.0f and 25.0f (folded). A local float **stun collision** `=`
      25.0f `*` the stun impact scale (+0x124); a local float **impact** `=` collision's previous normal speed
      (record +0x70) `+` its previous tangential speed (record +0x6C).
   3. `if` (other velocity's inline squared magnitude `>` the math library's inline square of 5.0f (folded to
      25.0, 0x007495F0) `&&` collision's previous normal (record +0x44) inline dot other velocity `> 0.0f` `&&`
      impact `>` stun collision) — a block:
      1. A local float **largest** `=` 25.0f `*` the stun impact scale `*` 1.75f (the game multiplies the
         scale by 43.75, 0x0074610C: the compiler folds the two constants).
      2. impact `=` the math library's minimum (largest, impact) — here **not** expanded: the template's
         instance 0x004029D0 (`__cdecl`? no: a plain function taking two `const float&` and returning float;
         the game pushes the address of impact, then the address of largest, and cleans 8 bytes).
      3. A local float **minimum stun** `=` the maximum template 0x004029F0 with (collision stun time (+0x120)
         `/ 3.0f`, 1.0f) — both arguments are temporaries (the game stores 1.0f in a stack slot).
      4. A local float **factor** `=` (impact `-` stun collision) `/` (largest `-` stun collision).
      5. A local float **stun time** `=` ((collision stun time `-` minimum stun) `*` factor) `+` minimum stun.
      6. The crashed-controls time (+0x11C) `=` stun time.
      7. `if` (the inline state getter `!= 8` `&&` the state getter `!= 9`): state before crashing (+0xAC) `=`
         the state; `if` (0x004444E0 on the vehicle with 0x21 — the script object's non-inline "is the script
         callback defined", the "on vehicle stun" enumerator): 0x00492520 (the console's `__cdecl` variadic
         "execute", `(ScriptObject*, int argc, const char* …)`) with (the vehicle cast to `ScriptObject*`, 1,
         "OnVehicleStun" (0x0073A384)).
      8. "Set the car-AI state" with 8 (expanded by the compiler, see A.8: `if` state `== 2`, state before
         crashing `= 2` and crashed-controls time `= 8.0f`; then state `= 8`, the two timers `= 0`).
      9. crashed `= true`.
5. `return` crashed.

## A.13 0x0054DAC0: initialise the vehicle members (slot 37, 707 bytes)

`void (void)`, virtual.

1. A local `WheeledVehicleObject*` **car** `=` a `static_cast` of `LookUpHandle` (0x00443A00) of the vehicle
   id (+0x20) (in the source the script object's static "find" by id).
2. A local **active** pointer `=` 0x00636650 on car (the active-object template getter; the result is the
   active wheeled vehicle).
3. Vehicle (+0x94) `=` car; engine vehicle (+0x98) `=` 0x00636740 on car (its non-inline "engine vehicle"
   getter); wheeled engine (+0x9C) `=` the address of the active object's embedded wheeled engine (active
   +0x67C; inline getter); intention (+0xA0) `=` the address of that engine's intention (engine +0x08; inline
   getter returning a reference). Obstacle directly ahead (+0x170) `= false`; scream bit `= false`.
4. A local `const` pointer **attributes** `=` 0x004C6B90 on the wheeled engine (its physics attributes); a
   local `const float` **maximum speed** `=` attributes' fourth-gear speed (+0x1C) `/ 3.6f`.
5. Two function-scope `const static` values, 145.0f and the `int` 75 (folded). `if` (maximum speed `>=` 145.0f
   (0x00746154) `&&` 0x00401330 (0, 100) — the math library's `__cdecl` "random unsigned in a range" — `>` 75
   (an unsigned compare)): speed variance (+0x108) `=` the file's `const static float` 15.0f.
6. A local pointer **spawn data** `=` the address of car's embedded intersection-spawn record (car +0xEC;
   inline getter). The record: +0x00 nav mesh pointer, +0x04 initial speed (float), +0x08 and +0x0C two
   intersection indices (`int`), +0x10 first step cell (`int`), +0x14 lane number (`int`). Its inline "is
   valid": mesh not null `&&` the three indices `>= 0`.
7. `if` (spawn data's "is valid" `&&` 0x0044ED80 (mesh) — the path manager's `__cdecl` static "is the nav
   mesh loaded"):
   1. A local `int` **lane** `=` spawn data's lane number (an assert follows, compiled out).
   2. Road path "clear" (default `false`); closest waypoint `= 0`.
   3. 0x0044C320 on the mesh (its "build a smooth path to a connected intersection") with (the road path,
      the two intersection indices, the first step cell): the game pushes only the low byte of each index and
      the low word of the cell, so those parameters are 8-, 8- and 16-bit types; a fifth parameter defaults to
      `true` (the game pushes 1).
   4. `if` (`!` the road path is valid): a local pointer `=` the `HUDCallout2` class's inline "get instance"
      (the static at 0x00829E88); `if` (it): 0x005D8470 on it with (1 — the "statement" callout type,
      "INVALID ROAD PATH" (0x00746140)). (An assert follows; compiled out.)
   5. `if` (the road path is valid `&&` its size `> 1`):
      1. 0x0044D580 on the road path ("shift to lane") with lane — passed **by reference** (the game pushes the
         local's address).
      2. A local `int` = the path's size (never used; no code).
      3. Two floats in one declaration, a vector closest point, closest waypoint `= 0`, then 0x0054D110 with
         (car's position (+0x64), the size, closest waypoint, distance, closest point, distance along). (An
         assert follows.)
      4. The headed intersection (+0xA4) `= NULL` — the pointer type's non-inline assignment 0x004BF5B0.
      5. `if` (0x0044D460 on the road path — its non-inline "is a valid street"): headed intersection `=`
         0x00449190 on the path's end nav mesh (an inline getter: the nav mesh of the element at the path's
         size `- 1`, the subtraction done in the `short` type) with the path's end intersection (the `int` at
         path +0x28, inline getter) — the mesh's non-inline "controlled intersection" — assigned through
         0x0055F0E0 (the pointer type's assignment taking the `IntersectionObject*` itself; a different
         overload from the `NULL` one).
   6. `else`: clear (default); closest waypoint `= 0`.
8. `else if` (car `&&` state `==` 6 `&&` `!` the road path is valid): clear; closest waypoint `= 0`; a local
   `bool` `= false`, then `=` 0x0044EE00 (the path manager's `__cdecl` "find a non-generic spawn position" with
   (car's position (+0x64), car's direction (+0x54), the road path, and a fourth parameter defaulting to
   `true`)); then an `if` on it whose body only declares an unused `int` (no code).
9. `if` (spawn data `&&` its initial speed `> 0.0f`) — the null test is dropped by the compiler (the record
   is embedded):
   1. A local vector **velocity** `=` the vehicle member's (+0x94) direction (+0x54); velocity `*=` initial
      speed (the vector type's inline compound multiply).
   2. `if` (the engine vehicle's rigid body (engine +0x28, inline getter)): 0x006C81F0 on the rigid body with
      velocity (its "set linear velocity"); then 0x006C8230 on the rigid body (getter called again) with a
      temporary vector (0, 0, 0) ("set angular velocity").
10. 0x0054D010 (calculate the lowest speed cap). (A debug check follows.)

---------------------------------------------------------------------------------------------------

# Part B: `AIBehavior` (three functions)

`AIBehavior` derives from `ScriptObject` and, second, from a line-of-sight listener interface (multiple
inheritance). Members used below (offsets in the behaviour):

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x084 | script handle (read with `LookUpHandle`) | the owner character |
| +0x09C | pointer | the engine path object of the move-to request |
| +0x0A0 | `bool` | the "move away from a position" record's active flag (first member of an embedded record) |
| +0x0DC | vector | move-to destination |
| +0x0E8 | vector | last path-search destination |
| +0x0F4, +0x0F8 | pointers | move-to-complete callback and its user data |
| +0x1FC | 16-byte engine "smart position" record | the aim location |
| +0x2AC | `AICoverState` (Part C), embedded | the cover state |
| +0x548 | 8-bit counter | times the path was adjusted for collision |
| +0x549 | `bool` | moving to a destination |
| +0x54C | `bool` | path request being processed |
| +0x54E | `bool` | the move request came from a task |
| +0x551 | `bool` | path finding failed |
| +0x555 | `bool` | the aim request came from a task |
| +0x556 | `bool` | use the aim location |

The "smart position" record (engine AI gadget class, not in the material): +0x00 a kind (`int`; 0 = a fixed
position), +0x04 a vector, +0x10 an object id (`unsigned int`). Its constructor from a vector is inline (kind 0,
the vector, id 0) and its assignment copies the four dwords.

## B.1 0x004FE3E0: script "aim at" (repository name `AIBehavior::AimAt`; 91 bytes, `ret 0xC`)

`void (vector location)` — the vector **by value** (12 bytes on the stack). Non-virtual. This is the member
bound to the script method "AimAt"; the behaviour's real aim member takes `(const smart-position&, bool
task request = true)`.

One statement: the aim member (non-inline in the source, defined earlier in the file; expanded here) with
(location — converted to a temporary smart position by its inline constructor from a vector —, `true`).

The aim member's body: `if` (`!` task request `&&` the aim-from-task flag (+0x555)) `return;` (folded away for
`true`); aim-from-task flag `=` task request; use-aim-location (+0x556) `= true`; aim location (+0x1FC) `=` the
smart position. The game stores the temporary's vector into a stack copy first, then the two flags, then the
four dwords (kind 0, x, y, z, id 0) into +0x1FC … +0x20C: that is the compiler's.

## B.2 0x004FEE50: set the stimulus table (repository name `AIBehavior::SetStimulusTable`; 58 bytes, `ret 8`)

`void (unsigned int table id, bool suppress override table = false)`, non-virtual.

One statement: 0x004FA8F0 on `this` (the non-inline "set the stimulus table from a pointer", `(table pointer,
bool)`) with (an engine find-by-id template for the `AIStimulusTable` class applied to table id, suppress).

The template (engine, not in the material) expands to: 0x00443A30 (`__cdecl`, the script object's "find by
id" with (id, 0) — its second parameter is a default) and then `dynamic_cast` to `AIStimulusTable*` (the
game's `__RTDynamicCast` 0x007027CC with source descriptor 0x007B8C70 (`ScriptObject`) and target descriptor
0x007C8C24).

## B.3 0x004FB480: stop (repository name `AIBehavior::Stop`; 202 bytes, `ret 8`)

`void (bool task request = true, bool stand still = false)`, non-virtual.

`if` (`!` the move-from-task flag (+0x54E) `||` task request `||` stand still) — a block:

1. The non-inline "cancel the move-to" member (defined earlier in the file, `(process-data pointer, move-to
   status)`) with (`NULL`, the "succeeded" enumerator). Expanded here; its body, in order:
   1. moving to a destination (+0x549) `= false`; path finding failed (+0x551) `= false`; path processing
      (+0x54C) `= false`; callback (+0xF4) `= NULL`; callback data (+0xF8) `= NULL`.
   2. `if` (0x0044CBF0 on the path object (+0x9C) — its non-inline "is pending"): 0x0044F8E0 (the path
      manager's `__cdecl` static "delete all path requests") with the path object.
   3. `if` (process data) its move vector's clear — folded away (`NULL`).
   4. `if` (status `==` succeeded) — always true here: the move destination's (+0xDC) inline clear; the last
      path-search destination's (+0xE8) inline clear; the collision-adjustment counter (+0x548) `= 0`. The
      vector type's inline clear stores z, y, x in that order.
2. The move-away record's active flag (+0xA0) `= false`.
3. The last path-search destination's inline three-float set with (−1000.0f, −1000.0f, −1000.0f) (0xC47A0000
   each; it overwrites the zeros of step 1.4 — keep both).
4. `if` (stand still) move-from-task flag `=` task request; `else` move-from-task flag `= false`. (The
   compiler makes this branch-free: `neg; sbb; and`.)
5. 0x00509EF0 on the cover state (+0x2AC) — `AICoverState`'s non-inline "notify stop" (already matched).

---------------------------------------------------------------------------------------------------

# Part C: `AICoverState` (vtable 0x0073EFD8) and three `CoverObject` members tagged with it

## C.0 Layout

`AICoverState` derives from the engine's state-machine class (vtable 0x0073B934; its members take +0x04 …
+0x0F; its "get state" is the non-inline 0x00673C00, which the repository names `RefCounted::GetRefCount`
because the code is identical — it returns the `int` at +0x04). The class's inline "get state" is that call
with a `static_cast` to the cover-state enumeration: 0 not in cover, 1 finding a path to cover, 2 moving to
cover, 3 in cover, 4 in cover and shooting.

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x10 | `AIBehavior*` | the owner behaviour |
| +0x14 | pointer | the behaviour's per-frame process data (its float +0xE4 is the maximum weapon range) |
| +0x18 | script-object pointer to a `CoverObject` (4 bytes, holds an id; converting it to the pointer is `LookUpHandle`) | the cover object |
| +0x1C | vector | line-of-sight offset |
| +0x28, +0x2C, +0x30 | float | in-cover timer, state timer, time the target has not been in the shooting area |
| +0x34, +0x38, +0x3C | `unsigned int` | don't use cover until, don't change cover until, respond to the taunt at (−1 = never) |
| +0x40 … +0x49 | ten `bool`s | can use cover, task request, move-to was a task request, cover object from a task, shoot animation complete, has a cover request, has found cover once, surprised, taunted, shot or near miss |

The behaviour's owner character is a script handle at behaviour +0x84 (read with `LookUpHandle`; in the
material the cover state reads it directly, as a friend).

## C.1 0x0050A090: destructor (121 bytes)

Virtual. Body:

1. A local `CharacterObject*` **me** `=` the owner behaviour's (+0x10) character handle (+0x84) converted to
   the pointer (`LookUpHandle`). (An assert follows; compiled out.)
2. A local cover-object pointer `=` the cover-object member converted to its pointer (`LookUpHandle` of
   +0x18).
3. `if` (it): 0x0051BF50 on it with me (`CoverObject`'s "vacate"); then 0x0051BFE0 on it with me ("unreserve").

The vtable stores (0x0073EFD8 first, the base's 0x0073B934 last — the base destructor is inline and empty) and
the exception frame (handler 0x00710C08, state 0) are the compiler's.

## C.2 0x0050A2B0: request a cover animation (108 bytes, `ret 8`)

`unsigned int (CoverObject* cover, const pure3d-name& name)`, non-virtual.

1. A local `CharacterObject*` **me** `=` `LookUpHandle` of the behaviour's character handle (as C.1).
2. A local pointer **animation** `=` 0x00571640 on me (the character's non-inline "character animation"
   getter).
3. `if` (cover): animation's inline "set the desired position for retargeting" (stores a vector at animation
   +0x1CC … +0x1D4) with 0x0051C330 on cover (`CoverObject`'s "character target", returns the vector **by
   value**; the temporary is copied by three dword moves).
4. A local `unsigned int` **request** `=` `CharacterObject::PlayAnimation` (0x00576FC0) on me with (name, the
   class-static `int` "action priority" at 0x007CF5B0 (read from memory), and the third parameter left to its
   default `false`).
5. `return` request.

## C.3 0x0050A110: should leave cover (406 bytes, `ret 0x18`)

`bool (CharacterObject* me, CoverObject* cover, CharacterObject* target, bool taunted, unsigned int now, float
step)`, non-virtual (the material marks it with a "virtual" comment only).

1. `if` (`!` cover) `return true;`
2. A local state `=` the inline "get state".
3. `if` (state `==` 3 `||` state `==` 4) { `if` (`!` 0x0051BF20 on cover with me ("is occupying")) `return
   true;` } `else` { `if` (`!` 0x0051BFB0 on cover with me ("has a reservation")) `return true;` }.
4. `if` (`!` target) `return true;`
5. `if` (taunted) — a block:
   1. Three local floats: **minimum** `=` the `AIBehavior` class static at 0x007C8BCC (float); **maximum** `=`
      the class static at 0x007C8BD0; **composure** `=` the behaviour's float at +0x7C.
   2. A local float **chance** `=` minimum `+` (1.0f `-` composure) `*` (maximum `-` minimum) (1.0 at
      0x00763FFC).
   3. `if` (0x004C10F0 () (the math library's `__cdecl` "random float in [0, 1)") `<` chance): respond-at
      (+0x3C) `=` now `+ 2000`.
6. `if` (now `>=` respond-at) — unsigned compare:
   1. don't-use-until (+0x34) `=` now `+` the file's `static const unsigned int` 30000.
   2. 0x004F9D60 on the behaviour (its "request a taunt"; one parameter left to its default 0).
   3. 0x00577040 on me (the alert-status setter, SPEC-024) with 5 (the reckless-attack alert-status enumerator; second
      parameter default 0).
   4. respond-at `= -1`; `return true;`
7. A local `const` vector reference **target position** `=` target's position (+0x64).
8. `if` (0x0051C550 on cover with target position (C.5, "is the position too close")) `return true;`
   `else if` (0x0051C170 on cover ("has an associated prop": the union at +0x80 is not 0) `&&` `!` 0x0051C770 on
   cover (C.6)) `return true;`
   `else` — a block:
   1. A local vector **cover position** `=` 0x0051C330 on cover (the character target, by value).
   2. `if` (cover position's out-of-line "squared distance" (0x0044E9A0, `float (const vector&) const`) with
      target position `>` the math library's inline square of the process data's (+0x14) maximum weapon range
      (+0xE4)) `return true;`
   3. `else if` (0x0051C480 on cover with target position (C.4)): not-in-area time (+0x30) `= 0.f`; `return
      false;`
   4. `else`: not-in-area time `+=` step; a function-scope `static const float` 2.0f; `return` (not-in-area
      time `>` it) (2.0 at 0x00764008).

## C.4 0x0051C480: `CoverObject` — is a position inside the cone (198 bytes, `ret 4`)

Tagged `AICoverState` in the repository; it is a `CoverObject` member. `CoverObject` derives from `GameObject`;
its own members: +0x74 a 32-bit bit-field unit (type enum bits 0 … 3, index in the cover manager bits 4 …
10; 0x7F means "not registered"), +0x78 a byte unit (bit 0: the prop is an instance), +0x7C a 32-bit unit
(instance index, 12 bits), +0x80 a union of a prop or instance id and a name key. The cover manager instance is
the static pointer 0x008239E8 (inline "get instance").

`bool (const vector& position) const`.

`if` (the index bits `!=` 0x7F) — a block; `else return false;`:

1. A local `const` vector reference **cover position** `=` the object's position (+0x64).
2. A local vector **direction** `=` the object's "target vector" (non-inline in the source, defined earlier
   in the file, expanded here; its own index test is folded): 0x0051AFC0 on the cover manager with `this`
   (returns the vector by value).
3. A local float **spread cosine** `=` 0x0051B2E0 on the cover manager with `this`.
4. A local vector **to target** `=` position `-` cover position; to target's y `= 0.f`.
5. `if` (to target's inline squared magnitude `<` the math library's epsilon (1e−5, 0x00741048)) `return
   false;`
6. to target's out-of-line "normalise" (0x00660640).
7. A local float **dot** `=` to target's inline dot product with direction; `return` (dot `>` spread cosine).

## C.5 0x0051C550: `CoverObject` — is a position too close (105 bytes, `ret 4`)

`bool (const vector& position) const`.

`if` (index bits `!=` 0x7F): a local `const` vector reference **cover position** `=` the position (+0x64); a
local float **minimum** `=` 0x0051B320 on the cover manager with `this`; a local float **distance** `=` cover
position's "squared distance" with position — **expanded** here (the game computes the three differences
cover − position and the sum of squares inline; in C.3 the same member is called); `return` (distance `<=`
minimum). `else return true;`

## C.6 0x0051C770: `CoverObject` — is the associated prop still giving cover (92 bytes)

`bool (void) const`.

`if` (the prop-is-instance bit):
1. A local instance pointer `=` the object's "instance object" getter (non-inline, expanded; its own bit test
   is folded): `LookUpHandle` of the union (+0x80); the engine's type-safe conversion is a plain cast here.
2. `if` (`!` it) `return false;` `else return` 0x004B1CD0 on the state-prop manager with (the instance, the
   instance index (+0x7C, low 12 bits)). The manager comes from 0x0042A180, its `__cdecl` "get (create on
   first use) the instance" with no arguments; the two arguments are pushed **before** that call (the
   compiler evaluates them first).

`else`:
1. A local `StatePropObject*` `=` the "prop object" getter (expanded: `LookUpHandle` of +0x80).
2. `if` (`!` it) `return false;` `else return` (`StatePropObject::GetStateIndex` (0x00609970) on it `== 0`).

---------------------------------------------------------------------------------------------------

# Part D: `BoatAIBehaviour` (vtable 0x00745E34) and two helpers tagged with it

## D.0 Layout

Base `VehicleAI` (A.0). The vtable has the same 38-slot shape as A.0: slot 30 (+0x78) process (0x0054AE90),
slot 36 (+0x90) the AI state type (0x00548260), slot 37 (+0x94) initialise the vehicle members (0x00548400).

The boat code works with a two-float vector type (the math library's 2-D vector, x then y; 8 bytes; it has an
inline two-float constructor). The water manager's inline static "project to 2-D" takes a `const` vector
reference and returns a 2-D vector **by value** made of the vector's x and **z**.

| Offset | Type | Purpose / initial value |
| :--- | :--- | :--- |
| +0x30 | `BoatObject*` | the boat, `NULL` |
| +0x34 | engine-vehicle pointer | `NULL` |
| +0x38 | pointer | the active boat object, `NULL` |
| +0x3C | pointer | the boat engine, `NULL` |
| +0x40 | `const` pointer to the boat AI tuneables template | `NULL` |
| +0x44 | enum | boat AI state: 0 (none) |
| +0x48 | float | state time 0.0f |
| +0x4C | enum | attack type: −1 (none) |
| +0x50 | enum | attack state: 0 |
| +0x54, +0x58 | float | attack-state time, attack-state time-out: 0.0f |
| +0x5C | 2-D vector | desired position (0, 0) |
| +0x64 | 2-D vector | desired direction (0, 1.0f) |
| +0x6C | 2-D vector | start position (0, 0) |
| +0x74, +0x75 | `bool` | use the desired direction `false`; can use shallow water `true` |
| +0x78, +0x7C, +0x80 | float | desired circling distance 1.0f; maximum cornering 10.0f (0x41200000); crashed timer 0.0f |
| +0x84 | enum | patrol type: 0 (linear) |
| +0x88 | `unsigned int` | defend-target id 0 |
| +0x8C | the boat-path record (D.1), 0xAC bytes | default-constructed |
| +0x138 | script-object pointer to a `PathGroup` (an id; converted with `LookUpHandle`) | override path group, from `NULL` (0x004BF590) |
| +0x13C, +0x140 | `unsigned int` | its version 0, node offset 0 |
| +0x144 | `int` | number of override laps 0 |
| +0x148, +0x149, +0x14A | `bool` | approaching the end of the path, has a defend engage target, world obstacle ahead: `false` |

## D.1 0x0055BB80: the boat path's constructor (48 bytes; tagged `BoatAIBehaviour`, it is the boat path's)

The boat path is a plain class of the water-manager file (no vtable): +0x00 an array of 20 2-D vectors
(0xA0 bytes), +0xA0 node count, +0xA1 start node, +0xA2 locked-node count (three `unsigned char`s), +0xA4 the
locked position (2-D vector). Its default constructor (non-inline, in the water-manager file) has the
initialiser list: the three counts `0`, the locked position from (0.0f, 0.0f); then its body calls its own
"clear" member (non-inline in the source, expanded here): the three counts `= 0` again, then `memset` of the
node array with 0 for 20 `*` the size of a 2-D vector (the compiler's inline `rep stosd` of 0x28 dwords). Its
inline "node count" getter returns the byte as an **`int`**.

## D.2 0x005482E0: constructor (250 bytes, `ret 8`)

`BoatAIBehaviour(const char* name = NULL, allocator = default)`.

1. Base `VehicleAI` with (name, allocator); then the initialiser list in declaration order with the values of
   the table. The boat path is the only member not in the list: it is default-constructed by the out-of-line
   D.1 call, made between the defend-target id and the override path group. The exception frame (handler 0x00713678) holds state 0
   from the vtable store on; the boat path has no destructor.
2. Body: one call to the class's "reset to defaults" (a virtual of the script-object base, defined later in the
   file; called **unqualified** in the constructor, so the compiler binds it statically and expands it): use
   the desired direction (+0x74) `= false`; the inline "set desired speed in km/h" of `VehicleAI` with 230.0f
   (stores 0x43660000 at +0x28; its debug range assert is compiled out); patrol type (+0x84) `= 0`; override laps
   (+0x144) `= 0`. (The game interleaves these stores with the list's.)

## D.3 0x00548400: initialise the vehicle members (slot 37, 233 bytes)

`void (void)`, virtual. (Asserts after each step are compiled out.)

1. Boat (+0x30) `=` `static_cast` of `LookUpHandle` of the vehicle id (+0x20).
2. Engine vehicle (+0x34) `=` 0x00636740 on the boat.
3. Active boat (+0x38) `=` 0x00636650 on the boat (the active-object template getter).
4. Boat engine (+0x3C) `=` the address of the active boat's embedded engine (active +0x660; inline getter).
5. A local `const` template pointer `=` 0x00633DF0 on the active boat (its non-inline "boat template" getter;
   the repository's class tag on that address is wrong).
6. Tuneables (+0x40) `=` a C-style cast (through the vehicle tuneables base type) of the template's AI
   tuneables member — a script-object pointer at template +0xC8, converted with `LookUpHandle`.
7. `if` (`!` tuneables) tuneables `=` 0x0061BD90 () (the boat tuneables template's `static` "default
   template"; the repository's class tag on that address is wrong too).
8. Start position (+0x6C) `=` project to 2-D of the boat's position (+0x64).
9. A local vector **velocity** `=` the boat's direction (+0x54); velocity `*=` the boat's spawn speed (float at
   boat +0xBC, inline getter).
10. 0x006C81F0 on the engine vehicle's rigid body (engine +0x28, inline getter) with velocity; then
    0x006C8230 on the rigid body (getter again) with a temporary vector (0.0f, 0.0f, 0.0f). No null tests.

## D.4 0x005488C0: race (104 bytes, `ret 4`)

`void (float step)`, non-virtual; `step` is not used.

1. A local 2-D vector **position** `=` project to 2-D of the boat's position.
2. `if` (the override path group — the script-object pointer's conversion to `bool`/pointer, i.e.
   `LookUpHandle` of +0x138): 0x0055BDE0 on the boat path (+0x8C) (its "build from a path group": `void
   (PathGroup*, unsigned int version, unsigned int& node offset, int& loop count, const 2-D vector& position)`)
   with (the override path group (converted again: a second `LookUpHandle`), the version (+0x13C), the node
   offset member (+0x140, by reference), the laps member (+0x144, by reference), position).

## D.5 0x0054A140: go to (105 bytes, `ret 4`)

`void (float step)`, non-virtual.

1. World obstacle ahead (+0x14A) `=` 0x00548660 on `this` (the non-inline "check for world collision",
   `bool`).
2. `if` (world obstacle ahead) — re-read from the member: a local `const` reference **state** `=` the engine
   vehicle's motion state; a local vector **steer at** `=` its heads-up heading (engine +0x21C); 0x00548990 on
   `this` (the non-inline "steer at", `(const vector& heading, float speed)`) with (steer at, 0.0f).
3. `else`: 0x005487D0 on `this` (the non-inline "generate a path from the desired position", `bool`; result
   dropped); then `if` (the boat path's node count `> 1` — `int` compare; the game compares the byte at
   +0x12C unsigned) 0x00549E00 on `this` with step (the non-inline "follow the path").

## D.6 0x0054ADF0: patrol (159 bytes, `ret 4`)

`void (float step)`, non-virtual.

1. A local spawn type; a local `GameSimObject*` **target** `=` the inline "get engage target" with it.
2. A local 2-D vector **position** `=` project to 2-D of the boat's position.
3. `if` (target):
   * `if` (attack state (+0x50) `!= 0`) 0x0054AC10 on `this` with step (the non-inline "attack").
   * `else` (an assert comes first; compiled out): `if` ((position `-` project to 2-D of target's position
     (+0x64)) — the 2-D vector's inline subtraction, then its inline squared magnitude — `<` the inline square of
     the tuneables' patrol engage distance (tuneables +0x28)) the same attack call with step.
4. `if` (attack state `== 0`) 0x0054A340 on `this` with (step, the patrol type (+0x84)) (the non-inline
   "patrol helper").

## D.7 0x0054A1B0: defend (393 bytes, `ret 4`)

`void (float step)`, non-virtual. Spawn type 2 is "boat"; a vehicle's type is the `int` at vehicle +0xC8, and 2
is "boat" there too.

1. A local spawn type **engage type**; a local `GameSimObject*` **engage** `=` inline "get engage target" with it
   (0x00559010 with the engage id +0x24).
2. A local spawn type **defend type**; a local `GameSimObject*` **defend** `=` 0x00559010 on `this` with
   (defend type, the defend-target id (+0x88)).
3. `if` (`!` has-defend-engage-target (+0x149)) — a block:
   1. A local `CharacterObject*` **driver** `=` `static_cast` of 0x00637370 (0) on 0x00636650 on the boat.
      (An assert follows.)
   2. A local `GameSet*` **characters** `=` the `CVManager` instance's character set (instance pointer
      0x00822AF8, its +0x40; both inline getters).
   3. A local `int` **count** `=` the set's inline count (the 16-bit count at set +0x38, a `short`).
   4. `for` (`int` i `= 0`; i `<` count; i`++`):
      1. A local `CharacterObject*` **candidate** `=` `static_cast` of the set's inline "script object at"
         (the pointer array at set +0x30, index taken as a `short`).
      2. `if` (0x004FF030 on (0x00574010 on driver — the character's non-inline "AI behaviour" getter) with
         candidate (the behaviour's "is the character an enemy") `&&` 0x005755D0 on candidate (the character's
         non-inline "vehicle" getter) `&&` the vehicle's inline type getter (a second 0x005755D0 call) `== 2`):
         a function-scope `const static float` 120.0f; `if` ((candidate's position `-` the boat's position)'s
         inline squared magnitude `<` the inline square of it (folded: 14400.0 at 0x00745EF0)): `if`
         (0x00549D70 (the class's `static` "number of boats attacking a target", `__cdecl`, one
         `GameSimObject*`) with 0x005755D0 on candidate (third call) `< 1`): `VehicleAI`'s inline "set engage
         target" (it takes a `const unsigned int&`) with candidate's id (+0x10); engage `=` inline "get engage
         target" with engage type; has-defend-engage-target `= true`; `break;`
4. `else if` (has-defend-engage-target `&&` (`!` engage `||` engage type `!= 2`)) has-defend-engage-target `=
   false`. (The flag test is repeated in the source; the compiler drops it.)
5. A local `BoatObject*` **chosen** `= NULL`.
   `if` (has-defend-engage-target `&&` engage type `== 2`) chosen `=` a C-style cast of engage;
   `else if` (defend `&&` defend type `== 2`) chosen `=` a C-style cast of defend.
6. `if` (chosen): 0x005490A0 on `this` (the non-inline "pull alongside", `(float, BoatObject*, escort
   position)`) with (step, chosen, 0x00633E80 on chosen with the boat (D.9)) — all three casts C-style.

## D.8 0x005484F0: check for crash collisions (358 bytes)

`bool (void)`, non-virtual. Same shape as A.12 with these differences:

* the engine vehicle is +0x34 and the store at the end is the crashed timer (+0x80);
* three function-scope `const static float`s, 5.0f, 25.0f and 3.5f (the stun time), all folded;
* a local float **stun collision** `=` 25.0f (no scale); impact as in A.12; the three-part test as in A.12;
* largest `=` 25.0f `*` 1.75f (folded to 43.75, stored in a stack temporary because it is passed by
  reference): impact `=` 0x004029D0 (largest, impact);
* minimum stun `=` 0x004029F0 (3.5f `/ 3.0f`, 1.0f) — both are temporaries (the game stores 0x3F955555 and
  0x3F800000);
* factor `=` (impact `-` stun collision) `/` (largest `-` stun collision) (the compiler multiplies by the
  reciprocal of 18.75 at 0x00745ED0); stun time `=` ((3.5f `-` minimum stun) `*` factor) `+` minimum stun (3.5 at
  0x0074615C);
* crashed timer `=` stun time; crashed `= true`. There is no state change and no script callback.

## D.9 0x00633E80: `BoatObject` — choose an escort position (215 bytes, `ret 4`; tagged `BoatAIBehaviour`)

`int (BoatObject* escort)` — returns the escort-position enumeration: 0 none, 1 front, 2 right, 3 back, 4 left.
The boat's escort-slot record is embedded at boat +0xEC: four `bool`s, front +0xEC, back +0xED, left +0xEE,
right +0xEF.

1. `if` (`!` left `&&` `!` right) — a block:
   1. A local vector **side** `=` the boat's direction (+0x54).
   2. side's inline cross product (in place) with (the boat's position `-` escort's position) (a temporary).
   3. `if` (side.y `> 0.0f`) { right `= true`; `return 2;` } `else` { left `= true`; `return 4;` }
2. `if` (`!` left) { left `= true`; `return 4;` }
3. `if` (`!` right) { right `= true`; `return 2;` }
4. `if` (`!` back) { back `= true`; `return 3;` }
5. `if` (`!` front) { front `= true`; `return 1;` }
6. `return 0;`

---------------------------------------------------------------------------------------------------

# Part E: `GenericVehicleCamera` (vtable 0x0074726C, 45 slots)

## E.0 Layout and conventions

Base `CameraObject` (constructor 0x00561730 `(const char* name, allocator)`; SPEC-021), whose members end at
+0xAC; its +0x10 is the object's id (inline getter) and +0x80 the camera-type enum. Slots used here: 39
(+0x9C) "snap to object" (0x00566E30), 42 (+0xA8) "collision targets" (0x00566C90); slot 4 (+0x10) is "apply
changes" (0x00566D10), slot 8 (+0x20) the pre-simulation update (0x005670B0).

"Find as T" below is the engine's script-object find template (not in the material): 0x00443A30 (`__cdecl`, the
id and a second argument 0 that is a default) followed by `dynamic_cast` from `ScriptObject` (descriptor
0x007B8C70) to T with the game's `__RTDynamicCast` 0x007027CC. T descriptors: `GameObject` 0x007B8C8C,
`VehicleObject` 0x007C9160. The `VehicleObject` instance of the template also exists out of line, at 0x00516360
(`__cdecl`, `(unsigned int id, int = 0)`); where the game calls it rather than expanding it, this page says
so.

A vehicle's template pointer is the vehicle's +0xAC (inline getter). The vehicle template holds three
script-object pointers to camera-property objects at +0xA4, +0xA8, +0xAC (an array indexed by the camera index;
the count constant is 3) and one for the combat camera at +0xB0. Converting such a pointer to the object is
`LookUpHandle` of its id; its `operator!` is the non-inline 0x00566960 (matched; `LookUpHandle(id) == 0`).
Camera properties hold the category properties as a script-object pointer at +0x3C.

| Offset | Type | Purpose / initial value |
| :--- | :--- | :--- |
| +0xAC | embedded inputs record: right stick X, right stick Y (floats), then four `bool`s (forward, reverse, look back, switch camera) | not initialised |
| +0xB8, +0xBC, +0xC0 | float | target-mode lock forward speed 10.0f, follow-forward button time 0.5f, follow minimum speed 5.0f |
| +0xC4 | float | maximum height 0.0f |
| +0xC8 … +0xD8 | float ×5 | current pitch 0, camera distance 5.0f, Y offset 0, pivot shift 0, roll factor 0 |
| +0xDC | `int` | camera index 0 |
| +0xE0 … +0xF4 | float ×6 | polar angles H, V, last H, last V, angular speeds H, V: 0 |
| +0xF8, +0xFC, +0x100 | float | last vehicle heading 0, slow pitch 0, smoothed field of view 60.0f |
| +0x104 | `int` | the snap object's id 0 |
| +0x108 | enum | snap object's vehicle type: 0 invalid, 1 boat, 2 wheeled, 3 airplane |
| +0x10C, +0x118 | vector | smoothed snap velocity and acceleration, (0, 0, 0) |
| +0x124 … +0x130 | float ×4 | roof height, centre height, front distance, rear distance: 0 |
| +0x134, +0x140, +0x14C | vector | last position (0,0,0), last direction **(1.0f, 0, 0)**, saved target (0,0,0) |
| +0x158, +0x15C, +0x160 | float | last roll 0, last zoom factor 1.0f, forward hold time 0 |
| +0x164 … +0x169 | `bool` ×6 | reset, last look-back, last switch-camera, aim hold, backing up, target is a helicopter: `false` |
| +0x16C | `GameSimObject*` | target object `NULL` |
| +0x170 | `bool` | use the fake stick `false` |
| +0x174, +0x178 | float | fake stick X, Y: 0 |
| +0x17C | `bool` | use the static camera `false` |
| +0x180 | `int` | static camera locator −1 |
| +0x184 | vector | static camera offset (0, 0, 0) |
| +0x190 | `bool` | use the static camera target `false` |
| +0x194 | vector | static camera target (0, 0, 0) |

(The two auto-look-back floats of the material exist only in an Xbox build; this build does not have them.)

## E.1 0x005666D0: constructor (442 bytes, `ret 8`)

`GenericVehicleCamera(const char* name = NULL, allocator = default)`. No exception frame.

Base `CameraObject` with (name, allocator); the initialiser list in declaration order with the values of the
table (the inputs record is not in it); body: the camera-type member (+0x80) `=` 2 (the "vehicle camera"
enumerator). Vectors are built by the three-float constructor.

## E.2 0x00566A40: get the tunable data (142 bytes, `ret 8`)

`bool (VehicleObject* vehicle, tunable-data* out)`, non-virtual. The tunable-data record is a private struct of
two pointers: camera properties (+0), category properties (+4).

1. out's camera `= 0`; out's category `= 0`.
2. `if` (`!` vehicle) `return false;` (an assert first; compiled out).
3. A local template pointer `=` vehicle's template (inline). `if` (`!` it) `return false;`
4. A local `bool` **has weapon** `=` (0x00575CE0 on the main character (the static pointer 0x00825A78, inline
   "get main character") `!= NULL`) — the character's non-inline "weapon" getter.
5. `if` (has weapon) out's camera `=` the template's combat camera pointer (+0xB0) converted (`LookUpHandle`).
   `else` { `if` (camera index (+0xDC) `< 0 ||` camera index `>= 3`) `return false;` out's camera `=` the
   template's camera pointer [camera index] converted. } (The game shares one `LookUpHandle` call between the
   two arms.)
6. `if` (`!` out's camera) `return false;`
7. out's category `=` the camera's category pointer (+0x3C) converted. `if` (`!` out's category) `return false;`
8. `return true;` (the compiler folds steps 7–8 into `setne`).

## E.3 0x00566C90: collision targets (slot 42, 125 bytes, `ret 4`)

`int (vector* targets)`, virtual.

1. A local `GameObject*` **snap** `=` find as `GameObject` (expanded) of the snap object id (+0x104).
2. `if` (`!` snap) `return 0;`
3. A local vector **target** `=` snap's position (+0x64).
4. target.y `+=` the roof height (+0x124) `+` 0.5f (0.5 at 0x007644EC). The game computes (y `+` roof height)
   `+` 0.5: the compiler reassociates (it does so elsewhere in this build); write the material's form
   `y += roof + 0.5f` first.
5. targets[0] `=` target; `return 1;`

## E.4 0x00566D40: next camera (135 bytes)

`void (void)`, non-virtual.

1. A local template pointer `= NULL`.
2. A local `VehicleObject*` `=` find as `VehicleObject` (expanded here) of the snap object id; `if` (it) template
   `=` its template (inline).
3. (An assert.) `if` (`!` template) `return;`
4. A local `int` **tries** declared before the loop; `for` (tries `= 1`; tries `<= 3`; tries`++`): camera index
   (+0xDC) `++`; `if` (camera index `>= 3`) camera index `= 0`; `if` (the template's camera pointer [camera index]
   — converted by `LookUpHandle`, used as the condition) `return;`
5. (An assert after the loop; compiled out.)

## E.5 0x00566E30: snap to an object (slot 39, 421 bytes, `ret 4`)

`void (unsigned int id)`, virtual.

1. A local `ScriptObject*` **object** `=` `LookUpHandle` (id) (the script object's static find).
2. A local `GameObject*` **game object** `= dynamic_cast<GameObject*>(object)`.
3. `if` (object `&&` id `!=` the camera's own id (+0x10) `&&` game object) — a block; `else` snap object id
   (+0x104) `= 0`.
4. The block: `if` (snap object id `!=` id) — a block:
   1. snap object id `=` id; the smoothed velocity's inline clear; the smoothed acceleration's inline clear
      (each stores z, y, x); reset (+0x164) `= true`.
   2. vehicle type (+0x108) `= 0`; roof height, centre height, front distance, rear distance `= 0.0f` each.
   3. A local `VehicleObject*` **vehicle** `=` find as `VehicleObject` of id — **called** here (0x00516360 with
      (id, 0)).
   4. `if` (vehicle) — a block:
      1. `if` (`dynamic_cast` to `BoatObject` (target descriptor 0x007BC4DC)) type `= 1`; `else if` (to
         `WheeledVehicleObject`, 0x007BC4F8) type `= 2`; `else if` (to `AirplaneObject`, 0x007BC4BC) type `= 3`.
         The source type of the three casts is `VehicleObject` (0x007C9160).
      2. A local active-vehicle pointer `=` 0x00636650 on the vehicle; a local engine pointer `=` its inline
         engine getter (the address of the embedded engine at active +0x48; the game tests that address for
         zero).
      3. `if` (engine): a local `const` block-attributes pointer `=` 0x004D0B10 on the engine (non-inline);
         `if` (it): roof height `=` its total height (+0x10) `-` its base depth (+0x0C); centre height `=` 0.5f
         `*` total height `-` base depth; front distance `=` its +0x00; rear distance `=` its +0x04.
      4. A local template pointer `=` the vehicle's template (inline). `if` (`!` template `||` `!` the template's
         camera pointer [camera index] — the pointer type's `operator!`, called: 0x00566960 on the address of
         the element) camera index `= 0`.
   5. 0x00566B90 on `this` (the non-inline "reset position").

## E.6 0x00566FF0: apply the right stick (187 bytes, `ret 0xC`)

`bool (float& horizontal, float& vertical, float step)`, non-virtual.

1. `if` (right stick X (+0xAC) `== 0.0f && ` right stick Y (+0xB0) `== 0.0f`) `return false;` (equality tests:
   the game loads the 0.0 constant first and uses `fucompp`).
2. Two local floats **x** `=` stick X, **y** `=` stick Y.
3. `if` (0x00448360 ()) x `= -x;` `if` (0x00448390 ()) y `= -y;` — the option manager's `static` "invert X" and
   "invert Y" (`bool`, no arguments).
4. Two local `const float`s, 180.0f and 90.0f (maximum speeds in degrees per second).
5. Two local floats **control X** `=` the camera-control signed square of x; **control Y** `=` signed square of y
   (the inline of SPEC-024 A.3 step 5: the value times its inline absolute value).
6. horizontal `+=` control X `*` degrees-to-radians (180.0f) `*` step; vertical `+=` control Y `*`
   degrees-to-radians (90.0f) `*` step. The radians are folded (π at 0x00747254, π/2 at 0x00738380) and, as in
   SPEC-024 A.3, the game multiplies by `step` before the folded constant.
7. `return true;`

---------------------------------------------------------------------------------------------------

# Part F: `IntersectionObject` (vtable 0x00746A84)

## F.0 Layout and file statics

Base `GameObject` (constructor 0x00441F90 `(const char* name, allocator)`; members end at +0x74; position at
+0x64). Slot 4 (+0x10) is "apply changes" (0x00559BE0, 1540 bytes, not described), slot 8 (+0x20) the
pre-simulation update (F.4).

| Offset | Type | Purpose / initial value |
| :--- | :--- | :--- |
| +0x74 | vector (public) | extents (15.0f, 0.0f, 15.0f) |
| +0x80 | enum (public) | intersection type: 0 (four-way with lights) |
| +0x84, +0x88 | enum | state, previous state: 0 (off). The state enumeration: 0 off, 1 green, 2 yellow, 3 red |
| +0x8C | script-object pointer to an `InstanceObject` (an id; default constructor inline, stores 0; converted with `LookUpHandle`) | the traffic lights (not in the list) |
| +0x90 | `int` | number of lights 0 |
| +0x94 | vector[4] | corners (not in the list) |
| +0xC4 | the path manager's road-definition record: +0xC4 type (`int`), +0xC8 direction, +0xD4 normal, +0xE0 right-side point (vectors), +0xEC lane count (`int`), +0xF0 lane width (float); 0x34 bytes | not in the list |
| +0xF8 | `short`[4] | light state of each light: 0 green, 1 yellow, 2 red |
| +0x100 | `unsigned int` | instantiated mask 0 |
| +0x104 | float | time until the next change 0.0f |
| +0x108 | `bool` | mapped to the nav mesh's intersection list `false` |
| +0x10C | `char*` | state-prop template name `NULL` |
| +0x110 | nav-mesh pointer | `NULL` |

Size 0x114. The material's initialiser list names the members out of declaration order (previous state, the
mapped flag, the timer, the template name, the type, the light count, the nav mesh, the mask); the compiler
initialises in declaration order, so the order in the list does not matter.

File statics (all dynamically initialised, so the code reads them from memory): three name keys made with the
engine's key function from "red_1" (the red key, 0x0082509C), "red" (the **yellow** key, 0x008250A0) and
"green" (0x008250A4); three class-static `const float` times — green 6.0f (0x008250A8), red 6.0f (0x008250AC),
yellow 3.0f (0x008250B0); an array of three keys (green, yellow, red) at 0x008250B4 indexed by a light state.

The state-prop manager is reached through 0x0042A180 (a `__cdecl` function with no arguments that returns the
manager, creating it on first use); its members used here: 0x004AF7D0 "is instantiated" `bool (InstanceObject*,
int index)` and 0x004B1C20 "set state" `void (InstanceObject*, int index, key, bool immediately = false)`
(`ret 0x10`). The arguments of each call are pushed before the manager getter is called. (0x004B1C20 is
tagged `IntersectionObject` in the repository; it is the state-prop manager's, not in the material.)

## F.1 0x0055A210: constructor (438 bytes, `ret 8`)

`IntersectionObject(const char* name = NULL, allocator = default)`.

1. Base `GameObject` with (name, allocator); the list as in the table. Exception frame (handler 0x00713AA8),
   state 0 after the base.
2. Body, in this order:
   1. Each of the four corners' inline clear (`[0]` … `[3]`).
   2. Light state [0] … [3] `= 0` (four statements).
   3. Road definition: type `= 0` (none); direction, normal and right-side point each inline-cleared; lane
      count `= 0`; lane width `= 0.0f`.
   4. (An assert.) `if` (the file's static script pointer to the intersection set — the static at 0x0082FEF0,
      second word 0x0082FEF4, read through 0x004BF5D0) that pointer's "add object" (virtual +0x74) with `this`
      (the pointer is read again for the call).
   5. The `GameObjectManager` instance (static pointer 0x00822BC4, inline getter) → its update-pre-simulation
      set (its +0x28, inline getter) → "add object" (+0x74) with `this`.
   6. Previous state `= 1`; state `= 2`.
   7. The non-inline "change from the current state" (defined later in the file; expanded here and folded
      for state 2 / previous 1 to a single call): 0x00559600 (F.3) with 3.
   8. Time until next change `=` the math library's inline "random float in a range" with (0.0f, the red time
      (read from 0x008250AC)): the inline calls 0x0042B070 (the randomizer's ranged float, SPEC-024 A.1) on the
      library's global randomizer at 0x00831660.

## F.2 0x00559560: destructor (138 bytes)

Virtual. Body:

1. `if` (the traffic lights pointer — converted, `LookUpHandle` of +0x8C): `ScriptObject::Delete` (0x00444DE0)
   on it (converted again); then the pointer `= NULL` (0x004BF5B0 with 0).
2. Number of lights `= 0`.

The base destructor that follows is 0x00442C20 (the repository names it `GameSetObject::~GameSetObject`; the
code is the base's). Exception frame handler 0x00713AA8, state 0 then −1.

## F.3 0x00559600: change to a state (924 bytes, `ret 4`)

`void (int new state)`, non-virtual.

1. (An assert.) Three function-scope `static` keys (**not** `const`), each its own declaration, initialised by
   the key function 0x006DC230 (`__cdecl`, the text and a second parameter defaulting to 0): "green"
   (0x00746B24 → value 0x00825094, guard bit 0 of 0x00825098), "red" (0x00746B20 → 0x00825090, bit 1), "yellow"
   (0x00746B18 → 0x0082508C, bit 2). They are never used afterwards. Exception-frame states 0, 1, 2 around the
   three constructions (handler 0x00713A87).
2. A `switch` on new state with cases written in the order green (1), yellow (2), red (3) and a `default` that
   breaks:
   * **green**: timer (+0x104) `=` the green time; `if` (the traffic lights pointer, converted): an inner
     `switch` on the number of lights (+0x90) with cases 4, 3, 2, 1 falling through and `default: break`:
     case 4: light state [3] `= 0`, then set state (lights, 3, the green key, `true`); case 3: [2] `= 2`, set
     state (lights, 2, the red key, `true`); case 2: [1] `= 0`, (1, green); case 1: [0] `= 2`, (0, red),
     `break`. Each "lights" argument is the pointer converted again (`LookUpHandle` at every call). The game's
     jump table for this inner switch is at 0x0055998C.
   * **yellow**: timer `=` the yellow time; `if` (lights): `for` (`int` i `=` number of lights `- 1`; i `>= 0`;
     i`--`): `if` (state (+0x84) `== 1 &&` i `% 2 != 0`) { [i] `= 1`; set state (lights, i, the yellow key,
     `true`); } `else if` (state `== 3 &&` i `% 2 == 0`) { the same two statements }.
   * **red**: timer `=` the red time; the same inner switch (jump table 0x0055997C) with the colours swapped:
     [3] red, [2] green, [1] red, [0] green.
3. Previous state (+0x88) `=` state; state `=` new state.

## F.4 0x0055A3D0: pre-simulation update (slot 8, 342 bytes, `ret 4`)

`void (const frame-time record& time)`, virtual.

1. `if` (`!` mapped (+0x108) `&&` nav mesh (+0x110) `== NULL`): a local `unsigned int` index (uninitialised);
   nav mesh `=` 0x0044E3F0 (the path manager's `__cdecl` static "find the nav mesh", `(const vector& position,
   unsigned int& index)`) with (the position (+0x64, inline getter), index); `if` (nav mesh `!= NULL`) mapped
   `=` 0x00449FE0 on the nav mesh with `this` (the nav mesh's "set the controlled intersection", `bool`; tagged
   `IntersectionObject` in the repository but a nav-mesh member, not in the material).
2. `if` (timer `<= 0.0f`) the non-inline "change from the current state" (defined later; expanded here):
   `if` (state `== 1`) F.3 with 2; `else if` (state `== 3`) F.3 with 2; `else if` (state `== 2 &&` previous
   state `== 1`) F.3 with 3; `else` F.3 with 1.
   `else` timer `-=` the record's step (+0x0C).
3. A local `unsigned int` **mask** `= 0`. `for` (`int` i `= 0`; i `<` number of lights; i`++`): mask `+=`
   (is instantiated (lights converted, i) `<<` i) — the `bool` result shifted (the game: `movzx`, `shl` by `cl`).
4. `if` (mask `!=` the instantiated mask (+0x100)) — a block: `for` (`int` i `= 0`; i `<` number of lights;
   i`++`) set state (lights converted, i, the key array (0x008250B4) [light state [i]]) — three arguments, the
   fourth left to its default `false`; then instantiated mask `=` mask.

---------------------------------------------------------------------------------------------------

# Part G: `HUDTapePlayer` (vtable 0x00755024)

## G.0 Layout, statics and the second source file

`HUDTapePlayer` derives from `HUDElement2` (constructor 0x005A37F0 `(const char* name, allocator)`,
destructor 0x005A4720; its members end at +0x64; its byte +0x60 bit 0 is the "update" bit-field) and then
from two interfaces with no data: the data-broker subscriber interface (sub-object +0x64; the tape player's
table for it is 0x00755018) and the generic-scroller interface (sub-object +0x68; table 0x00755000). Their
inline constructors store their own tables 0x0073D484 and 0x0074C860 first; the class's stores overwrite them.

Members (all pointers, in declaration order): +0x6C background, +0x70 left pane, +0x74 right pane, +0x78 tape
pane (layers); +0x7C artist, +0x80 track, +0x84 details, +0x88 add/remove, +0x8C play/stop, +0x90 shuffle
(texts); +0x94 mix background, +0x98 library background (rounded rectangles); +0x9C left sprocket, +0xA0 right
sprocket (sprites); +0xA4 mix menu client, +0xA8 library menu client (menu clients: virtual destructor in
slot 0, "update" `(const frame-time record&)` in slot 1); +0xAC the scroller (slot 0 virtual destructor, slot 1
"update" `(const frame-time record&, int = 0)`); +0xB0 mix scroll bar, +0xB4 library scroll bar (scroll bars:
**non-virtual** destructor, out of line and empty — the game calls the shared empty function 0x005E1BB0 — then
`OperatorDelete`).

Class statics (in the game's data): shuffle `bool` 0x00828954; playing in the car `bool` 0x00828955; play
state `int` 0x00828958 (0 stopped, 1 stopping, 2 just started playing, 3 playing); start a new song when done
stopping `bool` 0x0082895C; current menu client pointer 0x00828960; elapsed time float 0x00828968; current song
index in the mix `int` 0x007D5C90 (initially −1); current mix `int` 0x007D5C94 (initially 14, "none"); should
play `bool` 0x007D5C98 (initially `true`). The mix enumeration: 0 all … 13 library, 14 none.

The virtuals the class adds, in order: slot 60 (+0xF0) play a mix (G.6), 61 (+0xF4) stop `(unsigned int fade
ms = 500, bool reset mix = false, bool play sound = true)`, 62 (+0xF8) is currently playing (inline in the class:
play state `== 3`), 63 (+0xFC) currently playing mix (inline: returns the current-mix static), 64 (+0x100) the
same function again. Slot 44 (+0xB0) activate, 45 (+0xB4) deactivate (G.4), 54 (+0xD8) update (G.5), 59 (+0xEC)
the button handler.

Two of the functions below (G.7, G.8) are in a second source file of the material, an "overlay" file compiled
separately (their addresses lie near 0x005BA000, apart from the rest of the class near 0x005CD000). In the main
file their definitions are commented out.

## G.1 0x005CE6D0: constructor (206 bytes, `ret 8`)

`HUDTapePlayer(const char* name, allocator)` (the allocator defaults to the front-end redirect allocator).

Base `HUDElement2` with (name, allocator); the two interfaces default-constructed; the initialiser list sets
every member above to `NULL` **except the shuffle text (+0x90)**, which is not in it. (The material's list names
the right sprocket before the left one; the order of the list does not matter.) Body: one call, 0x005CE3D0 on
`this` (the non-inline "load the hard-coded mixes"). Exception frame handler 0x00716648, state 0 after the base.

## G.2 0x005CE7D0: destructor (220 bytes)

Virtual. Five blocks, in this order, each `if` (member) { `delete` member; member `= NULL`; }: mix menu client
(+0xA4), mix scroll bar (+0xB0), scroller (+0xAC), library menu client (+0xA8), library scroll bar (+0xB4).
Then the base destructor (compiler's). Handler 0x00716648; state 0 then −1.

## G.3 0x005CE8B0: data-broker notification (68 bytes, `ret 8`)

`void (int key, const post-data* const data)` — the subscriber interface's virtual, overridden by the class; the
compiler gives it `this` = the interface sub-object and subtracts 0x64 itself (write it as a normal override).
The post data's integer value is at +0x08.

`if` (key `==` 0xD5 — "activate the tape player"): the virtual "set activated" (vtable +0x90 of the main
table) with (value `> 0`; its second parameter defaults to `true`, the game pushes 1).
`else if` (key `==` 0x77 — "player in vehicle"): a local `bool` **play** `=` (value `== 0 ? false : true)`;
0x005CD9F0 (G.9) with play.

## G.4 0x005CE040: deactivate (repository name `HUDTapePlayer::DeactivateElement`; slot 45, 206 bytes, `ret 4`)

`bool (bool auto visible)`, virtual.

1. Elapsed-time static `= 0.0f`.
2. Five delete blocks as in G.2 but in the order scroller, mix menu client, mix scroll bar, library menu client,
   library scroll bar.
3. Current-menu-client static `= NULL`; left sprocket `= NULL`; right sprocket `= NULL`.
4. 0x004922D0 (the console's `__cdecl` "evaluate": `(const char* text, then four parameters with defaults 0,
   0, 0, −1)`) with "TP_SetActionMap( false );" (0x00754FD8).
5. `if` (`HUDElement2::DeactivateElement` (0x005A44F0) with auto visible — called qualified) `return true;`
   `return false;`

## G.5 0x005CD7B0: update (slot 54, 244 bytes, `ret 4`)

`void (const frame-time record& time)`, virtual. 0x0049ACB0 is the sound manager's `static bool` "is the tape
player's song active" (no arguments).

1. `if` (`!` 0x0049ACB0 () `&&` play state `== 3`) play a mix (virtual +0xF0) with the current-mix static.
2. A `switch` on the play state, cases written in this order:
   * 2: `if` (0x0049ACB0 ()) play state `= 3`; `break;`
   * 3: `if` (`NULL !=` left sprocket `&& NULL !=` right sprocket) G.7 with time; `break;`
   * 1: `if` (`!` 0x0049ACB0 ()) { play state `= 0`; `if` (start-new-song static) play a mix (virtual) with
     (the enumeration cast of the virtual "currently playing mix" (+0xFC)); } `break;`
   (no `default`).
3. `if` (`!` the update bit (+0x60 bit 0)) `return;`
4. The base class's update, called qualified: 0x005A3990 with time (the repository's name on that address,
   `HUDElement2::ScalarDeletingDestructor`, is wrong: it is `HUDElement2`'s update).
5. `if` (mix menu client) its update (slot 1) with time; `if` (library menu client) the same; `if` (scroller)
   its update with time (the second parameter is its default 0).

## G.6 0x005CE900: play a mix (slot 60, 202 bytes, `ret 4`)

`void (int mix)`, virtual. The mix table is a `char` array [13][108] at +0x0C of the save-game record returned
by the record's `static` "instance" 0x005CD6D0 (a function-local static; the repository's class tag there is
that record's). Every access calls the instance function again.

1. A local `int` **song** (declared without initialiser).
2. `if` (14 `==` mix) mix `= 13;`
3. `if` (shuffle static):
   1. song `= -1;` a local `int` **row** declared; `if` (mix `== 13`) row `= 0`; `else` row `= mix` (the
      compiler makes this branch-free).
   2. `while` (−1 `!=` table [row][song `+ 1`] `&&` song `< 107`) song`++`;
   3. `if` (song `> -1`) song `=` 0x00401330 (0, song) (the random unsigned in a range of A.13).
4. `else`: song `=` the current-song static `+ 1`; row as in 3.1; `if` (song `>= 108 ||` −1 `==` table [row][song])
   song `= 0`.
5. 0x005CE110 on `this` (the non-inline "play a song", `(int mix, int song)`) with (mix, song).
6. current-song static `=` song.

## G.7 0x005BA050: rotate the sprockets (overlay file; 67 bytes, `ret 4`)

`void (const frame-time record& time)`, non-virtual. The record's +0x04 is the step in milliseconds, an
`unsigned int`.

1. A local float **degrees** `=` the milliseconds `*` the overlay file's `static const float` 0.2f (0x007495EC)
   (the unsigned-to-float conversion is the compiler's `fild` plus 2^32 at 0x007310A0 when negative).
2. (Two asserts.) 0x00438270 on the left sprocket (+0x9C) with degrees (the sprite's "rotate about the centre",
   one float); then the same on the right sprocket (+0xA0).

## G.8 0x005BA5E0: play or stop (overlay file; 137 bytes)

`void (void)`, non-virtual. A menu client's selected data index is an inline sum of its +0x28 and +0x38; its
"data at an index" is its virtual +0x20. The tape player's menu-item data: +0x08 mix, +0x0C song index in the text
bible, +0x10 song index in the mix (`int`s).

1. A local data pointer `=` `static_cast` of the current menu client's (static) "data at" with its selected data
   index (inline).
2. Three local `int`s in this order: **bible song** `=` +0x0C, **mix** `=` +0x08, **song** `=` +0x10.
3. Playing-in-car static `= false`.
4. `if` (−1 `==` song `&&` −1 `==` bible song) { `if` (should-play static) play a mix (virtual) with mix; `else`
   stop (virtual +0xF4, all defaults: 500, `false`, `true`); }
   `else` { `if` (should play) 0x005CE110 with (mix, song); `else` stop (defaults); }

## G.9 0x005CD9F0: set playing in the car (188 bytes, `ret 4`)

`void (bool play)`, non-virtual.

1. A local `int` **auto play** `=` `DataBroker`'s get-instance (0x00430570) → its "get as int" (0x00430580) with
   (0xA0, the tape-player-auto key; the second parameter defaults to 0).
2. `if` (play):
   1. A local `int` **mission** `=` `atoi` (the imported C run-time function; `#define _DLL`) of 0x004922D0
      ("GetCurrentMissionGroupID();" (0x00751228)) (defaults as G.4).
   2. `if` (`!` is currently playing (virtual +0xF8) `&&` mission `== 0 &&` auto play `> 0`): playing-in-car
      static `=` play; the class's `static` "set shuffle" with `true` (expanded: a store of 1); play a mix
      (virtual) with (the enumeration cast of the virtual "currently playing mix").
3. `else`: `if` (is currently playing (virtual) `&&` playing-in-car static): playing-in-car `=` play; set shuffle
   `false`; stop (virtual, defaults).

---------------------------------------------------------------------------------------------------

# Part H: `IntimidationHUD`, two functions

Members used (offsets in the HUD): +0xDC meter target (`short`); +0xE0, +0xE2, +0xE4, +0xE6 four `const short`s:
poor start X, poor width, average width, good width; +0xEC an `int`[4] of results indexed by the meter-result
enumeration (0 low, 1 medium, 2 high, 3 fail); +0x414 a pointer to the current intimidation-type record (its
first member is the type `int`; 6 and 7 are the two bomb types); +0x424 `CharacterObject*` the player; +0x4B8 a
script-object pointer to the intimidated character (an id; every use is a `LookUpHandle`).

## H.1 0x005A8800: is it safe to activate (227 bytes)

`bool (void)`, virtual — it overrides `HUDElement2`'s 0x005A41E0 (vtable +0xA8). The character members used:
0x00572C30 "is dead", 0x00572880 "is in a vehicle", 0x00572E30 "is swimming" (non-inline, `bool`), and the inline
"is knocked down" (the `bool` at character +0x165).

`if` (`HUDElement2::sub_005A41E0` (the base's, called qualified)) — a block; after it `return false;`

1. `if` (the character pointer `!= NULL` — the script pointer converted): three single-line tests, each
   converting the pointer again: `if` (it → is dead) `return false;` `if` (→ in a vehicle) `return false;`
   (a knocked-down test is commented out in the material) `if` (→ swimming) `return false;`
2. `if` (`NULL !=` the player): `if` (player → is dead) `return false;` `if` (→ in a vehicle) `return
   false;` `if` (→ knocked down, inline) `return false;` `if` (→ swimming) `return false;`
3. `if` (`NULL ==` the type pointer) `return false;`
4. `if` (type `!= 7 &&` type `!= 6 &&` the character pointer `== NULL` (converted)) `return false;`
5. `return true;`

## H.2 0x005B6050: the meter result (overlay file of the HUD; 169 bytes, `ret 4`)

`int (bool adjusted = false)`, non-virtual.

1. A local `short` **w** `=` the meter target; a local `int` **x** `=` poor start X.
2. `if` (x `>= 0 &&` w `<` x) { `if` (adjusted) `return` results[3]; `return 3;` }
3. `if` (w `>=` x `&&` w `<` (x `+=` poor width)) { `if` (adjusted) `return` results[0]; `return 0;` }
4. `if` (w `>=` x `&&` w `<` (x `+=` average width)) { … results[1]; `return 1;` }
5. `if` (w `>=` x `&&` w `<=` (x `+=` good width)) { … results[2]; `return 2;` }
6. `if` (adjusted) `return` results[2]; `return 2;`

The compound assignments are inside the conditions. Step 5's test has the same outcome either way, so the
compiler keeps only the addition.

---------------------------------------------------------------------------------------------------

# Summary of this round

* **Described: 52 functions.** `CarAIBehavior` 13 (0x00550610, 0x005508D0, 0x0054BEE0, 0x00550DE0, 0x005503E0,
  0x0054D950, 0x0054DA30, 0x0054E4C0, 0x0054CD70, 0x0054EAD0, 0x00551370, 0x0054C370, 0x0054DAC0) with the full
  class layout; `AIBehavior` 3 (0x004FE3E0, 0x004FEE50, 0x004FB480); `AICoverState` 3 (0x0050A090, 0x0050A2B0,
  0x0050A110) and `CoverObject` 3 (0x0051C480, 0x0051C550, 0x0051C770); `BoatAIBehaviour` 7 (0x005482E0,
  0x00548400, 0x005488C0, 0x0054A140, 0x0054ADF0, 0x0054A1B0, 0x005484F0) plus the boat path's constructor
  0x0055BB80 and the boat object's 0x00633E80, with the layout; `GenericVehicleCamera` 6 (0x005666D0, 0x00566A40,
  0x00566C90, 0x00566D40, 0x00566E30, 0x00566FF0) with the layout; `IntersectionObject` 4 (0x0055A210, 0x00559560,
  0x00559600, 0x0055A3D0) with the layout; `HUDTapePlayer` 9 (0x005CE6D0, 0x005CE7D0, 0x005CE8B0, 0x005CE040,
  0x005CD7B0, 0x005CE900, 0x005BA050, 0x005BA5E0, 0x005CD9F0); `IntimidationHUD` 2 (0x005A8800, 0x005B6050).
* **Wrong class tags found:** 0x0051C480 / 0x0051C550 / 0x0051C770 (`CoverObject`), 0x0055BB80 (the boat path),
  0x00633E80 (`BoatObject`), 0x00633DF0 (the active boat's template getter), 0x0061BD90 (the boat tuneables
  template's default), 0x00449FE0 (a nav-mesh member), 0x004B1C20 (the state-prop manager), 0x005CD6D0 (the
  mix save record's instance), 0x00450190 (path manager); repository names that are wrong: 0x005A3990 is
  `HUDElement2`'s update, not its scalar deleting destructor; 0x00673C00 `RefCounted::GetRefCount` is identical
  code shared with the state machine's "get state".
* **Uncertain:** the engine helpers given from the bytes only (the smart-position record of B.1, the find
  template, the container reserve of A.1, the collision record's field meanings in A.12 / D.8, the boat path's
  parameter widths in A.13 step 7.3); E.3's grouping of the roof-height sum (the game adds the roof height to y
  before 0.5); whether the out-of-line minimum / maximum calls of A.12 and D.8 come from a template the compiler
  declined to expand (the material writes them as ordinary calls of the math library's templates). No
  scratch compile was made this round.

---------------------------------------------------------------------------------------------------

# Questions from the implementer

Notes from the writing session (Claude (AI assistant), for RRutherrfordd, 2026-12-10). It took only this page,
SPEC-021/024, the repository and the game's code, and never opened the material.

**Matched (MATCH, every address checked), 45 of 52:** A.1 0x00550610, A.2 0x005508D0, A.3 0x0054BEE0, A.4
0x00550DE0, A.5 0x005503E0, A.6 0x0054D950, A.7 0x0054DA30, A.8 0x0054E4C0, A.11 0x00551370, A.12 0x0054C370, A.13 0x0054DAC0;
B.1 0x004FE3E0, B.2 0x004FEE50, B.3 0x004FB480; C.1 0x0050A090, C.2 0x0050A2B0, C.4 0x0051C480, C.5 0x0051C550,
C.6 0x0051C770; D.1 0x0055BB80, D.2 0x005482E0, D.3 0x00548400, D.4 0x005488C0, D.6 0x0054ADF0; E.1-E.6
(0x005666D0, 0x00566A40, 0x00566C90, 0x00566D40, 0x00566E30, 0x00566FF0); F.1-F.4 (0x0055A210, 0x00559560,
0x00559600, 0x0055A3D0); G.1-G.9 (0x005CE6D0, 0x005CE7D0, 0x005CE8B0, 0x005CE040, 0x005CD7B0,
0x005CE900, 0x005BA050, 0x005BA5E0, 0x005CD9F0); H.1 0x005A8800, H.2 0x005B6050.

**What the bytes needed beyond the page:**

1. A.6: the vocal-request record is 0x2C bytes with the name string 0xC bytes, so the priority is at **+0x0C**
   and the handling at **+0x28** (the page's +0x10 and +0x2C are 4 too far). The name member's type is a class
   derived from the name string (0x006EB7A0 / 0x006EBBD0) whose destructor is inline; the compiler's
   out-of-line copy of it is the 5-byte jump at 0x00427200, which the unwind code calls (named
   `Class_00427200` here). The assignment is written `request.m_Name = sample;` (the implicit conversion
   builds the temporary); an explicit temporary reuses `eax` instead of reloading its address. The "driver"
   getter keeps the active object in a local first (`ActiveVehicleObject* active = ...; return
   active->sub_00637370(0);`).
2. A.1/A.2: the race path's inline destructor calls `OperatorDelete` declared `throw()` (no state change
   around it); the plain `delete` of the data pointer adds one. The three 0x004BF590 members are built through an
   inline constructor that forwards to the out-of-line one (SPEC-024 notes, item 9). The bit-fields are
   initialised in the list.
3. A.12 matched as the page says; A.9 needs the minimum to take `const float&`.
4. B.1: the vector type has a user-written `operator=`; that gives the stack copy of the temporary. B.2: the
   find template keeps the found object in a local before the `dynamic_cast`.
5. C.1/C.2: the behaviour's character handle is a script-object pointer class with an inline conversion
   operator (the game forms the member's address, then reads it); the retarget store needs the vector's
   user `operator=`.
6. C.4: 0x00660640 returns nothing. C.5: the expanded squared distance is `(*this - other).MagnitudeSquared()`
   (a temporary difference); three separate differences give another order of the products.
7. D.6: the math library's square takes `const float&` here.
8. E.6: the absolute value is the bit-mask form on the parameter (SPEC-024 A.3's inline).
9. F.1/F.2: `GameObject` has no destructor of its own: its implicit destructor's out-of-line copy is the jump
   at 0x00442080 (to 0x00442C20), which the unwind code calls. The library's randomizer is a **pointer** at
   0x00831660. The road definition is cleared in the order direction, right-side point, normal, lane width,
   lane count.
10. G.8: the menu client's selected-index getter keeps one addend in a local (`int index = m_Field28; return
    index + m_Field38;`); the one-expression sum adds from memory and needs one register fewer.

**Not matched yet:** A.9 0x0054CD70 (212/218: the `and 0x7FFFFFFF` is scheduled after the `fcomp` in the
game); A.10 0x0054EAD0 (406/417: the game's frame is 12 bytes smaller, the closest point sharing its slot with
the cross-product vector); C.3 0x0050A110 (298/406: the weapon range is read
through an address computed first); D.5 0x0054A140 (83/105: the heading copy's store order); D.7 0x0054A1B0
(389/393: the order of the three products of the squared magnitude); D.8 0x005484F0 (336/358 with the largest stun folded into the divisor: the game's
frame is 8 bytes smaller and its squared magnitude adds z, x, y); D.9 0x00633E80 (202/215: the game keeps one
more difference on the FPU stack in the cross product).
