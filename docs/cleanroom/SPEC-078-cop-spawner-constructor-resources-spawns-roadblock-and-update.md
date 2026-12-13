# SPEC-078: `CopSpawnObject`: constructor, template resources, the spawn helpers, the roadblock and update

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13.
**Outside material read:** the game-object layer C++ source of this game, in the copy on the contributor's own
computer: the cop spawner's header and source file.
**Checked against:** the PC 1.00.2 game, disassembled from the contributor's `Scarface.exe` 1.00.2 and the
accepted protection-removed copy built as `portal/tools/pc_reference.py` does. Every statement below was read
from the game's own instructions; where the game and the material disagree the page says what the game does
and marks it **the game differs here**.
**Scratch compiles:** none.
**Read first:** LAYOUT-CopSpawnObject (members, the table record, the spawn-data record, the helpers and how
they look when expanded) and SPEC-024 D.1. Members are named by offset, functions by address. "Expanded"
means the source calls a function that the compiler placed inline; "called" means the game has a call to the
address given. At the writing session's request this page is written in sentences; an operator is spelled out
only where its exact form changes the bytes. Quotation marks around a word that looks like an identifier or a
file name mean text stored in the game; around an ordinary word they are this page's own label for a local.

---------------------------------------------------------------------------------------------------

## 0. The nine open functions

| Address | Bytes | What it is | Where |
| :--- | ---: | :--- | :--- |
| 0x005F40C0 | 2,034 | the constructor | §1 |
| 0x005F3690 | 381 | bring the acquired cop templates to a wanted number | §2 |
| 0x005F3810 | 356 | the same for SWAT templates | §2 |
| 0x005F3980 | 356 | the same for DEA templates | §2 |
| 0x005F5020 | 308 | spawn the helicopter | §3 |
| 0x005F4E70 | 431 | spawn one DEA agent out of a van | §4 |
| 0x005F49D0 | 916 | spawn a patrol car or DEA van in traffic | §5 |
| 0x005F5160 | 3,645 | build a roadblock | §6 |
| 0x005F6240 | 4,425 | update (virtual slot 38) | §7 to §9 |

In the material's one source file they come in this order: constructor, update, traffic vehicle, the three
template functions, DEA agent, helicopter, roadblock.

**Shared facts.**

1. The `CVManager` instance is the global pointer 0x00822AF8 (inline getter). On it: 0x004EBB60 "can a
   vehicle be spawned at a position" (a `const` vector reference and a second parameter the source never
   writes; the game pushes 0); 0x004ED160 "can characters be created" (a count and a usage value);
   0x004ED390 "request a character" (this spawner, a pointer to a spawn-data record, a position reference, a
   direction reference, then four parameters the source never writes: the game pushes 1, 0, 0, 0; it returns
   the character or null); 0x004EDDF0 "request a vehicle" (fifteen parameters: the spawn type, this spawner, a
   pointer to a spawn-data record, a position reference, a direction reference, a float speed, a road-path
   pointer, a pointer to an array of passenger spawn-data pointers, the array's count, and six that the source
   never writes, for which the game pushes 0, 0, −1, 0, 0, 0 in parameter order; it returns the vehicle or
   null); 0x004E8800 "enable or disable traffic" (a `bool`); 0x004E9D60 "find a roadblock position" (three
   references: an intersection pointer, a vector, an `int` corner; returns `bool`).
2. The meta-game's static functions (all `__cdecl`, no arguments unless said): 0x0063F710 "visibility is
   enabled" (`bool`); 0x0063EFF0 "escape state" (`int`; this class tests it against 1, 3, 4 and 5);
   0x0063ED90 "a mission is active" (`bool`); 0x0063F090 "cops may spawn during the mission" (`bool`);
   0x0063F7B0 "visibility points" (`int`); 0x0063F050 "visibility is red" (`bool`); 0x0063EFD0 "seconds since
   a cop was last hurt" (float); 0x0063F0F0 "position of the last visibility event" (returns a `const` vector
   reference).
3. The base class's static timer helpers (`__cdecl`): 0x006043C0 "start a timer" (returns the clock as an
   `unsigned int`); 0x006043D0 "has the timer run out" (a pointer to the timer and a float number of seconds;
   `bool`); 0x00604430 "seconds left" (the timer **by value** and a float; returns a float).
4. 0x004317D0 returns the reputation level (`int`, `__cdecl`).
5. Where a function fills several spawn-data records, each field is written with its own assignment of a
   string literal. Two records that get the same literal are two assignments in the source; the game often
   loads the address once and stores it twice.

---------------------------------------------------------------------------------------------------

## 1. 0x005F40C0: the constructor (2,034 bytes; two arguments, a name and an allocator)

The base constructor is called with both arguments. Then come the members of the initialiser list with the
values in the layout page; the game stores them in one run, mostly from a register holding zero, with a
register holding −1 for the four timers and for the waiting roadblock type, and −1.0f for the two floats.
The two bit-field units are cleared by an "and" each before the other stores.

The body, in order:

