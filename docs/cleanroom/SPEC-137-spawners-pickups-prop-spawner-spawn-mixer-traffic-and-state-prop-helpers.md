# SPEC-137: cop and pickup spawners, the prop spawner, the spawn mixer's traffic code, the mover and state-prop helpers: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the spawn-object and state-prop
sources and headers, and their script-interface files). Every step was then read again in the PC 1.00.2 game
at the addresses given, and each section says what the game does. No code was compiled for this page;
nothing here is confirmed by a match.

Related pages: [SPEC-116](SPEC-116-spawners-address-manager-trigger-objects-and-spawn-mixer-loaders.md) (the
spawn mixer's loaders, the traffic config loader), [SPEC-115](SPEC-115-templates-character-effects-explosion-state-prop-weapon-and-vehicle-property-records.md),
[SPEC-117](SPEC-117-ground-ocean-markers-effects-sounds-mover-mortar-shotgun-water-lights-and-load-package.md)
(the mover and mortar), [LAYOUT-CopSpawnObject](LAYOUT-CopSpawnObject.md) (the random-number shape).

## The list

Verdict: S = the material has it; N = not in the material (a note from the game); R = already on another page.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x005F4D70 | 255 | `CopSpawnObject` | spawn one cop | S |
| 2 | 0x005F7470 | 114 | `CVLoadObject` | load | S |
| 3 | 0x005F7920 | 83 | `CVLoadObject` | set the "transitional traffic" usage | S |
| 4 | 0x005F9210 | 140 | `GangNestSpawnObject` | how many are left to kill | S |
| 5 | 0x005FCF50 | 407 | `PickupSpawnObject` | spawn a pickup | S |
| 6 | 0x005FD0F0 | 181 | `PickupSpawnObject` (a static member) | spawn a pickup on the ground | S |
| 7 | 0x005FD310 | 141 | `PropSpawnObject` (a static member) | the array of updating prop spawners | S |
| 7 | 0x005FD3A0 | 136 | `PropSpawnObject` (a static member) | the array of saved prop states | S |
| 8 | 0x005FD430 | 280 | `PropSpawnObject` | spawn | S |
| 9 | 0x005FDC10 | 156 | `PropSpawnObject` (not `MetaGameManager`) | loading complete | S |
| 10 | 0x005FEC50 | 424 | script function of the pickup spawner | spawn a pickup from a script | S |
| 11 | 0x005FEE80 | 108 | script field setter of the prop spawner | set the spawn policy | S |
| 12 | 0x006025A0 | 177 | `TrafficConfig` | apply | S |
| 13 | 0x00602930 | 120 | the spawn mixer | take a traffic config off the stack | S |
| 14 | 0x006030A0 | 566 | the spawn mixer | constructor | S |
| 15 | 0x006032E0 | 165 | the spawn mixer | destructor body | S |
| 16 | 0x006033C0 | 120 | the spawn mixer | put a traffic config on the stack | S |
| 17 | 0x00603440 | 237 | the spawn mixer | update the subzone trigger | S |
| 18 | 0x00603740 | 696 | the spawn mixer | update the traffic templates | S |
| 19 | 0x00603A00 | 348 | the spawn mixer | choose the next traffic template | S |
| 20 | 0x00603B60 | 1,895 | the spawn mixer | update the templates of one kind | S |
| 21 | 0x006042D0 | 65 | the spawn mixer | update | S |
| 22 | 0x006044A0 | 101 | script field setter of `SpawnObject` | set the clean-up policy | S |
| 23 | 0x006054B0 | 178 | `WorldAmbienceSpawnObject` | time-of-day multipliers from a vector | S |
| 24 | 0x00605690 | 102 | `WorldAmbienceSpawnObject` | must resources be loaded at a centre | S |
| 25 | 0x00605F70 | 253 | `ExplosionObject` | start an explosion | S |
| 26 | 0x00606720 | 396 | `GameObjectMover` | follow a path | S |
| 27 | 0x006068B0 | 319 | engine array (not a game-object class) | insert into a 28-byte-element array | N |
| 28 | 0x006069F0 | 129 | `GameObjectMover` | attach an object | S |
| 29 | 0x00606D60 | 257 | `MortarObject` | fire | S |
| 30 | 0x006099E0 | 76 | `StatePropObject` | post a health change | S |
| 31 | 0x00609C40 | 131 | `StatePropObject` (a static member) | the state prop for a collidable | S |
| 32 | 0x0060A400 | 80 | `StatePropObject` | wake-up, before | S |
| 33 | 0x0060A800 | 121 | `StatePropObject` | add health | S |

Counts: 33 S written, 0 S not yet written, 1 N, 0 R.

## 0. Layouts used

- **`CVLoadObject`** (a template the mixer can stream): +4 name, +8 package, +0xC template record, +0x10
  script class, +0x14 a byte history count, +0x15 a byte usage mask (bit 1, value 2, is traffic; bit 7 is
  the NIS usage; 0x40 and up is mission usage), +0x16 low seven bits the load status (0 loaded, 1 not
  loaded, 2 loading), +0x17 bit 0 "transitional traffic" and bits 1–7 a count of traffic uses, +0x18 to
  +0x1E small use counts, +0x1F low four bits the spawn status (0 common, 1 rare, 2 unique) and high four
  bits the spawn type. 0x005F74F0 gives the number of live uses; 0x005F7540 says whether it was used since
  it loaded; 0x005F7A50 unloads; 0x005F7A90 deletes all live instances; 0x005F7980 adds a usage. The
  template record at +0xC has three byte flags the mixer reads in place: +0x3A "has visible instances",
  +0x3B "has instances that cannot be culled", +0x3D "may be removed by force".
- **The spawn mixer** (0xCC bytes, one instance; its pointer is the static at 0x0082C020). Every array
  here is a begin/end/capacity triple of words, 16 bytes with the fourth word unused: +0 the traffic config
  stack, +0x10 the configs, +0x20 the subzone triggers, +0x30 boat indices, +0x40 car indices; +0x50, +0x54,
  +0x58 three words of call-for indices; +0x5C two arrays of load objects (characters, then vehicles);
  +0x7C next traffic template [2]; +0x84 last traffic template [2] (never written by anything on this
  list); +0x8C next driver template; +0x90 next rare/unique template [2]; +0x98 the rare/unique driver
  template; +0x9C the template to recycle [2]; +0xA4 the current subzone trigger; +0xA8 the last config;
  +0xAC the current config; +0xB0 free slots; +0xB4 outstanding load requests [2]; +0xBC a bit mask (one
  bit per kind) of "rare/unique blocked"; +0xC0 a byte "allow visible instances to be removed"; +0xC1 and
  +0xC2 the "transitional traffic active" bytes; +0xC4 and +0xC8 two float eviction timers. "Kind" is 0 for
  characters and 1 for vehicles everywhere below.
- **A traffic config record** (made by the loader on SPEC-116): +8 three arrays of character templates
  (16 bytes apart), +0x38 three arrays of vehicle templates (16 bytes apart), +0x68 and +0x69 two bytes
  passed to the vehicle manager, a day flag, a night flag and a signed priority word (the stack entries
  are 12-byte records: day config, night config, priority).
- **`PickupSpawnObject`**: +0x78 read and +0x7C write pointers of a ring of 8-byte entries (a script handle
  and a bool), +0x80 its first entry and +0x84 one past its last.
- **`PropSpawnObject`**: +0x34 a transform, +0x76 the clean-up policy byte (from `SpawnObject`), +0x78
  name key, +0x7C script class text, +0x80 template type, +0x8C spawn policy (0, 1 or 2), +0x90 a script
  handle to the child, +0x94 a copy of the clean-up policy, +0xA0 a spawn count.
- **`StatePropObject`**: +0xAC a key, +0xC8 a pointer to the engine's health, +0xCC a local health float,
  +0x128 flag word.
- The handle helpers used throughout: look a handle up 0x00443A00, assign 0x004BF5B0, copy 0x00668370;
  find an object by name 0x00444540; find by id 0x00443A30 with (id, 0); the run-time cast 0x007027CC; make
  a key from text 0x006DC230 with (text, 0); heap allocation 0x0043CE20 with (size, heap); plain new
  0x0043CE00 and delete 0x0043CE70; the scoped-heap pair 0x0043C710 / 0x0043C730; the ranged random
  0x00401330 with (low, high), the caller pops; the imports atoi 0x0072F1F0, stricmp 0x0072F244, strtok
  0x0072F1E8, bsearch 0x0072F1D8. Float-to-int is done in place with fistp after the rounding control is
  switched to truncation.

## 1. 0x005F4D70: `CopSpawnObject`, spawn one cop

Arguments: position, direction, a bool "swat". Callee pops 12 bytes; returns a bool.

1. A 28-byte stack record is built by 0x00604320: +0 name, +4 script class text, +0xC template name, +0x10
   weapon text, +0x14 a team text set to the empty text at 0x0072FC64.
2. The weapon text is "WeaponTemplateM16" for swat and "WeaponTemplateColt45" otherwise.
3. Swat: the class text is "Swat". Otherwise the difficulty member is expanded in place: the player's
   reputation level from 0x004317D0 becomes 2 when it is at least 6, 1 when it is at least 3, else 0;
   when the escape state from 0x0063EFF0 equals 3, or the level is 2, the class is "CopHard"; level 1
   gives "Cop"; anything else "CopEasy".
4. The template index comes from 0x005F3B50 (swat) or 0x005F3AF0 (cop). The template name is the text at
   +4 of the pointer stored at this+0xA4 + index×4 (swat) or this+0x7C + index×4.
5. 0x004ED390 on the vehicle/character manager (the pointer at 0x00822AF8) with eight words: this, the
   record, position, direction, 1, 0, 0, 0. Its bool is returned.

## 2. 0x005F7470: `CVLoadObject`, load

1. When the usage byte +0x15 is nonzero, 0x005F7430 is called with it (cdecl, a real call) and the result
   goes to 0x004B6830 on the package at +8 (set the priority).
2. The stream-slot lookup is expanded: a nonzero type nibble (+0x1F masked with 0xF0) selects the vehicle
   slot (static 0x0082BA7C, found once by 0x004B7E80 with the text pointer kept at 0x007DB394, "Vehicles");
   otherwise the character slot (0x0082BA80, text pointer at 0x007DB398, "Characters").
3. 0x004B6920 on the slot with (the package, 0); the 0 is a default argument and is really pushed. The
   tail after the two branches is written twice in the game.

## 3. 0x005F7920: `CVLoadObject`, set the transitional traffic usage (bool)

1. When bit 0 of +0x17 already equals the argument, return.
2. True: 0x005F7980 with 2 (add the traffic usage).
3. False: the "remove usage" member is expanded: when the seven-bit count in bits 1–7 of +0x17 is nonzero
   it goes down by one; then 0x005F7550 refreshes the cached usage.
4. Bit 0 of +0x17 takes the argument.

## 4. 0x005F9210: `GangNestSpawnObject`, how many are left to kill

1. Two sums start at 0: "remaining" and "alive". The spawner array is at +0x30 with a 16-bit count at
   +0x38; the index is a short and the count is kept in a stack slot and read again each pass.
2. For each element: skip it when 0x005FA3D0 is false, when bit 0 of byte +0x77 is clear, or when
   0x005F9F00 is false. Otherwise remaining grows by 0x005F9DD0 minus 0x005F9EE0 (the first is fetched
   first) and alive grows by 0x005F9EF0.
3. The result is remaining plus alive, plus the word at +0x5C when that word is above zero.

## 5. 0x005FCF50: `PickupSpawnObject`, spawn a pickup

Six arguments (template key, script class key, position, direction, pickup value, a sixth that is never
read). This is in ecx; the callee pops 0x1C bytes.

1. Two 64-character local copies are made by 0x006DE9B0: the template text (local at entry −0x80) and the
   script class text (entry −0x40).
2. Ring full test: when the write pointer is at or past the end, the front entry is taken off in place
   (the handle looked up; when live, its slot +0x108, destroy, is called) and the read pointer moves on,
   wrapping to the start.
3. A local matrix: identity 0x006608C0, translation 0x00660C90 with the position, heading 0x00660D10 with
   (the direction, a local up vector 0, 1.0, 0).
4. 0x004AFDB0 with (template, the matrix, 0, 0, 0); the caller pops. On a result: bit 0x04 of +0x1E is
   cleared; 0x00444520 with the name key; 0x00444DB0 with the script class; 0x00609D50 with the value (set
   the pickup value); its slot +0x1C; 0x0065AE30 with this (set the spawner).
5. A local entry: the handle word is first zeroed, the bool is (0x0063ED70 result is nonzero), and the
   handle is assigned. The push is expanded: copy 0x005FCD80 into the write slot, advance and wrap; when the
   write pointer meets the read pointer, the write pointer moves on by (end − begin).
6. The new prop is returned.

## 6. 0x005FD0F0: `PickupSpawnObject`'s static "spawn a pickup on the ground"

1. A local height starts at 0. 0x004251E0 with (position, &height, 1, 1.0); the caller pops. False
   returns null.
2. A local position copies the argument and its y becomes the float 0.2 at 0x007DB580 (an unguarded
   constant) plus the height.
3. The "get the instance" member is expanded: the static at 0x0082BAD8, made when null by heap allocation
   (0x8C, 9) and the constructor 0x005FCDA0 with (0, 0).
4. 0x005FCF50 on it with the arguments passed through and the address of the new position.

## 7. 0x005FD310 and 0x005FD3A0: `PropSpawnObject`'s two static arrays

Both are a function-local static of three words with a guard bit and an exception frame.

- 0x005FD310: guard bit 1 of 0x0082BB20; the words 0x0082BB10 / 14 / 18; memory from 0x006DC390 with
  (9, 0x80); at-exit 0x0072DE50; frame handler 0x0071782D.
- 0x005FD3A0: guard bit 1 of 0x0082BB34; words 0x0082BB24 / 28 / 2C; 0x40 bytes; at-exit 0x0072DE70;
  handler 0x0071784D.
- The material's memory-monitor calls are not in the game.

## 8. 0x005FD430: `PropSpawnObject`, spawn

1. When the child handle +0x90 looks up live, return.
2. 0x004AFDB0 with (the template type +0x80, the transform +0x34, 0, 0, 0).
3. 0x004453D0 with ("name", 0, +0x78). When +0x7C is non-null and its first character is not zero,
   0x004453D0 with ("scriptClass", 0, +0x7C).
4. 0x0065AE30 with this; slot +0x1C; the count +0xA0 goes up by 1 (the register holding 1 is reused).
5. The child's +0x94 takes byte +0x76 sign-extended.
6. When +0x76 is not 1: an 8-byte record from heap allocation (8, 9), +4 zeroed by the expanded
   constructor; +0 takes the hash key at +0xC; its handle is copied from the child. The record goes on the
   array from 0x005FD1F0 with the push expanded. The handle is looked up five times in all.

## 9. 0x005FDC10: `PropSpawnObject`, loading complete

1. The array from 0x005FD1F0 (fetched twice) is searched in place for a record whose key equals +0xC.
2. Found: the handle is copied to +0x90, 0x0065AE30 is called on the child with this, and the child's slot
   +0x4C is called with 0.
3. Not found: when the spawn policy +0x8C is 0 and the count +0xA0 is 0, the function ends with a jump to
   0x005FD430.

## 10. 0x005FEC50: the script "spawn a pickup"

1. The pickup value starts at −1 and is kept in the argument-count slot. With more than seven arguments it
   is atoi of the eighth.
2. With more than six arguments the attach object is found by id, then by name.
3. The second argument is copied into the buffer at 0x007FCDC8 by an expanded string copy; strtok with the
   delimiter text at 0x007DB644 counts its tokens. More than one: the position is 0x004C11A0 on the text.
   Otherwise the object named by it is found (by id, then by name) and the position is its +0x64..+0x6C;
   there is no null test.
4. The push of the third argument is reused as atoi's argument; the direction is 0x004C11A0 on the fourth.
5. The key from 0x006DC230 with (name, 0), then 0x005FD0F0 with seven words; the caller pops 0x1C. The
   material's height local is not in the game.

## 11. 0x005FEE80: `PropSpawnObject`'s spawn-policy setter

1. The key is compared with the statics at 0x0082BB9C (gives 0), 0x0082BBA0 (1) and 0x0082BBA4 (2).
2. Otherwise atoi; the value is kept when it is above −1 and below 3, else 0.
3. The result is stored at +0x8C. The material's assertion and run-time cast are not in the game.

## 12. 0x006025A0: `TrafficConfig`, apply

1. 0x004E8BC0 on the vehicle/character manager with (byte +0x69, byte +0x68).
2. For i from 0 to 2: every template in the character array +8 + i×0x10, then in the vehicle array
   +0x38 + i×0x10, gets 0x005F7980 with 2 and then the low four bits of its +0x1F set to i.

## 13. 0x00602930: the spawn mixer, take a traffic config off the stack (day, night)

Callee pops 8. Returns a bool.

1. The search starts at the first entry, skipping it when its priority is the lowest int (there is no
   empty test first).
2. It keeps the last entry whose day and night configs equal the arguments.
3. Found: the record is deleted, the entries above it move down, and true is returned. Otherwise false.

## 14. 0x006030A0: the spawn mixer's constructor

Exception frame with handler 0x00717A22; states 0, 4, 5 and 6 are used.

1. The five arrays at +0..+0x40 are zeroed; the two-element array of arrays at +0x5C is made by the
   vector constructor 0x0070284D with (this+0x5C, 0x10, 2, 0x006E8960, 0x0055C110).
2. The scalars are zeroed. A scoped heap (9) is opened.
3. Plain new reserves: 0x4EC bytes for +0x5C, 0x268 for +0x6C; the next, rare/unique and recycle words are
   zeroed; then 0xA0 bytes for +0x30, 0x1C8 for +0x40, 0x1E0 for +0x10, 0xA0 for +0x20, 0x10 for +0.
4. The outstanding counts are 0, the transitional bytes false and both timers −1.0. The two "last
   template" words are never written. (The initialise function 0x00603390, not on this list, allocates the
   0xCC bytes from heap 9.)