1. Four loops, each with its own `int` counter declared in the loop. The first runs three times: it clears
   the "acquired" flag of cop template i, then sets its pointer to null (flag first). The second does the same
   for the two SWAT templates, the third for the two DEA templates. The fourth sets the two DEA van pointers
   to null. The game keeps the first three as loops and writes the fourth as two stores.
2. Three calls of the C library's memory-fill on the three `int` arrays (+0x154, +0x17C, +0x190), each with
   the value 0 and the array's own size. The compiler turns them into rows of single stores.
3. A fourth memory-fill on the spawn table, whose size is written as the record's size times ten times five.
   The game does it with a repeated store of 0x96 words.
4. A loop of ten over visibility levels with an inner loop of five over heat levels, storing 0xFFFFFFFF to
   each record's timer.
5. Ten calls of the "set a visibility threshold" member, levels 0 to 9 in order, with the values 100, 250,
   350, 450, 550, 650, 750, 850, 1001 and −1. Then five calls of the "set a heat threshold" member, levels 0
   to 4, with 2000, 4000, 6000, 8000 and 10001. Both members are expanded and their range tests fold away, so
   each call is one store.
6. Fifty calls of the "set one cell of the spawn table" member (SPEC-024 D.15), in row order: visibility 0
   with heats 0 to 4, then visibility 1, and so on. Each is expanded to the four stores of that member (timer
   0xFFFFFFFF, seconds, cops, vehicles); the compiler reorders the stores within a cell in a few places. The
   arguments are in the table below. Every cell passes the same number for cops and for vehicles. A dash
   means "0 cops, 0 vehicles, seconds −1", which is stored as 0xFFFF.

   | Visibility | heat 0 | heat 1 | heat 2 | heat 3 | heat 4 |
   | ---: | :--- | :--- | :--- | :--- | :--- |
   | 0 | – | – | – | – | – |
   | 1 | – | – | 1, 10 s | 1, 10 s | 1, 5 s |
   | 2 | 1, 10 s | 1, 10 s | – | – | 2, 0 s |
   | 3 | – | – | 1, 5 s | 2, 0 s | – |
   | 4 | – | 1, 5 s | – | – | 1, 5 s |
   | 5 | – | – | 2, 0 s | 0, 0 s | – |
   | 6 | – | 1, 0 s | – | – | – |
   | 7 | 1, 0 s | – | – | 1, 5 s | 1, 5 s |
   | 8 | – | – | – | – | – |
   | 9 | 1, 0 s | 2, 0 s | 3, 0 s | 4, 0 s | 5, 0 s |

   The cell for visibility 5, heat 3 is the odd one: no cops and no vehicles, but 0 seconds, not −1.
7. Eight calls of the "extra vehicles for a reputation level" member, levels 1 to 8, each with 0. That member
   stores to the array element "level minus one" when the level is above 0 and at most 8; expanded, they are
   the eight stores of zero to +0x190 … +0x1AC that close the function.

## 2. 0x005F3690, 0x005F3810, 0x005F3980: bring the acquired templates to a wanted number

Three members of one shape, each taking one `int`, the number wanted, and returning nothing. They differ only
in the arrays and counts they use and in the array length:

| Address | For | Length | Pointers | Flags | Loaded count | Acquired count |
| :--- | :--- | ---: | :--- | :--- | :--- | :--- |
| 0x005F3690 | cops | 3 | +0x7C | +0x88 | +0xCC | +0xD0 |
| 0x005F3810 | SWAT | 2 | +0xA4 | +0xAC | +0xD4 | +0xD8 |
| 0x005F3980 | DEA | 2 | +0xB0 | +0xB8 | +0xDC | +0xE0 |

The steps:

1. **Acquire.** A while loop runs as long as the acquired count is below the number wanted. Inside it, a
   local `int` is set from the inline "random unsigned in a range" (expanded; layout page §4) with the low end
   0 and the high end "length minus the acquired count minus one". Then a for loop over the templates: for a
   template whose flag is clear, when the random number is zero the loop adds a spawn usage of 0x20 to that
   template, sets its flag, adds one to the acquired count and leaves the for loop; when the random number is
   not zero it is reduced by one. A template whose flag is set is skipped.
2. **Release.** When the acquired count is above the number wanted, a for loop goes over the templates. A
   template is released when three things hold, tested in this order: its flag is set; the acquired count is
   still above the number wanted; and the template is either not loaded or has no uses (0x005F74F0 returns
   zero). Releasing removes the spawn usage of 0x20, clears the flag and takes one from the acquired count.
   The game runs this loop with a pointer walking the flags and one walking the pointers, counting down from
   the length.
3. **Count.** The loaded count is set to zero; then a for loop adds one for each template whose flag is set
   and which is loaded. The game unrolls this loop into two or three separate tests.

## 3. 0x005F5020: spawn the helicopter (one argument, a `const` vector reference; returns `bool`)

No exception frame. Locals, in declaration order: a `bool` result, false; a vector copy of the argument; a
direction vector built from (0, 0, −1); three spawn-data records, for the vehicle, the driver and the
passenger; later an `int` index and an array of four pointers.

1. After the position is copied, 20.0f is added to its y.
2. The three records are constructed in the order vehicle, driver, passenger.
3. The vehicle's template name is set from the helicopter template's name (+0xBC, then its +0x04), and its
   name to "PoliceHelicopter".
4. The index is the result of the SWAT picker (0x005F3B50). When it is at least zero, three assignments
   follow: the driver's template name from SWAT template [index], then the passenger's template name from the
   same, and then the passenger's template name from the same **a second time**. The game keeps all three,
   reading the template pointer afresh each time.
5. The driver's name is "Swat", its script class "PoliceHelicopterDriver", its weapon "none". The
   passenger's name is "Swat", its script class "PoliceEndGameHelicopterGunner", its weapon
   "WeaponTemplateM240".
6. The local array of four `const` record pointers is initialised with: the driver's record, null, the
   passenger's record, the passenger's record.
7. The vehicle request is made with spawn type 4, this spawner, the vehicle record, the position, the
   direction, the speed 0.0f, a null road path, the array and the count 4. When it returns something, the
   result becomes true.

## 4. 0x005F4E70: spawn one DEA agent out of a van (one argument, the van; returns `bool`)

It has an exception frame (handler 0x0071758D), which exists only for the run-time initialisation of the
function-scope static of step 5.

1. A `bool` result starts false. One spawn-data record is constructed. Its name is "DEA" and its script
   class "Cop".
2. The random helper is **called** (0x00401330) with 0 and 2. When the result is not zero the weapon is
   "WeaponTemplateM16", otherwise "WeaponTemplateShotgun": an if with an else, each arm one assignment.
3. The team is set to the empty string.
4. An `int` index gets the result of the DEA picker (0x005F3BB0). Everything else happens only when it is at
   least zero.
5. The template name is set from DEA template [index]. Two vectors are declared together with no initial
   value, then assigned, the first from the van's position (van +0x64) and the second from its direction
   (van +0x54). A character pointer gets the result of the character request (this, the record, the position,
   the direction). The rest happens only when it is not null.
6. The result becomes true. Then two function-scope statics: a name key, initialised at run time by
   0x006DC190 with "van_enemy_spawn_position" and a second argument of 0 (guard word 0x0082B9E0, bit 0; value
   at 0x0082B9DC), and a non-`const` pointer to the text "exitVanState" (initialised data at 0x007DB368, read
   from memory when used). The guard test and the initialisation come before the two vectors below, in the
   order of the declarations.
7. Two vectors are constructed, (0, 0, 0) and (0, 0, 1). A pointer gets the van's active object
   (0x00636650). When it is not null: 0x006365A0 is called on it with the character's id (character +0x10),
   the key, and the two vectors by reference; 0x00575120 is called on the character with the van's id (van
   +0x10); and 0x00583A20 is called on the object embedded at character +0x2E8 with the animation text and two
   parameters the source does not write (the game pushes 1 and 0).
8. The result is returned.

## 5. 0x005F49D0: spawn a patrol car or DEA van in traffic (position, direction, and a `bool` "DEA"; returns `bool`)

It has an exception frame (handler 0x00717568) for one local `RoadPath`. All locals of the function's top
level, in order: the result, false; a "found" flag, false; a vector copy of the position argument, called the
centre below; two vectors declared together with no initial value, the spawn position and spawn direction; a
`RoadPath` built with no arguments (so with 0x0B and 0x19); a float speed of 14.0f.

1. A function-scope static float, **not** `const`, of 65.0f (initialised data at 0x007DB364, read from
   memory). When visibility is red and 0x005FA4F0 returns true, the found flag becomes true. 0x005FA4F0 is a
   `__cdecl` static of the generic spawner taking the centre by reference, pointers to the spawn position, the
   spawn direction, the road path and the speed, and the static float by value.
2. Otherwise, in a block of its own:
   1. The speed is set to 14.0f again.
   2. A sphere is built from the centre and a radius of 80.0f (a function-scope `const` static, folded). The
      sphere is the centre's three floats followed by the radius.
   3. The found flag is set from 0x0044F940, a `__cdecl` function of the path manager, called with the centre,
      the direction argument, 30.0f, the sphere, the spawn position, the spawn direction, the road path and
      true. The 30.0f is passed by reference through a temporary, like every other argument but the last.
   4. When nothing was found, the function returns false at once.
   5. A camera-manager pointer is read from the global 0x008251A8. A vector copy of the main character's
      position is taken, then a vector of that position minus the spawn position, then a float of its squared
      length (expanded in place).
   6. The function returns false when both of these hold: the camera manager is null, or its current in-game
      camera (0x006024A0, called once for the test and once more for the use) is null, or that camera's
      virtual function at +0x50 says the spawn position is visible; **and** the squared distance is less than
      2500.0f, the folded square of a `const` static 50.0f.
   7. It also returns false when the squared distance is less than 100.0f, the folded square of 10.0f.