## 15. 0x006032E0: the spawn mixer's destructor body

The source destructor is empty; this is what the compiler made for the members. Exception frame with
handler 0x00717A64.

1. The vector destructor for the +0x5C pair.
2. Then the arrays at +0x40, +0x30, +0x20, +0x10 and +0, in that order: end is set to begin and a non-null
   begin is deleted. (The terminate function 0x00603580 belongs to this class, not to `CVManager`.)

## 16. 0x006033C0: the spawn mixer, put a traffic config on the stack (day, night, priority)

Callee pops 12.

1. The day and night configs are tested for null first.
2. A 12-byte record from heap allocation (0xC, 9); the result is not tested. It is kept in the day
   argument's slot.
3. The first entry whose priority is greater (signed) gets the record inserted before it by 0x00602C50
   with (that position, the record's address). With none, it is pushed at the end, expanded.

## 17. 0x00603440: the spawn mixer, update the subzone trigger

1. The subzone tag from 0x004B4D60 becomes a key; when the trigger at +0xA4 already matches, return.
2. bsearch with (the key, the +0x20 begin, the count, 4, 0x00602400).
3. When the stack is empty a new 12-byte record goes on with 0x00448670; otherwise, when the front
   priority is above the lowest int, one is inserted at the front.
4. The front gets the lowest-int priority, and its day and night configs from the +0x10 array, indexed by
   the unsigned 16-bit numbers at trigger +8 and +0xA.
5. +0xA4 takes the trigger.

## 18. 0x00603740: the spawn mixer, update the traffic templates (the data record)

Callee pops 4. The data record: +0 kind, +4 loaded-traffic array, +8 / +0xC / +0x10 the not-loaded traffic
arrays for common, rare and unique, +0x14 the unloadable array, +0x18 free slots, +0x1C the rare/unique
count, +0x20 traffic slots. The "work list" below is the common not-loaded array (+8).

1. When the work list is empty and the recycle word for this kind is set, it is cleared.
2. The byte at 0x0082C02C is set to (traffic slots > 3).
3. The work list is sorted by 0x00603650 with (begin, end, count, 0x00602530); the caller pops.
4. The kind's bit goes into +0xBC when the traffic slots are at most 2, and is cleared otherwise.
5. When +0xBC is nonzero (for any kind) a loop of two passes runs over the words at +0x90 and +0x94: a
   non-null template with no live uses is unloaded when it is loaded; when the data kind is 1 the word at
   +0x98 becomes null; then the rare/unique word **of the data kind** (not the one being looked at) is
   cleared. Then go to step 8.
6. Otherwise, with the kind's rare/unique word null: only when the rare/unique count is 0, a random number
   in 0..100 is drawn; for i = 0 and 1 the table at 0x0075CDD8 (2 then 22) is checked against the rare
   then unique array: the first non-empty one whose table value is at least the number gives a random
   index 0..count−1; that template is put at the front of the work list by 0x00602C50 and becomes the
   kind's rare/unique word.
7. With the word set: when its load status is 1 it is put at the front of the work list.
8. Kind 0 only: a non-null +0x98 whose status is 1 is put at the front.
9. Load loop: while the count is below the free slots (the data record's word goes down by one each pass,
   in place) and the work list is not used up: load, and the kind's outstanding count +1. Reaching the end
   of the list returns at once.
10. Unload search over the unloadable array: a usage above 2 stops the search; live uses go on to the next;
    not used since load with a nonzero usage goes on to the next; then a set transitional bit, or being the
    kind's recycle template, picks it and stops; otherwise the first such one is remembered.
11. With a pick: unload it, load the current work-list template, outstanding +1. Only one swap per call.

## 19. 0x00603A00: the spawn mixer, choose the next traffic template (kind, array)

Callee pops 8.

1. Empty array: the next word of the kind is cleared; kind 0 also clears +0x8C. Return.
2. A next word that is still loaded: kind 0 copies it to +0x8C; return. Otherwise it is cleared (and +0x8C
   for kind 0) and the static at 0x0082C024 takes the kind's "last" word.
3. Filter in place: the count is worked out once and written over the array argument's stack slot. Each
   element is taken out (the rest moved down, end minus 4) when it is not loaded, or its status is not
   common, or (the count is above 1 and it is the kind's recycle template). The kind is read back from its
   slot after the move loop.
4. Sort with 0x00603650 and 0x00602570.
5. Non-empty: the front is taken; kind 0 writes it to +0x8C. The limit is the remaining count when that is
   above 1 (unsigned), else 2. When the front's live-use count is below the limit squared (unsigned), or the
   byte +0x33 of the object at 0x008234C8 is set, it becomes the kind's next word.

## 20. 0x00603B60: the spawn mixer, update the templates of one kind (time, kind)

Callee pops 8. Exception frame with handler 0x00717AB5 and 0x7B4 bytes of locals.

1. When the byte at 0x00822C02 is set and the kind is 1, return. When 0x005F73E0 (cdecl) with the kind
   gives null (no stream slot), return.
2. Four local fixed arrays are set up in place, in this order: in-use loaded, loaded traffic, unloadable,
   to-load. Each is 0x10C bytes: begin, end and a capacity 32 entries in. The game copies the 32 words
   after that capacity mark over the storage first (meaningless content). Then exception state 0.
3. The three not-loaded traffic arrays (common, rare, unique) are one array of three of the same type made
   by the vector constructor with (the array, 0x10C, 3, 0x00602C90, 0x004073F0); states 3 then 4.
4. The kind's outstanding count is set to 0. 0x005F73E0 is called again and its byte +0x52 is the slot
   count; the traffic-slot count starts at the same value. Counters at 0: slots used, loads, unloads,
   traffic loading, rare/unique, best history and its template.
5. For each template of the kind (the +0x5C arrays): read the load status, usage, live uses, the type
   nibble and the status nibble.
   - **Loaded**: when the kind's transitional byte is clear and the template's bit 0 of +0x17 is set,
     0x005F7920 with false. When the usage is not 2 and (the usage or the uses is nonzero), traffic slots −1.
     The "traffic type" test is in place: kind 0 accepts type nibbles 0, 1, 2; kind 1 accepts 1 and 2. The
     "traffic usage" test is in place: bit 1 set, or bits 0 and 2 both set. When both pass:
     - a non-common status adds one to the rare/unique count; when it was used since load and has no
       uses, the kind's timer is checked: below 0.0 (0x0072F994) it is set to 10.0; else, when it is at most
       the time's seconds (+0xC of the time argument), the template is unloaded and the next template
       follows at once (no slot counted); else the seconds are subtracted. Used-and-idle not true: the timer
       becomes −1.0.
     - It is added to the loaded-traffic array (expanded, only while below capacity).
     - Usage exactly 2 and used since load: when its history byte +0x14 is above the best (unsigned), it
       becomes the best.
     Then: no uses and not the +0x98 template → the unloadable array; otherwise the in-use array (both
     expanded). Slots used +1.
   - **Loading** (2): when usage bit 1 is set, traffic loading +1 and a non-common status adds one to
     rare/unique. Slots used +1 and the kind's outstanding +1.
   - **Not loaded** (1): usage exactly 2 → the not-loaded traffic array chosen by the status nibble
     (expanded); any other nonzero usage → the to-load array by the growing push 0x00448670.
6. When the template array was not empty and a best template was found while the kind's recycle word is
   0, the recycle word takes it.
7. The to-load array is sorted with 0x00603650 and 0x00602510. Free slots = slot count − slots used. While
   the index is below free slots (free slots going down by one each load) and to-load is not used up: load,
   loads +1.
8. When to-load is used up, go to step 10. The unloadable array is sorted with 0x006024F0. Pairs are taken
   from both: when the to-load usage is greater (unsigned bytes) than the unloadable one, unload that one,
   unloads +1, load the other, loads +1; otherwise stop.
9. When to-load is still not used up: the in-use array is sorted with 0x006024F0 and walked. While the
   to-load usage is greater than the in-use one: it is evicted when the to-load usage has bit 7 set, or
   +0xC0 is set, or (it is not the +0x98 template, template +0x3A is clear, +0x3D is set, and either the
   to-load usage is at least 0x40 or +0x3B is clear). Eviction: 0x005F7A90, unload, unloads +1, load the
   other, loads +1, next to-load. The in-use walk always moves on. The debug message is not in the game.
10. Traffic part, only when byte +0x29 of the vehicle/character manager is set, its byte +0x3BC is clear,
    byte +0x90 of the object at 0x008234F4 (the teleport manager) is clear, and +0xC0 is clear:
    - The data record of section 18 is filled on the stack (kind, the loaded-traffic array, the three
      not-loaded arrays, the unloadable array, free slots, rare/unique, traffic slots).
    - When loads and unloads are both 0 and (free slots above 0, or traffic loading at most 0): section 18
      with the record.
    - Section 19 with the kind and the array read back from the record.
    - When the kind's transitional byte is set: it is cleared when +0xAC is null; otherwise the templates of
      the config's **first array (+8/+0xC) whatever the kind** are counted by "loaded"; the byte is cleared
      when that count is at least the total, or at least 3.
11. The kind's outstanding count grows by the loads. The vector destructor 0x0070290D with (the array,
    0x10C, 3, 0x004073F0) after state 3; the four plain arrays have no destructor.

## 21. 0x006042D0: the spawn mixer, update (time)

Callee pops 4. Section 17, then 0x00602890, then section 20 with (the time, the static kind at 0x0082C030).
The static then becomes (static + 1) signed remainder 2.

## 22. 0x006044A0: `SpawnObject`'s clean-up policy setter

1. atoi of the value, kept as a char in the slot made by pushing ecx.
2. When it is zero, a stricmp loop with a char counter runs over the four texts at 0x007DCD44: "NONE",
   "ON_SPAWNER_DELETE", "ON_MISSION_CLEANUP", "ON_MISSION_FAIL"; a match gives its index.
3. The byte at +0x76 takes the result.

## 23. 0x006054B0: `WorldAmbienceSpawnObject`, time-of-day multipliers from a vector

Callee pops 4. The game's order: y divided by 10 goes to byte +0xB1; z times 10 to +0xB2; then x divided
by 10 to +0xB0. Each float is turned to an integer by the in-place truncating fistp shape.

## 24. 0x00605690: `WorldAmbienceSpawnObject`, must resources be loaded (centre)

1. The difference is the centre minus +0x64.
2. When the distance +0xA4 is below 0.0 (0x0072F994), true.
3. Otherwise the squared length (summed z², x², y² in that order) strictly below the distance squared.

## 25. 0x00605F70: `ExplosionObject`, start an explosion (collidable, scale, id)

Callee pops 12.

1. When the active byte +0x75 is set, return.
2. The source character is found by id and run-time cast.
3. 0x004342F0 on +0x74 with (collidable, scale, id). The object at 0x00822BC4, its +0xC, slot +0x74 with
   this (add).
4. The debug float: the guard is the whole byte 0x0082C048 (no bit test); the value at 0x007DCDF0 is 50.0;
   0x00491F50, then 0x00491A10 with ("gAIExplosionSoundRadius", 6, &value) and 0x00491910 with (the same
   name, a text).
5. The delivery rules are built by value by 0x004FA690 straight into the argument space; a five-word
   position record (0, x, y, z, 0) is on the stack; 0x005084A0 with (0x11, the record, the radius, the
   source, 0, 0, the rules); the caller pops 0x28. The third argument's slot is reused for a pointer.

## 26. 0x00606720: `GameObjectMover`, follow a path (name, closest, loop)

Callee pops 12.

1. The flag byte +0x58 has bit 1 "moving" and bit 2 "loop". The game set is found by name into the handle
   at +0x34; +0x38 becomes −1. With no path, return.
2. The bits are set; 0x00606130 wakes the object.
3. Not "closest": the index is 0. Otherwise, when the handle at +0x28 is live: the count is the 16-bit
   word at set +0x38; the best distance starts at the largest float, kept in the first argument's slot;
   each squared distance is summed z, y, x and must be strictly below.
4. The goal +0x4C..+0x54 is element[(short)index]'s +0x64..+0x6C. No run-time cast.

## 27. 0x006068B0: N

Not in the material; from the game alone: an engine array template's insert for 28-byte elements. When full
it grows through 0x00606290 by the growth step at +0xC; the size is the short at +8, the capacity the short
at +0xA, a high-water short at +0xE.

## 28. 0x006069F0: `GameObjectMover`, attach an object

Callee pops 0x1C. A null object returns. A local entry's handle is assigned; when live, six floats are
copied in; it is inserted with section 27 at the short size +0x44; 0x00606130 wakes the object.

## 29. 0x00606D60: `MortarObject`, fire

1. Slot +8 of +0xA8 (the sound) gives a handle; 0x004A6450 with (that, "fire").
2. The object at 0x00822BC4, its +0x28, slot +0x74 with this (add).
3. From the template +0x12C: +0x184 goes to +0x140, +0x144 becomes 0, +0x17C goes to +0x13C. +0xD0 becomes 0.
4. The static key of "idle" (guard bit 1 of 0x0082C054, value 0x0082C050, frame handler 0x00717C2D).
   0x0060A780 with the key; 0x00609AB0 with 100.0; slot +0x44 with 1; 0x00609DA0 with 1. Return true.

## 30. 0x006099E0: `StatePropObject`, post a health change

When the key +0xAC is not 0xE4: the health is 0x004ACD80 on +0xC8 when that is set, else +0xCC; then
0x00431110 on the result of 0x00430570 with (key, health, 0).

## 31. 0x00609C40: `StatePropObject`'s static "for a collidable" (cdecl, 4 arguments)

1. 0x0041FE70; when not instanced, the out bool is false and [collidable+0x14] is returned.
2. The index 0x0041FEB0 is compared with 0xF00D (read from 0x0073BAA4). The out bool is false.
3. To create: the index is fetched again; 0x004B3980 on 0x0042A180's result; non-null sets the byte
   0x0082CBB3 to 1; null sets the out bool true.

## 32. 0x0060A400: `StatePropObject`, wake-up, before

When bit 0x04 of +0x128 is set: the collision object from 0x004ACDD0 (fetched twice), its +0x2C rigid body
reset by 0x006C8030; 0x0042A180's result +0x2D7C, slot +0x74 with this (add); the bit is cleared.

## 33. 0x0060A800: `StatePropObject`, add health (amount)

Callee pops 4. Current plus amount, clamped in place to 0.0..100.0 (0x0075DF44): within range it stays,
above 100 gives 100, otherwise 0. The result is put in the argument's slot and passed to 0x00609AB0.

## 34. What to check first when building

- Two owners differ from the class map: 0x005FDC10 is `PropSpawnObject`, and 0x00603580 (not on this list)
  is the spawn mixer's terminate, not `CVManager`'s.
- Section 18 step 5 clears the rare/unique word of the data kind inside a loop over both words; section 20
  step 10 reads the config's first array for both kinds. Both are what the game does.
- Sections 5, 8, 16, 20 expand push-backs; section 20 uses the out-of-line push only for the to-load array.
- Default arguments are really pushed in sections 1 (eight words), 2 and 6.
- Statics: sections 7 and 29 have guard bits; section 25 guards on a whole byte; section 6's 0.2 and
  section 19's 0x0082C024 have no guard.
- Stack slots reused: arguments in sections 10, 19, 25, 26, 33; section 16 keeps the record in an
  argument slot.