3. A `CVManager` pointer is read. When the found flag is set and a vehicle can be spawned at the spawn
   position, a block follows:
   1. Two spawn-data records are constructed, the car's and then the driver's.
   2. When the DEA argument is true: the car's name is "SpawnedDEAVan", its script class "CubeVan" and its
      template name the DEA van template's; the driver's name is "DEA", its script class "Cop", its weapon
      "WeaponTemplateShotgun"; an index comes from the DEA picker, and when it is at least zero the driver's
      template name is DEA template [index]'s, otherwise the function returns false.
   3. Otherwise: the car's name is "SpawnedPoliceCar", its script class "CopTrafficCar", its template name
      the patrol car template's. The difficulty is fetched (0x005F4080); the driver's name is "CopHard" for
      2, "Cop" for 1 and "CopEasy" for anything else, written as an if, an else-if and an else. The driver's
      script class is "Cop" and its weapon "WeaponTemplateColt45". An index comes from the cop picker
      (0x005F3AF0); at least zero sets the driver's template name, otherwise the function returns false.
   4. A local array of one `const` record pointer holds the driver's record. The vehicle request is made with
      spawn type 1, this spawner, the car's record, the spawn position, the spawn direction, the speed, the
      address of the road path, the array and the count 1.
   5. When a vehicle comes back: the result becomes true; the vehicle's "is a police vehicle" bit is set (an
      "or" with 4 on the byte at vehicle +0xE9, an inline setter called with true). When the DEA argument is
      true, a for loop over the two DEA van slots stores the vehicle in the first slot that is null, calls
      0x0063B450 on it (the van's "reset the spawn timer") and leaves the loop.
4. The result is returned. Every early return destroys the road path first.

## 6. 0x005F5160: build a roadblock (an intersection pointer and an `int` corner; returns `bool`)

No exception frame; 0x144 bytes of locals. The function is one long if, else-if, else-if on the waiting
roadblock type, after a common start.

**Common start.**

1. A `bool` result, false. A `const` vector "up" built from (0, 1, 0).
2. Two vectors declared together, the position and the direction. Two `const` vector references to corner
   positions of the intersection: corner [corner] and corner [(corner + 1) modulo 4]. The corner positions
   are an array of vectors at intersection +0x94 (inline accessor); the modulo is signed.
3. The position is worked out with three in-place vector members: it is set to the second corner minus the
   first, scaled by 0.5f, and the first corner is added to it. All three are expanded.
4. The direction is copied from the intersection's direction (+0x54). A float angle is the corner converted
   to float times minus half of π (the game multiplies by −1.5707964, 0x0073BAE0). When the angle is less
   than zero, 0x004BEC90 (`choreo::RotateYVector`, `__cdecl`, an angle and a vector reference) turns the
   direction by it.
5. A local `unsigned int` holds the waiting roadblock type (+0x140).

All the function-scope `const` static vectors below are built at run time under one guard word, 0x0082BA74,
one bit each in declaration order. All the `const` static float angles are folded, together with the inline
degrees-to-radians conversion, into the constants given.

**Type 0: two cars and two cops.**

1. Four static vectors: (−3, 0, −0.5) at 0x0082BA68 (bit 0), (3, 0, 0.5) at 0x0082BA5C (bit 1), (−1, 0, 0.5)
   at 0x0082BA50 (bit 2), (1, 0, 1) at 0x0082BA44 (bit 3): the two car offsets and the two cop offsets. Two
   static angles of −90 and 90 degrees.
2. Two local vectors, both (0, 0, −1); each is turned about y with `choreo::RotateYVector`, the first by
   −π/2 (0xBFC90FDB) and the second by π/2.
3. Six vectors with no initial value, declared in three pairs: the two cop positions, the two car positions,
   the two car directions. A local matrix; it is set to identity (0x006608C0) and its heading is filled from
   the direction and up (0x00660D10).
4. The matrix's "rotate a vector" member (0x00661260, a source reference and a destination pointer) is used
   eight times with position additions in between, in this order: first car direction; second car direction;
   first car offset into the first car position; second car offset into the second car position; the position
   is added to each car position; first cop offset into the first cop position; second cop offset into the
   second cop position; the position is added to each cop position. The additions are the in-place vector
   member, expanded.
5. The `CVManager` pointer is read. Everything else happens only when a vehicle can be spawned at the first
   car position and also at the second.
6. A vehicle pointer is declared with no value. One spawn-data record: name "SpawnedRoadblockCar1", script
   class "CopTrafficCar", template name the patrol car template's. The vehicle request is made with type 1,
   this, the record, the first car position, the first car direction and a null written for the sixth
   argument (it reaches the float speed parameter as zero); the rest are defaults.
7. When a vehicle comes back: the result becomes true, the patrol-car count (+0xE8) goes up by one, and the
   siren is turned on: 0x004D0DC0 with true on the vehicle's engine (0x00636740).
8. The record's name is changed to "SpawnedRoadblockCar2". The vehicle pointer is set to null and then to the
   result of a second request with the second car position and direction. The same three things follow when
   it comes back.
9. When the result is true, a block: an `int` index with no value; a second spawn-data record; the
   difficulty, with the same three names as in §5; script class "Cop"; an `int` reputation level from
   0x004317D0; the weapon is chosen by a conditional expression, "WeaponTemplateShotgun" when the level is at
   least 2 and "WeaponTemplateColt45" otherwise; the index comes from the cop picker and, when at least zero,
   sets the template name.
10. A character request is made with this, the record, the first cop position and the direction. When a
    character comes back, the cop count (+0xE4) goes up by one and two calls are made on the character's AI
    behaviour, which is fetched by 0x00574010 separately for each: 0x004F9D10 (`AIBehavior::SetAllowedToUseCover`)
    with false, and 0x004FA2B0 with the five floats 0, 150, −1, 0, 150.
11. The index is picked again and, when at least zero, sets the template name again. A second character
    request uses the second cop position; the same count and the same two calls follow.

**Type 1: one car, a spike belt and one cop.**

1. Three static vectors: (0, 0, −1) at 0x0082BA38 (bit 4), the belt offset; (7, 0, −2) at 0x0082BA2C (bit
   5), the car offset; (7, 0, 0) at 0x0082BA20 (bit 6), the cop offset. A static angle of −110 degrees.
2. Two local vectors: the car direction (0, 0, −1) and the belt direction (−1, 0, 0). Only the car direction
   is turned, by −1.9198622 (0xBFF5BE0C).
3. Five vectors with no initial value, in three declarations: the cop position; the car position and car
   direction; the belt position and belt direction. A local matrix, set to identity and given the heading as
   before.
4. In order: rotate the car direction; rotate the car offset into the car position and add the position;
   rotate the belt direction; rotate the belt offset into the belt position and add the position; rotate the
   cop offset into the cop position and add the position.
5. A float height with no initial value. When the collision manager's world-height function (0x004251E0,
   called with the belt position, the height by reference, and two defaults the game pushes as 1 and 3.0f)
   returns true, the belt position's y is set to the height.
6. The `CVManager` pointer is read. The material wraps what follows in a test that is always true; the game
   has no test.
7. A vehicle pointer; a spawn-data record with name "SpawnedSpikeBeltCar", script class "CopTrafficCar" and
   the patrol car template's name; one vehicle request with the car position and direction. When it comes
   back: result true, patrol-car count up by one, siren on.
8. When the result is true, a block. A second matrix is set to identity, given a heading from the belt
   direction and up, and given the belt position as its translation (0x00660C90). When the spike-belt member
   (+0x14C) is not null it is deleted (0x00444DE0, `ScriptObject::Delete`) and set to null. The member is then
   set from 0x004AFDB0, a `__cdecl` function called with "spikeBeltA", the second matrix and three defaults
   the game pushes as 1, 0, 0.
9. An `int` index; a second spawn-data record; the difficulty names as before; script class "Cop"; weapon
   "WeaponTemplateShotgun"; the index from the cop picker sets the template name when at least zero. One
   character request with the cop position and the direction; when it comes back, the cop count goes up and
   the same two AI-behaviour calls are made.

**Type 2: a van and four SWAT.**

1. Five static vectors: (−3, 0, −0.5) at 0x0082BA14 (bit 7), the van offset; then four cop offsets, (−1, 0,
   0.5) at 0x0082BA08 (bit 8), (1, 0, 1) at 0x0082B9FC (bit 9), (2, 0, 1) at 0x0082B9F0 (bit 10) and (−2, 0,
   0.5) at 0x0082B9E4 (bit 11). A static angle of −90 degrees.
2. A local van direction (0, 0, −1), turned by −π/2.
3. Four cop positions in one declaration, then the van position, then the van direction, none with an
   initial value. A local matrix as before.
4. In order: rotate the van direction; rotate the van offset into the van position and add the position;
   rotate the four cop offsets into the four cop positions, one after another; then add the position to each
   of the four, in order.
5. The `CVManager` pointer is read. The rest happens only when a vehicle can be spawned at the van position
   and 0x004ED160 says two characters of usage 0x20 can be created.
6. A vehicle pointer; a spawn-data record with name "SpawnedRoadblockVan", script class "CopTraffic" and the
   **DEA van** template's name; one vehicle request. When it comes back: result true, the DEA-van count
   (+0xF0) up by one, siren on.
7. When the result is true, a block: an `int` index; a second spawn-data record with name "Swat", script
   class "Cop" and weapon "WeaponTemplateM16"; the index from the SWAT picker sets the template name when at
   least zero; a character request with the first cop position and the direction; when it comes back the SWAT
   count (+0xF8) goes up and the two AI-behaviour calls are made.
8. That is repeated for the second, third and fourth cop positions. Each repeat begins by assigning the
   name "Swat" again, then picks an index again.

The function returns the result. The game shares one copy of the last character's "count up and two calls"
between the three branches where it can; that is the compiler's doing.

## 7. 0x005F6240: update, part one: gates, templates, the table timers

Virtual slot 38; one argument, a `const` vector reference (the centre); returns nothing. It has an exception
frame (handler 0x007175D0) for the damage record of §8 step 6. It has 0x88 bytes of locals.

1. The function returns at once when visibility is not enabled and the escape state is not 3. It also
   returns at once when a mission is active and cops may not spawn during it.
2. A local `bool`, "reduce", gets "a mission is active" (the function is called again).
3. A local vector gets a copy of the main character's position (the global pointer 0x00825A78, position at
   +0x64).
4. When the "templates found" flag (+0x78) is clear, a block:
   1. The flag is set. The six counts are zeroed in this order: cops acquired, cops loaded, SWAT acquired,
      SWAT loaded, DEA acquired, DEA loaded.
   2. A local buffer of 32 characters. A loop of three: clear cop flag [i]; format "CharTemp_Miami_Cop0%d"
      with i + 1 into the buffer (0x006DE930, taking the buffer, its size, the format and the number); set cop
      pointer [i] to null; set it again from the spawn mixer's lookup (0x006027F0 on the instance at the
      global pointer 0x0082C020, with the buffer and the template type 0 for a character); and when the
      pointer is null, clear the "templates found" flag.
   3. Four pairs of statements, each "clear the flag, then set the pointer from the lookup": SWAT [0] with
      "CharTemp_Swat01", SWAT [1] with "CharTemp_Swat02", DEA [0] with "CharTemp_Dea_Uniform01", DEA [1] with
      "CharTemp_Dea_Uniform02", all with type 0.
   4. Four lookups with type 1 for a vehicle: the patrol car from "PoliceCarTemplate", the SWAT van from
      "swat_vanTemplate", the DEA van from "DEA_vanTemplate", the helicopter from "PoliceHeliTemplate".
   5. One test joined by "or" over eight pointers being null, in this order: SWAT [0], SWAT [1], DEA [0], DEA
      [1], patrol car, SWAT van, DEA van, helicopter. When any is null the "templates found" flag is cleared.
5. When the spike-belt member is not null: a function-scope `const` static float, written as 100 times 100; a
   local float of the squared length of the belt's position (+0x64) minus the main character's position,
   expanded in place; when it is greater than 10000.0f the belt is deleted and the member set to null.
6. Two `const` `int` locals: the visibility points, and the cop heat, which is fetched from the data broker
   (0x00430570 returns the instance, 0x00430580 on it takes the key 0x20 and a second argument of 0).
7. Two function-scope `const` statics, the `int` 10000 and the float 3.0f, both folded. When the heat is at
   least 10000 and the maximum-heat timer (+0x408) is 0xFFFFFFFF, the timer is started.
8. When all four of these hold, tested in this order — the maximum-heat timer has run out after 3.0f
   seconds; the heat is at least 10000; visibility is not red; the main character's health (0x006E51D0, an
   `int`) is above zero — the console's `__cdecl` variadic "execute" 0x00491BF0 is called with the count 1 and
   the text "Indictment".
9. Two `int` locals, the visibility level and the heat level, both −1. A loop of five finds the first heat
   threshold (+0x17C) that is greater than the heat, stores its index in the heat level and stops. A loop of
   ten does the same for the visibility thresholds (+0x154) and the visibility points. The heat loop comes
   first.
10. Two `bool` locals: "heat went up" is true when the heat level is greater than last frame's (+0x130);
    "visibility went up" is true when the visibility level is greater than last frame's (+0x12C). An `int`
    local gets the reputation level.
11. Each level may rise by one step a frame. Two assignments with conditional expressions: when heat went
    up, the heat level becomes last frame's plus one, otherwise it keeps its value; the same for the
    visibility level.
12. A `bool` local "reset" is true when either went up. When it is true, and the timer of the table record
    for the current visibility level and heat level is 0xFFFFFFFF, that timer is started, the record's cop
    count is added to the cops waiting on a timer (+0x10C) and its vehicle count to the vehicles waiting on a
    timer (+0x110). **The source also tests that the record's seconds are at least zero. That member is
    unsigned, so the test is always true and the game has no code for it.** Write the test; it explains why
    the game shows only one condition.
13. A loop over the first nine visibility levels with an inner loop over the five heat levels. A local
    reference names the record. When the record's timer has run out after "seconds plus extra seconds"
    (added as integers and converted to float), a block: two `int` locals take the record's cop count and
    vehicle count; the cops waiting to spawn (+0x100) and the vehicles waiting to spawn (+0x104) go up by
    them; the cops and vehicles waiting on a timer go down by them; the record's extra seconds are set to
    zero.
14. When the cops waiting to spawn, the cops waiting on a timer and the cops out now (+0xE4) are all zero:
    when also the visibility level is at least zero and the escape state is not 5, a loop from zero up to and
    including the visibility level visits the record [i][heat level]: it sets the extra seconds to 5 (a
    function-scope `const` static `unsigned char`), and adds the record's cop and vehicle counts to the two
    "waiting on a timer" members. The source again tests the unsigned seconds against zero inside the loop;
    the game has no code for it.
15. Last frame's visibility points, visibility level and heat level are stored (+0x128, +0x12C, +0x130).

## 8. Update, part two: red visibility

A function-scope `const` static float of 5.0f (the DEA delay) is declared here. A `bool` local "red" gets
"visibility is red". The rest of this part is an if with an else on it.

**When red:**

1. An `int` local "last row" is 9.
2. When visibility was not red last frame (+0x134 clear): the heat level is saved to +0x138, and the timer of
   the record [9][saved heat] is started.
3. A reference names the record [9][saved heat]. When its timer has run out after its seconds plus extra
   seconds: the vehicles waiting to spawn become the record's vehicle count minus the patrol cars out now
   (+0xE8); the cops waiting to spawn become the record's cop count minus the cops out now; the record's
   timer is started again; its extra seconds are zeroed. Vehicles are assigned before cops.
4. **Starting the roadblock timer.** When a roadblock is not allowed yet (bit 0 of +0x13C clear) and either
   visibility was not red last frame or the escape state is 3: a function-scope `const` static float 4.0f;
   the seconds before a roadblock (+0x148) are set to it; when the escape state is not 3, a second reference
   to the same record is made and "seconds left" on its timer, for its seconds plus extra seconds, is added to
   the seconds before a roadblock; the allowed bit is set; the roadblock timer (+0x144) is started. In the
   source the "not red last frame or state 3" pair is written first and "not allowed" second; the game tests
   them in that order.
5. **Deciding on a roadblock.** When a roadblock is allowed and either a type is already waiting (+0x140 at
   least zero) or the roadblock timer has run out after the seconds before a roadblock:
   1. A function-scope `const` static array of five floats, 0.2, 0.3, 0.5, 0.6 and 1.0 (constant data at
      0x0075BAC4). A float local "chance" of 0.0f. When no type is waiting, chance is set from the inline
      random float (layout page §4).
   2. When a type is waiting, or chance is less than the array's entry for the heat level, or the escape
      state is 3, a block:
      * When no type is waiting, a switch on the reputation level picks one. Levels 0, 1 and 2 give type 0.
        Levels 3, 4 and 5 give the inline random unsigned from 0 to 1. Levels 6, 7 and 8 give the inline
        random unsigned from 0 to 2 and, when that came out 0, draw once more from 0 to 2. The default case
        does nothing (an assert, compiled out). The game uses a byte table and a three-entry jump table.
      * An intersection pointer local, null; a vector local with no value; an `int` corner local with no
        value; a `bool` local set from the `CVManager`'s "find a roadblock position" with those three.
      * When a position was found: the roadblock's "acquire resources" member is expanded with a true
        argument. For type 0 or 1 it acquires the patrol car template (layout page §4) and then calls the
        cop function of §2 with 1. For type 2 it acquires the DEA van template and calls the SWAT function of
        §2 with 2. It is written as an if on "type is 0 or type is 1" with an else-if on "type is 2", and the
        numbers are conditional expressions on the argument (1 or 0, 2 or 0) that fold.
      * Then the roadblock's "is loading" member is expanded: a flag starts false; for type 0 or 1 it becomes
        "cops are loading or the patrol car is loading"; for type 2, "SWAT is loading or the DEA van is
        loading" (layout page §4 for the shapes).
      * When nothing is loading and §6 returns true for the intersection and the corner, the allowed bit is
        cleared and the waiting type set to −1.
   3. Otherwise (the else of step 2) the roadblock timer is started again.
6. **Game over.** When the escape state is 4: a function-scope `const` static float 3.0f; when the seconds
   since a cop was last hurt are greater than it, a local pointer takes the main character; when it is not
   null and its health is above zero, a block: a local damage record is constructed by 0x005745C0 with an
   argument of 0; its `bool` at +0x34 is set to true; the character's 0x00578DB0 is called with the record by
   reference; the record is destroyed. The record's destruction shows as two calls of 0x005E1BB0, on its
   members at +0x1C and then +0x18.
7. **Escape state 3.** A block:
   1. Two function-scope `const` static `int`s, 14 and 6. The SWAT waiting to spawn (+0x108) become 14 minus
      the cops out, minus the SWAT out, minus the DEA out, in that order of subtraction. The vehicles waiting
      become 6 minus the patrol cars out, minus the DEA vans out, minus the SWAT vans out. The cops waiting
      become the vehicles waiting.
   2. Traffic is disabled on the `CVManager`; the "traffic disabled" bit is set; the "dealers were enabled"
      bit is set from 0x005F7D40 (a `__cdecl` static of the dealer spawner returning `bool`); and 0x005F7D30
      (its `__cdecl` setter) is called with false.
   3. The "DEA wanted" flag (+0x11C) becomes "fewer than two DEA vans are out". The "helicopter wanted" flag
      (+0x124) becomes true. In the source the DEA assignment comes first.
8. A function-scope `const` static `int` 5. When the reputation level is at least 5, no DEA van is out, and
   visibility was not red last frame: the "DEA wanted" flag is set; a reference to the record [9][saved
   heat]; a float local of "seconds left" on its timer for its seconds plus extra seconds; the seconds before
   the DEA spawn (+0x118) become 5.0f plus that float; the DEA timer (+0x114) is started.
9. When visibility was red last frame and the escape state is none of 1, 3 and 4 (three separate calls,
   tested in that order): the cops and vehicles waiting to spawn are zeroed and the two "wanted" flags
   cleared.
10. The "red last frame" flag is set.

**When not red:** when visibility was red last frame, a block: last frame's visibility level and heat level
are stored again; a loop of ten with an inner loop of five sets every record's timer to 0xFFFFFFFF and its
extra seconds to zero; the cops and vehicles waiting on a timer are zeroed. Then, in either case, the "red
last frame" flag is cleared.

## 9. Update, part three: positions, resources, spawning

1. When the escape state is 5: the cops, vehicles and SWAT waiting to spawn are zeroed and the two "wanted"
   flags cleared. Then, when the "traffic disabled" bit is set: traffic is enabled, the bit is cleared, and
   the dealer setter 0x005F7D30 is called with the "dealers were enabled" bit.
2. When "reduce" is true, the cops waiting and the vehicles waiting are each replaced by the inline minimum
   of themselves and 3. For these `int`s the inline minimum shows as: when the first is less than the second
   the first is kept, otherwise the second is taken.
3. A `const` vector reference to the last visibility event's position. A vector of that position minus the
   main character's position. A float of its "normalise safely" result (0x006605D0). Two vectors declared
   together with no value: the spawn position and the spawn direction.
4. Two function-scope `const` static floats, 70.0f and 20.0f. When the float of step 3 is greater than
   70.0f: the spawn position is the centre argument plus 20.0f times the vector of step 3, and the spawn
   direction is that vector negated. Otherwise the spawn position is the centre minus 20.0f times the vector,
   and the spawn direction is the vector itself. The scalar is written on the left of the multiplication. The
   game works out the three products once, before the branch.
5. Two `int` locals, "SWAT wanted" and "DEA wanted" counts, both zero.
6. When "reduce" is false, and either the "DEA wanted" flag is set or a DEA van is out: the DEA van template
   is acquired and the DEA count becomes the inline maximum of itself and 2.
7. When the waiting roadblock type is 2 or a DEA van is out: the DEA van template is acquired and the SWAT
   count becomes the maximum of itself and 2.
8. When the "helicopter wanted" flag is set or a helicopter is out: the helicopter template is acquired and
   the SWAT count becomes the maximum of itself and 1.
9. When SWAT are waiting to spawn, the SWAT count becomes the maximum of itself and 2. For these `int`s the
   inline maximum shows as: when the first is at least the second it is kept, otherwise the second is taken.
   Where the count is known to be zero the compiler stores the 2 directly.
10. The SWAT function of §2 is called with the SWAT count, then the DEA function with the DEA count.
11. An `int` local "needed": 3 when the cops waiting to spawn are at least 3, otherwise the cops waiting (a
    conditional expression). Then three more assignments, each a conditional expression that keeps "needed"
    when its condition is false: when red, the minimum of needed and 1; when a roadblock type is waiting, the
    maximum of 1 and needed (the literal first); when "reduce", the minimum of needed and 1. The cop function
    of §2 is called with it.
12. A `bool` local is true when vehicles are waiting to spawn; a second assignment makes it true when a
    roadblock type is waiting and otherwise keeps it. The patrol car template is then acquired or released
    with it (layout page §4, both arms present).
13. **The game differs here.** The material works out a `bool` from "the main character exists and is not
    the main story character" and returns when that is true and visibility is not red. The game calls
    0x00572A80 on the main character when the pointer is not null, and returns when that call's result is
    true and visibility is not red. So in this build the inline being called is one that already answers
    "is another character", with no negation.
14. **Helicopter.** When the "helicopter wanted" flag is set, the helicopter template is not loading, SWAT
    are not loading (the loop form, expanded) and no helicopter is out: a function-scope `const` static float
    3.0f; when the helicopter timer is 0xFFFFFFFF or has run out after 3.0f seconds, and §3 returns true for
    the centre argument, the helicopters out go up by one and the SWAT out by three.
15. **Patrol car.** When vehicles are waiting: when the patrol car template is not loading, cops are not
    loading, and §5 returns true for the spawn position, the spawn direction and false: vehicles waiting go
    down by one, cops waiting go down by one, patrol cars out go up by one, cops out go up by one. That is
    the order of the four statements; the game stores the patrol cars out first and the cops out last.
16. When SWAT are waiting, 0x005F60E0 (spawn cops near a position; a count, a position reference and a
    `bool`) is called with the SWAT waiting, the spawn position and true.
17. When the cops waiting minus the vehicles waiting is above zero, 0x005F60E0 is called with that
    difference, the spawn position and false.
18. **DEA van.** When "reduce" is false, the "DEA wanted" flag is set, and the DEA timer is 0xFFFFFFFF or has
    run out after the seconds before the DEA spawn: when the DEA van template is not loading, at least one
    DEA template is loaded (+0xDC above zero), and §5 returns true with a true third argument: DEA vans out
    go up by one, DEA out go up by one, the seconds before the DEA spawn become 5.0f, the DEA timer is
    started and the "DEA wanted" flag cleared.
19. **Agents out of the vans.** A loop over the two DEA van slots. For a slot that is not null, with a
    function-scope `const` static `int` 4: when 0x0063B3A0 on the van returns true and 0x0063B3B0 on it
    returns less than 4, the DEA count becomes the maximum of itself and 2 and the DEA function of §2 is
    called with it; then, when DEA are not loading (the loop form, expanded) and 0x0063B460 on the van returns
    true: 0x0063B3D0 is called on the van; when §4 returns true for the van, the DEA out go up by one and
    0x0063B3C0 is called on the van; and 0x0063B450 is called on the van in either case. The van pointer is
    read from the slot again for every call.
