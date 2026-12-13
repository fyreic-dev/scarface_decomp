# SPEC-077: `CarAIBehavior`: process, sleeping and waking, and the driving updates

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13.
**Outside material read:** the game-object layer C++ source of this game in the copy on the contributor's own computer:
the car AI's header and source file.
**Checked against:** the PC 1.00.2 game, disassembled from the contributor's `Scarface.exe` 1.00.2 and the
accepted protection-removed copy built as `portal/tools/pc_reference.py` does. Every step below was read from
the game's own instructions; where the game and the material disagree, the page says what the game does and
marks it **the game differs here**.
**Scratch compiles:** none.
**Read first:** SPEC-025 Part A (the class layout, constructor, destructor and eleven of its functions) and
LAYOUT-CarAIBehavior (the road path, the intention record and what the functions read elsewhere). Members are
named by offset; functions by address. "Expanded" means the source calls a function that the compiler placed
inline; "called" means the game has a `call` to the address given.

---------------------------------------------------------------------------------------------------

## 0. The open functions of this class, and where each is described

| Address | Bytes | What it is | Where |
| :--- | ---: | :--- | :--- |
| 0x00554390 | 828 | process (virtual slot 30) | §1 |
| 0x00550970 | 1,127 | set sleeping (virtual slot 19) | §2 |
| 0x0054E5B0 | 1,297 | the flee or race update while asleep | §3 |
| 0x0054C6E0 | 538 | the race speed in km/h | §4 |
| 0x005523F0 | 770 | the chase update | §5 |
| 0x00553450 | 1,398 | the traffic update | §6 |
| 0x00550E10 | 1,369 | the race update | §7 |
| 0x00551420 | 1,225 | the flee update | §8 |
| 0x005539D0 | 895 | the tail update | §9 |
| 0x00552700 | 1,431 | the evasion update | §10 |
| 0x00552CA0 | 1,826 | the flee obstacle check | §11 |
| 0x0054CD70 | 218 | check for being stuck | SPEC-025 A.9, and §12 here |
| 0x0054EAD0 | 417 | getting unstuck | SPEC-025 A.10 |
| 0x00450190 | 776 | the path manager's "build a road path to a destination" | **not in the material**: it belongs to the engine's path manager, which the material only calls. §13 gives its calling shape from the callers |

**Source order.** In the material these functions come in this order in one file: set sleeping; process;
"process while sleeping" (0x00550DE0); the traffic update; the race update; the patrol update (0x00551370); the
flee update; the sleeping update; the chase update; the tail update; getting unstuck; the evasion update; the
race speed; the flee obstacle check. The game's addresses do not follow this order, so it does not decide
anything for matching.

**Common facts.**

1. Every update takes the frame-time record by `const` reference (`ret 4`; the race update `ret 8`); its
   float +0x0C is the step in seconds.
2. The script-object pointer members (+0xA4 headed intersection, +0xC8 a vehicle, +0xCC scripted waypoints)
   are read through `LookUpHandle` (0x00443A00) at every use. Assigning `NULL` calls 0x004BF5B0 with 0.
   Assigning an `IntersectionObject*` calls 0x0055F0E0 in the traffic, flee and set-sleeping functions, but
   0x004BF5B0 in the race update (§7, step 6).
3. On the waypoints object: 0x0051ECA0 "number of nodes" (`unsigned int (version)`; the result is compared
   **unsigned** after subtracting 1), 0x0051EF50 "position of node" (`(version, index)`, returns a `const`
   vector reference that is copied), 0x0051EE20 "node" (`(version, index)`, returns a pointer; its position is
   the vector at node +0x20).
4. The car-AI state values (SPEC-025 A.0): 1 parked, 2 traffic, 3 race, 4 chase, 5 tail, 6 flee, 7 patrol,
   8 crashed, 9 crashed without flipping. The evasion-state values: 0 none, 1 U-turn, 2 J-turn, 3 hard
   reverse, 4 race finish, 6 reverse. The spawn type returned by the engage-target lookup: 0 a character, 1 a
   car.
5. The engage target is fetched with 0x00559010 (`(spawn-type& out, unsigned int id)`, `ret 8`) with the
   engage-target id +0x24, as SPEC-025 A.0 says.
6. The road-graph solution results that these functions test: 1 and 2 ("approaching": at the closest
   intersection, last segment), 3 ("OK"). Any other value means "no solution".
7. **Bit-fields** (SPEC-025 A.0): +0x171 bit 0 the path is used up ("at-end-of-path" below), bit 2 pulling over, bit 3 obeying speed
   limits, bit 4 going to a destination, bit 5 arrived, bit 6 approaching the destination, bit 7 sleeping;
   +0x172 bit 1 stuck, bit 2 traffic car fleeing, bit 3 fleeing gunfire. Where two or three bits of one byte
   change in one place, the game does it in one read-modify-write (`and` then `or`); that is what the compiler
   does with consecutive bit-field stores in the source.
8. **The math library's helpers.** "Minimum", "maximum" and "clamp" are sometimes expanded and sometimes
   called as out-of-line template instances, each taking `const float&` and returning float: minimum 0x004029D0,
   maximum 0x004029F0, clamp 0x00402990 (value, low, high), and "nearly equal" 0x00402A40 (`__cdecl` `bool
   (float a, float b, float tolerance)`; the callers push 1e-5 (0x3727C5AC) for the tolerance, a default).
   This page says at each use which form the game has.

---------------------------------------------------------------------------------------------------

## 1. 0x00554390: process (virtual slot 30, `bool (const frame-time&)`, `ret 4`)

No exception frame; one 4-byte local (the race distance). The argument's stack slot is reused by the compiler
for other floats; nothing in the source causes that.

1. `if` (the wake-up counter +0x150 `>= 0`): the engine vehicle's "reset motion" (0x004D15F0); its rigid
   body's "reset movement" (0x006C8030); the counter `-= 1` (decrement).
2. State timer +0x118 `+=` step.
3. A local float **race distance** `= 0.0f`.
4. `if` (state `== 3` `&&` the road path's "is a valid street"): a local float **progress** `= -1.0f`; then
   0x00455EE0 on the road-graph singleton with (current lap +0xD8, race waypoint +0xDC, the address of the
   road path, the vehicle's position **by value** (12 bytes copied to the stack), progress by reference, race
   distance by reference, and a seventh parameter the source does not write: the game pushes 0). (A debug
   overlay follows; compiled out.)
5. `if` (horn timer +0x13C `> 0.0f`) horn timer `-=` step. `if` (change-lane timer +0x110 `> 0.0f`) it `-=`
   step.
6. `if` (the engine vehicle's current health (0x004D0AB0) `<= 0.0f`): set the car-AI state to 8, expanded (the
   test of the old state against 2, then state `= 8` and the two timers `= 0`).
7. `if` (collision stun time +0x120 `> 0.0f`): SPEC-025 A.12 (0x0054C370) is called; its result is dropped.
8. Then one `if / else if / else` on the state:
   * **state `== 1`**: the intention's reset; emergency brake `= true`.
   * **state `== 8` `||` state `== 9`**: a block.
     1. `if` (state timer `>=` crashed-controls time +0x11C `&&` state-before-crash +0xAC `> 0` `&&` state `!=
        9`): set the car-AI state with state-before-crash — **called** (0x0054C210), not expanded.
     2. `else`: a local float **steer** from the cosine of (state timer `/ 4.0f`) (the game multiplies by 0.25
        and uses `fcos`: the math library's inline cosine); `if` (steer `> 0.0f`) steer `= 0.5f`; `else` steer
        `= -0.5f`. Then the intention's reset; steering `=` steer; thrust `= 0.0f`; emergency brake `= false`;
        brake `= 0.5f` (in that order). Then 0x005503E0 (the terrified scream, SPEC-025 A.5). Then `if`
        (state-before-crash `> 2`): a function-scope `const static float` 0.9f (folded); `if` (the engine
        vehicle's float +0x48 `<` it) state `= 9`; `else` state `= 8` — plain stores of the state member, not
        the setter.
   * **otherwise**: 0x0054CD70 (stuck check) with the record; then `if` (stuck bit) 0x0054EAD0 (get unstuck);
     `else if` (evasion state +0xB0 `!= 0`) 0x00552700 (§10); `else`: 0x005542D0 (the collision-conditions
     check, matched) with the record, then a `switch` on the state whose cases come in this order in the
     source and in the game's code: 2 traffic (§6), 6 flee (§8), 4 chase (§5), 5 tail (§9), 3 race (§7, with
     the record and the race distance), 7 patrol (0x00551370), each followed by `break`; `default`: the
     intention's reset.
9. Intention's desired km/h +0x10 `=` the km/h member +0x28 (`VehicleAI`'s inline getter). `return true`.

## 2. 0x00550970: set sleeping (virtual slot 19, `bool (bool sleeping)`, `ret 4`)

No exception frame (0x4C bytes of locals).

1. A local pointer **graph** `=` the road-graph singleton (0x00454250).
2. `if` (`!` graph `||` `!` engine vehicle +0x98 `||` `!` vehicle +0x94): set the car-AI state to 1
   (expanded), `return false`.
3. `if` (sleeping):
   1. Engine vehicle's "reset motion"; the vehicle's virtual "enable collision" (+0xA8) with `false`.
   2. `if` (state `== 6` `||` state `== 3`) — a block:
      1. `if` (state `== 6` `&&` 0x0054C140 on `this` (is following scripted waypoints; **called** here, not
         expanded)): a local `bool` `=` 0x0054DFA0 on `this` ("find a new road path", `bool (void)`); `if`
         (`!` it): set the car-AI state to 1 (expanded), `return false`.
      2. `if` (`!` the road path's "is a valid street"): set the car-AI state to 1 (expanded), `return false`.
         (The two expansions store in different orders: the first writes the state first, this one the two
         timers first. That follows from the surrounding code; the source is the same call both times.)
      3. 0x004552F0 on graph with (the start nav mesh +0x70, the start intersection +0x50, the sleeping start
         cell +0x148 **by reference**); then the same with (the end nav mesh, i.e. the mesh of path element
         [count − 1], the end intersection +0x5C, the sleeping end cell +0x14C by reference).
      4. A local vector **jump** `=` 0x00454220 on graph with the sleeping end cell (returns a vector by
         value); the vehicle's virtual "set position" (+0x74) with it.
4. `else` (waking):
   1. Two local vectors, **position** `=` the vehicle's position (+0x64) and **direction** `=` its direction
      (+0x54), both copies. A local float speed `= 0.0f` is declared here and only used in step 6; it leaves no
      code.
   2. `if` (state `== 6` `||` state `== 3`) — a block:
      1. Road path "clear"; closest waypoint +0xC0 `= 0`.
      2. Four locals, uninitialised: a nav-mesh pointer and an `int` for the start, the same for the end, then a
         `bool`.
      3. The `bool` `=` 0x004541A0 on graph with (sleeping start cell, the start mesh pointer by reference, the
         start `int` by reference); `if` (`!` it) `return false` (no state change). The same for the end
         cell.
      4. 0x0044C320 on the start mesh with (the road path, the start `int`, the end `int`, and two parameters
         the source does not write: the game pushes −1 and 1).
      5. `if` (`!` the road path's "is a valid street") `return false`.
      6. "Shift to lane" with the constant 1 (the game stores 1 in a stack slot and passes its address: the
         parameter is a reference). An unused `int` of the path's count follows (no code).
      7. Two floats in one declaration, a vector, closest waypoint `= 0`, then 0x0054D110 (the nearest point along the road path, SPEC-025 A.10) with (the vehicle's position, the count as `int`, the closest
         waypoint, …).
      8. Headed intersection `= NULL`; `if` (the road path's "is a valid street"): headed intersection `=`
         0x00449190 on the end nav mesh with the end intersection (assigned through 0x0055F0E0).
      9. A local vector **velocity** `=` element [closest + 1]'s position `-` element [closest]'s position — the
         **out-of-line** vector subtraction 0x004012A0 (it returns a vector by value); then its out-of-line
         "normalise" (0x00660640).
      10. position `=` the closest point from step 7; direction `=` velocity.
   3. `else` — a block:
      1. Road path "clear"; closest waypoint `= 0`.
      2. **A second local vector named like the outer position is declared here**, initialised from the
         vehicle's position. It hides the outer one.
      3. A function-scope `static int` (0x00824D90, zero-initialised). The game computes the signed
         remainder by 8 of its old value, adds 1, and stores that back. In the material this is one statement
         that assigns to the static the remainder of a post-increment of the same static; this compiler turns
         that undefined form into exactly the store above, so write it as one statement, not as two.
      4. `if` (that static `!= 0`): a local float angle `=` (π `/ 8.0f`) `*` the static converted to float (the
         game multiplies by 0.3926991, 0x00746234); a local vector **offset** `=` direction; offset `*= 12.0f`
         (three multiplies by 0x00746620); 0x0054C0C0 (a file-level `__cdecl` "rotate a vector around y",
         `(vector&, float)`) with (offset, angle); then the inner position `+=` offset. **That addition and the
         inner position's initialisation leave no code**: the inner vector is never read again. Only the
         rotate call remains.
   4. A local float **height** `= 0.0f`; `if` (0x004251E0 (`__cdecl`, the collision manager's "world height",
      `(const vector&, float&, bool, float)`) with (position, height, and two parameters the source does not
      write: the game pushes 1 and 3.0f)): position.y `=` height `+ 0.1f`.
   5. The vehicle's virtual "set position" (+0x74) with position; "set direction" (+0x78) with direction.
   6. A local velocity vector `=` direction `*` speed: never used, no code.
   7. The rigid body's "set transform" (0x006C7BF0) with the vehicle's transform (vehicle +0x34; inline getter
      returning a reference); the engine vehicle's "reset motion"; the rigid body's "reset movement"; the
      vehicle's virtual "enable collision" with `true`.
   8. A function-scope `static int` with the constant initialiser 2 (0x007CE090, initialised data, no guard);
      wake-up counter +0x150 `=` it.
   9. Sleeping start and end cells (+0x148, +0x14C) `= -1` each.
5. The sleeping bit (+0x171 bit 7) `=` sleeping (the game shifts the argument left by 7 and merges it).
   `return true`.

## 3. 0x0054E5B0: the flee or race update while asleep (`void (const frame-time&)`, `ret 4`)

Exception frame (handler 0x00713718) for one local of the engine's small vector of `int` (the same type as the
member +0xE4, SPEC-025 A.0).

1. A function-scope `const static float` 0.8f (folded). A local float **speed** `=` the km/h member +0x28 `*`
   0.8f.
2. `if` (state `== 3` `&&` the road graph's "race has started"):
   1. Destination +0x7C `=` the waypoints object's node position (version +0xD0, race waypoint `+ 1`).
   2. Two floats, uninitialised. 0x00454280 on the road-graph singleton with (current lap, race waypoint,
      sleeping start cell +0x148, sleeping end cell +0x14C, the vehicle's position **by value**, the first
      float by reference, the second (the distance to the player) by reference, and an eighth parameter the
      source does not write: the game pushes 0).
   3. speed `=` §4 with that distance `*` 0.8f. (Two debug overlays follow; compiled out.)
3. **The game differs here.** After the block in step 2, the game tests again: `if` (state `== 3` `&&` `!`
   the race has started) `return;` — a second, separate statement (the singleton is fetched again). The
   material has no such test.
4. A local pointer **graph** `=` the singleton (fetched again).
5. A local float **travel** `=` speed `/ 3.6f` `*` step. The game evaluates speed `*` step first and then
   multiplies by 1/3.6 (0x00745E2C). Write it as the material does; if the bytes differ only in that order,
   write speed `*` step `/ 3.6f`.
6. A local vector **mine** `=` the vehicle's position (copy); a local vector **target** `=` 0x00454220 on graph
   with the sleeping end cell; a local vector **to target** `=` target `-` mine (inline subtraction); a local
   float **distance** `=` its out-of-line "normalise safely" (0x006605D0).
7. `if` (distance `>` travel): a local vector `=` (to target `*` travel) `+` mine; the vehicle's virtual "set
   position" with it; the function ends.
8. `else` — a block:
   1. `if` (the approaching bit): approaching `= false`; then
      * `if` (state `== 3`): race waypoint `+= 1`; `if` (current lap `==` number of laps +0xD4 `&&` race
        waypoint `>=` the node count `- 1`): arrived `= true` and going-to-a-destination `= false` (one byte
        write); "set position" with target; 0x00453F80 on the singleton (the race-car-finished call); set the
        car-AI state to 1 (expanded); `return`.
        `else if` (race waypoint `>=` the node count `- 1`): race waypoint `= 0`; current lap `+= 1`;
        destination `=` the node position (version, race waypoint `+ 1`).
        `else`: destination `=` the node position (version, race waypoint `+ 1`).
      * `else`: arrived `= true`, going-to `= false` (one byte write); "set position" with target; set the
        car-AI state to 1 (expanded); `return`.
   2. "Set position" with target.
   3. `if` (going-to-a-destination bit `||` state `== 3`) — a block:
      1. A local small vector of `int` built from the path allocator 0x0B (inline: the game stores 0, 0x0B,
         and the words 0, 0, 8, 0).
      2. A local `int` **result** `=` 0x00454AE0 on the singleton with (sleeping end cell, the destination
         member by reference, the local vector by reference).
      3. `if` (result `== 1`): approaching `= true`; `return` (the vector's inline destructor runs: in the game
         only `OperatorDelete` (0x0043CE70) of its data pointer, the zeroing stores fall away).
      4. A local vector `=` (0x00454220 on graph with element [0]) `-` (0x00454220 on the singleton, fetched
         into the saved local, with element [1]). The compiler calls the right operand's lookup first.
      5. `if` (the math library's inline "nearly equal" of (that vector's inline squared length, 0.0f), with
         tolerance 1e-5 (0x007460F0)): sleeping start `=` element [1]; sleeping end `=` element [2]. `else`:
         start `=` element [0]; end `=` element [1].
      6. `if` (result `== 2`) approaching `= true`.
      7. The vector's destructor (`OperatorDelete` of its data).
   4. `else if` (state `== 6`): a local `int`; a local `bool` `=` 0x00454010 on the singleton with (sleeping
      start, sleeping end, the `int` by reference); `if` (it): sleeping start `=` sleeping end; sleeping end
      `=` the `int`. `else`: set the car-AI state to 1 (expanded).

## 4. 0x0054C6E0: the race speed in km/h (`float (float distance to the player)`, `ret 4`)

Distance to the player is positive in front of the player and negative behind.

1. A local float **top** `=` the fourth-gear speed of the wheeled engine's physics attributes (0x004C6B90 on
   +0x9C, then the float at +0x1C).
2. Locals in this order: **far** `=` 150.0f and **near** `=` 10.0f (each from a function-scope `const static
   float`; both folded); **fastest behind** `=` top `+ 25.0f`; **fastest** `=` top; **slowest** `=` the inline
   maximum of (top `- 75.0f`, 50.0f).
3. Six function-scope `const static float`s: 50.0f (the absolute minimum; not used afterwards), three of 25.0f
   (the plus-minus of fastest behind, fastest and slowest), 30.0f (near) and 50.0f (far). All folded. Because
   the three 25.0f values are equal, the compiler computes the product with the tweak once and adds it three
   times: keep them as three separate constants.
4. A local float **tweak** `=` (race difficulty +0xE0 `- 0.5f`) `* 2.0f` (the game adds the value to itself).
   fastest behind `+=` tweak `*` 25; fastest `+=` tweak `*` 25; slowest `+=` tweak `*` 25; near `+=` tweak `*`
   30; far `+=` tweak `*` 50.
5. near `=` the math library's inline clamp of (near, 0.0f, 1000.0f); far `=` the same for far. The inline
   clamp's shape in the game: first "below the low end or above the high end", then pick the bound.
6. A local float **desired** `= 0.0f` (overwritten on every path; no code).
7. A local vector **apart** `=` the vehicle's position `-` the main character's position; a local float
   **apart squared** `=` its inline squared length.
8. `if` (distance `> 200.0f` `&&` apart squared `<` the inline square of 80.0f, folded to 6400): `return`
   fastest. (The game computes the squared length only inside this test.)
9. `else if` (distance `< 0.0f`): a function-scope `const static float` 50.0f; a local **behind** `= -`
   distance; `if` (behind `> 50.0f`) fastest behind; `else` (1.0f `-` behind `/ 50.0f`) `*` (fastest behind
   `-` fastest) `+` fastest (the game multiplies by 0.02).
10. `else`: `if` (distance `>` far) slowest; `else if` (distance `<` near) fastest; `else` (1.0f `-` ((distance
    `-` near) `/` (far `-` near))) `*` (fastest `-` slowest) `+` slowest.
11. `return` desired (each branch assigns desired and falls to one return).

## 5. 0x005523F0: the chase update (`void (const frame-time&)`, `ret 4`)

Exception frame (handler 0x00713838) for a local `RoadPath`.

1. A local spawn type; a local `GameSimObject*` **target** `=` the engage-target lookup.
2. `if` (`!` target): the intention's reset; brake `= 1.0f`; `return`.
3. A local vector **mine** `=` the vehicle's position (copy); a local `const` vector reference **there** `=`
   target's position (+0x64); a local vector **to target** `=` there `-` mine; to target.y `= 0.0f`.
4. `if` (spawn type `== 1`) — a block:
   1. A local `VehicleObject*` set to `NULL`, then to a `static_cast` of target (two statements).
   2. A local float **distance** `=` to target's inline length (`fsqrt`).
   3. `if` (the `bool` at +0x52C of target's engine vehicle (0x00636740) is true): the intention's reset;
      brake `= 1.0f`; `return`.
   4. `if` (the path's count `<= 0`): the path's virtual "start" (slot 2); "add a waypoint" with the vehicle's
      position; "add a waypoint" with there.
      `else`: `if` (count `> 20` `&&` closest waypoint `> 10`) — a block: a local `RoadPath` (constructed
      with no arguments, i.e. (0x0B, 0x19)); its "copy from" the member path; the member's "clear"; the
      member's virtual "start"; `for` (`int` i `=` closest waypoint; i `<` the local path's count; `++`i)
      "add a waypoint" with the local path's element [i] position; closest waypoint `= 0`; (the local path is
      destroyed). Then `if` ((there `-` element [count − 1]'s position) inline squared length `>` the inline
      square of 5.0f (25.0, 0x007495F0)) "add a waypoint" with there.
   5. A function-scope `const static float` 40.0f (0x00730C88). `if` (distance `<` it): a second local
      `VehicleObject*` `=` a `static_cast` of target (no code); 0x005518F0 (the close chase of a car, `(const
      frame-time&, VehicleObject*, const vector&, float)`) with (the record, target, to target, to target's
      "normalise safely") — the normalise call is made before the call, as argument order gives.
      `else`: 0x0054F390 (follow the road path) with (the record, `false`, the count as `int`).
5. `else if` (spawn type `== 0`): road path "clear"; closest waypoint `= 0`; a local `CharacterObject*` `=` a
   `static_cast` of target; 0x00552100 (the close chase of a character, same shape) with (the record, the
   character, to target, its "normalise safely"); road path "clear"; closest waypoint `= 0`.

## 6. 0x00553450: the traffic update (`void (const frame-time&)`, `ret 4`)

No exception frame.

1. **Check for evasion conditions** (a non-inline member in the source, expanded here): `if` (evasion state
   `== 0` `&&` (evasion flags +0xBC `&` 0x40) `== 0x40`) 0x00550090 (check for gunfire; result dropped); then
   `if` (evasion state `!= 0`) `return`. The game tests the evasion state first and returns at once when it is
   already set.
2. A function-scope `const static float` 5.0f (folded). `if` (traffic-jam timer +0x134 `> 0.5f`): 0x0054C050
   (honk the horn, called) and 0x0054DA30 (taunt, called).
3. `if` (traffic-jam timer `> 5.0f` `&&` the road path's "is a valid street" `&&` (`!` one-way +0x6C `||`
   lanes in my direction +0x68 `> 1`)) — a block:
   1. Set the evasion state to 6, expanded and folded (no road-path work for 6): evasion timer +0x10C `= 0`;
      evasion state `= 6`.
   2. Collision flags +0xB8 `= 6` (vehicle ahead `|` character ahead: 2 `|` 4).
   3. Speed variance +0x108 `= 25.0f`; stopped-for-the-main-character timer +0x138 `= 0`; traffic-jam timer
      `= 0`; traffic-car-fleeing bit `= true`; state timer `= 0`. (The game sets the bit before the other
      stores.)
4. A function-scope `const static float` 0.25f; a local float **flee time** `=` it; `if` (`!` the math
   library's inline "nearly equal" of (lane shift +0xF8, 0.0f)) — a block with a second function-scope `const
   static float` 3.5f; flee time `=` it. (Inline "nearly equal": absolute value by masking the sign bit of a
   stack copy, compared with 1e-5.)
5. `if` (fleeing bit `&&` `!` fleeing-gunfire bit `&&` state timer `>` flee time `&&` collision state +0xB4
   `== 0`) — a block: state timer `= 0`; fleeing bit `= false`; lane shift `= 0`; change-lane timer `= 7.0f`;
   collision flags `= -1`; `if` (`!` the vehicle's inline "is a police vehicle") evasion flags `= 0x40`;
   obeying-speed-limits bit `= true` (the header's inline setter); speed variance `= 0`.
6. `if` ((collision flags `&` 4) `== 4` `&&` the **override speed cap** `== 0.0f`): 0x0054BF50 (reset the
   intention, **called**); `return`. The override speed cap is a non-inline `const` member, expanded: (the
   game clock's milliseconds `<` the override-until time +0x140) `?` 0.0f `:` the lowest speed cap +0x114. The
   game tests the time first; when it is earlier the condition holds without reading the cap, otherwise it
   compares the cap with 0 using an unordered compare.
7. `if` (stop for the main character +0xC4) — a block:
   1. A local pointer to the main character; a local vector **his position** `=` its position (copy).
   2. `if` (the path's count `> 0`):
      1. Two floats in one declaration, a vector, a local `int` **his waypoint** `= 0`, then a local `bool`
         **found** `=` 0x0054D110 with (his position, the count as `int`, his waypoint, …).
      2. A function-scope `const static float` initialised by the math library's square of 10.0f — **declared
         after the call**; the game initialises it at run time (guard 0x00824D98 bit 0, value 0x00824D94,
         storing 100.0f) between the call and the test below.
      3. `if` (found `&&` (at-end-of-path bit `||` his waypoint `<` closest waypoint `||` (the vehicle's position
         `-` the closest point) squared length `<` that static)): set the car-AI state to 1 (expanded);
         pulling-over bit `= false`; stop for the main character `= false`. The squared length here is the
         **out-of-line** 0x00401880 (`math::Vector::MagnitudeSqr`) on the temporary.
   3. `else`: the same three statements.
   In both places the game clears the pulling-over bit before the state stores.
8. A local `bool` (stopping at an intersection) `= false`; it is assigned below but never read, so it leaves
   no code.
9. Intersection approach distance +0x100 `=` 0x0054D060 (check for upcoming intersections, `float (const
   frame-time&)`) with the record. `if` (it `> 0.0f`) change-lane timer `=` the inline maximum of (change-lane
   timer, 1.0f).
10. `if` (the road path's virtual "is valid" `&&` (collision state `== 0` `||` fleeing bit)) — a block:
    1. A local `const` pointer **block** `=` 0x004D0B10 on the engine vehicle.
    2. A function-scope `const static float` 6.0f (folded); a local float **slowing** `=` 6.0f `+` block's
       length forward.
    3. `if` (`!` fleeing bit `&&` approach `>= 0.0f` `&&` approach `<` slowing) — a block:
       1. stopping `= true`; a local `const` motion-state reference; a local `const float` **my speed** `=` its
          heads-up speed z (engine +0x23C).
       2. A local float **braking** `=` 0x0054BFD0 (the stopping distance, called) `+` block's length forward.
       3. A function-scope `const static float` 0.6f. `if` ((my speed `< 1.0f` `&&` approach `<` block's
          length forward `+` 0.6f `+ 0.1f`) `||` approach `<` braking `||` approach `<` block's length forward
          `+` 0.6f): the intention's reset; brake `= 1.0f`; the km/h member `= 0.0f` (`VehicleAI`'s inline
          setter). The game folds 0.6f `+ 0.1f` into one constant (0x3F333334) — write it as the sum, left to
          right, as here.
       4. `else`: 0x0054C610 (update the traffic velocity, called); a local float **scale** `= 1.0f /`
          slowing; scale `*=` approach; the km/h member `=` the maximum of (scale `*` the km/h member, 20.0f) —
          here the **out-of-line** maximum 0x004029F0 (the product is a temporary); 0x0054F390 with (the
          record, `false`, 12) — the two defaults of "follow the road path".
    4. `else`: `if` (obeying-speed-limits bit) 0x0054C610; 0x0054F390 with (the record, `false`, 12).
11. `else`: reset the intention, **expanded** here (reset; thrust `= 0`; brake `= 1.0f`; emergency brake `=
    true`).
12. `if` (the road path's virtual "is valid" `&&` at-end-of-path bit `&&` collision state `== 0` `&&` approach
    `<= 0.0f`) — a block:
    1. A local `int` of the path's count (unused; no code).
    2. A local direction `=` 0x0054BFA0 (allowed directions, called).
    3. A local `IntersectionObject*` **next** `=` the headed intersection (through `LookUpHandle`).
    4. A local direction **found** `=` 0x004504A0 (the path manager's `__cdecl` "find a traffic road path")
       with (the closest waypoint member by reference, the lane number +0x64 — the game copies it to a stack
       slot and passes its address, so that parameter is a `const int&` —, the road path by reference, the
       address of next, the allowed direction, `true`).
    5. A function-scope `const static float` 2.5f; change-lane timer `=` it; closest waypoint `= 0`; scripted
       waypoints `= NULL`; headed intersection `= NULL`.
    6. `if` (found `!= 0`): headed intersection `=` next (0x0055F0E0); at-end-of-path bit `= false`. `else`:
       set the car-AI state to 1 (expanded).

## 7. 0x00550E10: the race update (`void (const frame-time&, float race distance)`, `ret 8`)

Exception frame (handler 0x007137E3; the prologue reads `fs:[0]` before pushing −1). Locals with destructors,
in the order the frame records them: a path-search object (state 1, only inside step 2.3), then a `RoadPath`
(state 2).

1. `if` (`!` the road graph's "race has started"): the intention's reset; brake `= 1.0f`; `return`.
2. `if` (the path-used-up bit, +0x171 bit 0) — a block:
   1. `if` (approaching bit): race waypoint `+= 1`; approaching `= false`; then `if` (race waypoint `>=` the
      node count `- 1` `&&` current lap `==` number of laps): race waypoint `-= 1`; set the evasion state to 4,
      expanded and folded (evasion timer `= 0`; evasion state `= 4`); `return`. `else if` (race waypoint `>=`
      the node count `- 1`): race waypoint `= 0`; current lap `+= 1`. (The waypoints object and its node count
      are fetched again for each test.)
   2. `if` (the race-solution vector's count (the `short` +0xEC) `<= 0`):
      race-path node +0xF4 `= 0`; the solution vector's inline "clear" (`OperatorDelete` of its data pointer
      +0xE4, then the pointer and the words +0xEC, +0xEE, +0xF2 `= 0`); a local `bool`; a local `int` and a
      local float for cell A; the `bool` `=` 0x00454110 on the singleton (find the closest cell, `(const
      vector&, int&, float&)`) with (the position of node [race waypoint], the `int`, the float); then a float
      and an `int` for cell B (declared in that order), and the same call with node [race waypoint `+ 1`].
   3. `if` (distance A `< 5.0f` `&&` distance B `< 5.0f`): a local path-search object constructed by 0x00448860
      with the road graph's cell count (the `unsigned short` +0x0E of the singleton); 0x00448D70 on it with
      (the singleton, cell A, cell B, the solution member by reference, and a fifth parameter the source does
      not write: the game pushes −1); its destructor 0x00448990.
   4. A local `RoadPath` **path** (no arguments); a local `IntersectionObject*` **next** `=` the headed
      intersection; path's "copy from" the member path.
   5. A local vector **goal** `=` the node position (version, race waypoint `+ 1`).
   6. A local `int` **result** `=` 0x00450190 (§13) with (the closest waypoint member by reference, the
      constant 1 — passed through a stack slot: the parameter is a `const int&` —, path, the address of next,
      goal by reference, `false`).
   7. `for` (`int` i `=` race-path node; i `<` the solution's count; `++`i): a local `int` **cell** `= 0`
      (inside the loop); `if` (0x004552F0 on the singleton with (path's start mesh, path's start
      intersection, cell by reference)) `if` (cell `==` solution element [i]) { race-path node `=` i; `break`; }
      — the element access takes the index as a `short`.
   8. `if` (the member path's end intersection `==` path's end intersection `&&` the end nav mesh's "is a
      sub-zone intersection" with that intersection) — **expanded** here: the test is false when the index is
      negative or not below the mesh's `unsigned short` +0x2A; otherwise the mesh's 16-byte record [index]
      (array at mesh +0x20) gives a 16-bit number at its +4, which selects a 4-byte record of the array at mesh
      +0x1C, whose byte +3, masked with 0x7F, must differ from 0x7F:
      1. A local vector **player** `=` the main character's position; a local float `=` (the vehicle's position
         `-` player) inline squared length.
      2. `if` (it `> 70.0f`): 0x004E8990 on the `CVManager` instance with the vehicle; `return` (path is
         destroyed). `else`: 0x0054BF50 (reset the intention, called).
      `else if` (result `== 1` `||` result `== 2`) approaching `= true`. `else if` (result `!= 3`) set the
      car-AI state to 1 (expanded).
   9. Headed intersection `= NULL` (0x004BF5B0). `if` (path's "is a valid street"): headed intersection `=`
      next — **0x004BF5B0** here, with next as its argument; the member path's "copy from" path; at-end-of-path
      `= false`; two floats in one declaration, a vector, closest waypoint `= 0`, then 0x0054D110 with (the
      vehicle's position, the member path's count as `int`, the closest waypoint, …).
   10. (path is destroyed.)
3. `if` (the member path's "is a valid street" `&&` `!` at-end-of-path): a local float `=` §4 with the race
   distance; the km/h member `=` it; 0x0054F390 with (the record, `false`, 12). (A motion-state reference, a
   speed and a debug overlay follow; compiled out.)
4. `else`: reset the intention, **expanded**.

## 8. 0x00551420: the flee update (`void (const frame-time&)`, `ret 4`)

Exception frame (handler 0x00713803; the prologue pushes −1 before reading `fs:[0]`). Two local `RoadPath`s:
the one of step 2 (state 0) and, inside the expanded evasion setter of step 2.9, a second (state 1).

1. 0x0054C580 (update the car's scripted path, called).
2. `if` (the road path's virtual "is valid" `&&` at-end-of-path `&&` end intersection `>= 0`) — a block:
   1. `if` (approaching): arrived `= true`; approaching `= false`; going-to `= false` (one byte write); set the
      car-AI state to 1 (expanded); `return`.
   2. A local `int` **count** `=` the path's count.
   3. `if` (is following scripted waypoints — **expanded** here: `LookUpHandle` of +0xCC `!= 0`): 0x0054C2B0
      (call the arrive-at-waypoint callbacks, `(int old, int new)`) with (closest waypoint, count `- 1`).
   4. A local `RoadPath` **path**; a local `IntersectionObject*` **next** `=` the headed intersection.
   5. `if` (going-to-a-destination bit):
      1. path's "copy from" the member; a local `int` **lane** `=` the lane number.
      2. A local `int` result `=` 0x00450190 with (closest waypoint by reference, lane by reference, path, the
         address of next, the destination member +0x7C by reference, `false`).
      3. `if` (the member's end intersection `==` path's end intersection `&&` the end nav mesh's "is a sub-zone
         intersection") — here **called**: 0x00448ED0 on the mesh, taking the intersection by `const`
         reference (the game copies it to a stack slot):
         a local vector player; a local float `=` (the vehicle's position `-` player) squared length, by the
         **out-of-line** 0x00401880; `if` (`> 70.0f`): 0x004E8990 on the `CVManager` instance with the vehicle;
         `return`. `else`: 0x0054BF50 (called).
         `else if` (result `== 1` `||` result `== 2`) approaching `= true`; `else if` (result `!= 3`) set the
         car-AI state to 1 (expanded).
   6. `else`:
      1. A local direction `=` 0x0054CE50 (the allowed flee directions, called).
      2. path's "copy from" the member.
      3. 0x004504A0 with (closest waypoint by reference, the constant 1 through a stack slot, path, the address
         of next, the direction, `false`); its result is not used.
      4. The same sub-zone test and its two arms as in step 5.3 (called form). The compiler shares the code of
         the two copies from the "player position" onwards.
   7. Closest waypoint `= 0`.
   8. Headed intersection `= NULL`.
   9. `if` (path's "is valid" — a direct call of 0x0044CFA0 on the local — `&&` path's end nav mesh `!=
      NULL`): headed intersection `=` next (0x0055F0E0); the member's "copy from" path; at-end-of-path `=
      false`; scripted waypoints `= NULL`.
      `else`: set the evasion state to 1, **expanded** (the non-inline setter of the material): evasion timer
      `= 0`; evasion state `= 1`; then, because 1 is the U-turn: a local `RoadPath` (no arguments); its "copy
      from" the member; a local `bool` `=` its "reverse" with `true`; `if` (it): the member's "copy from" the
      local; two floats in one declaration, a vector, closest waypoint `= 0`, 0x0054D110 with (the vehicle's
      position, the member's count as `int`, the closest waypoint, …). `else`: evasion state `= 0`.
3. `if` (the road path's virtual "is valid" `&&` `!` at-end-of-path):
   * `if` (is following scripted waypoints, expanded): a local `int` **old** `=` closest waypoint;
     0x0054F390 with (the record, `false`, 5 — the file's flee look-ahead constant); a local **`unsigned int`**
     **size** `=` the count; `if` (closest waypoint `==` size `- 2`): a local `const` vector reference to the
     vehicle's position, a local `int` `=` closest waypoint, then (uninitialised, each in its own declaration)
     a float, a vector and a float; 0x0054D110 with (the position, 0, the `int`, …); `if` (the vector's
     out-of-line "equals within a tolerance" (0x00660770) with (element [size `- 1`]'s position, 0.01f))
     closest waypoint `= 0`. Then 0x0054C2B0 with (old, closest waypoint). (The same shape as the patrol
     update, SPEC-025 A.11.)
   * `else`: 0x0054F390 with (the record, `false`, 12).
4. `else`: reset the intention, **expanded**.

## 9. 0x005539D0: the tail update (`void (const frame-time&)`, `ret 4`)

Exception frame (handler 0x00713838) for the local `RoadPath` of step 2.3.

1. A local spawn type; a local **target** `=` the engage-target lookup.
2. `if` (spawn type `== 0`): §5 (0x005523F0, called) with the record.
   `else if` (spawn type `== 1`) — a block:
   1. A local `VehicleObject*` `= NULL`, then `=` a `static_cast` of target.
   2. A local vector **there** `=` target's position (copy); a local vector **to target** `=` there `-` the
      vehicle's position; a local float **distance** `=` its "normalise safely".
   3. The path upkeep of §5 step 4.4, with there in place of the reference.
   4. A local float **cap** `=` `VehicleAI`'s inline metres-per-second getter (the km/h member `/ 3.6f`); a
      local float **speed** `=` cap.
   5. A local float **his speed** `=` the inline length of the velocity of target's active object (0x00636650,
      then 0x00636EF0).
   6. `if` (distance `< 25.0f` `&&` to target inline dot the vehicle's direction `< 0.0f`) speed `= 0.0f`;
      `else if` (distance `< 8.0f`) speed `= 0.0f`;
      `else if` (distance `< 25.0f`): speed `=` distance `- 7.0f` clamped to the range 5.0f … 50.0f — here the
      **out-of-line** clamp 0x00402990 (all three arguments are temporaries); a local `const` motion-state
      reference and a local `const float` **mine** `=` its heads-up speed z; `if` (mine `>` speed) speed `=
      0.0f`;
      `else if` (distance `< 45.0f`) speed `=` the inline minimum of (cap, the inline maximum of (his speed,
      distance)).
   7. The km/h member `=` speed `* 3.6f` (inline setter; 3.6 at 0x00737464).
   8. §11 (0x00552CA0, called) with the record; 0x0054F390 with (the record, `false`, the count as `int`).
   9. The km/h member `=` cap `* 3.6f`.
   `else`: road path "clear"; closest waypoint `= 0`.

## 10. 0x00552700: the evasion update (`void (const frame-time&)`, `ret 4`)

No exception frame. Here the evasion setter is **called** every time: 0x0054EC80 (`void (int state)`).

1. `if` (`!` the road path's virtual "is valid"): 0x0054EC80 with 0; `return`.
2. Evasion timer +0x10C `+=` step.
3. Locals in this order: a `const` vector reference **position** (the vehicle's +0x64); a `const`
   motion-state reference; a `const` vector reference **heading** (the vehicle's +0x54); a rigid-body pointer
   (engine +0x28); a `const` vector **velocity** `=` the rigid body's linear velocity (copy of +0x4C); a `const
   float` **speed** `=` the heads-up speed z; a `const float` **km/h** `=` the math library's inline absolute
   value of (speed `* 3.6f`) (sign bit masked on a stack copy).
4. A local spawn type; a local target `=` the engage-target lookup (the call stays; its result is only used
   for a `VehicleObject*` that is never read).
5. One `if / else if` chain on the evasion state, in this order:
   * **1 (U-turn)**: last goal speed +0x130 `= 100.0f`; a float, a vector, a float (each its own declaration);
     a local `bool` `=` 0x0054D110 with (position, 12, the closest waypoint member, …); a local vector
     **along** `=` element [closest `+ 1`]'s position `-` element [closest]'s position (**inline** subtraction
     here); its out-of-line "normalise" (0x00660640); a local float **facing** `=` along inline dot heading.
     A function-scope `const static float` 1.5f. `if` (evasion timer `>` 1.5f) 0x0054EC80 with 0; `else if`
     (facing `> 0.8f`) { at-end-of-path `= false`; 0x0054EC80 with 0; } `else` { the intention's reset;
     steering `= -1.0f`; thrust `= 0.0f`; brake `= 0.0f`; emergency brake `= false`; a function-scope `const
     static float` 75.0f; `if` (km/h `<` 75.0f) thrust `= 1.0f`; }.
   * **2 (J-turn)**: the same first steps (goal speed 100, the closest-point call, along, normalise, facing);
     then a local float **moving** `=` heading inline dot velocity. A function-scope `const static float`
     1.5f. `if` (evasion timer `> 1.5f`) setter with 0; `else if` (facing `> 0.1f`) setter with 0; `else`:
     `if` (moving `> 0` `&&` km/h `> 15.0f`) { reset; thrust `= 0.0f`; steering `= 0.0f`; brake `= 1.0f`;
     emergency brake `= true`; } `else` { reset; thrust `= -1.0f`; brake `= 0.0f`; emergency brake `= false`;
     `if` (km/h `> 10.0f`) steering `= 1.0f`; }.
   * **3 (hard reverse)**: last goal speed `= 100.0f`; reset; thrust `= -1.0f`; a function-scope `const static
     float` 0.1f; steering `=` the inline cosine of (**state timer** +0x118 `/` 0.1f) `* 0.25f` (the game
     multiplies by 10 and uses `fcos`); brake `= 0.0f`; emergency brake `= false`; a function-scope `const
     static float` 3.0f; `if` (evasion timer `> 3.0f`) setter with 2.
   * **6 (reverse)**: last goal speed `= 10.0f`; reset; thrust `= -1.0f`; steering `= 0.0f`; brake `= 0.0f`;
     emergency brake `= false`; a function-scope `const static float` 0.8f; `if` (evasion timer `> 0.8f`)
     setter with 0.
   * **4 (race finish)**: a local vector **finish** `=` element [count − 1]'s position (copy); a local vector
     **to finish** `=` finish `-` the vehicle's position; a local float `=` its "normalise safely" (not used
     afterwards; the result is popped). `if` (distance left on the path segment +0x104 `> 0.1f` `&&` to finish
     inline dot the vehicle's direction `> 0.0f`): 0x0054C900 (steer at, `(const vector&, float)`) with (to
     finish, 200.0f). `else`: 0x00453F80 on the singleton; a local `IntersectionObject*` `=` the headed
     intersection; a local direction `=` 4 (straight); 0x004504A0 with (closest waypoint by reference, the
     constant 1 through a stack slot, the member path, the address of the local, the direction, `false`);
     then at-end-of-path `= false`, arrived `= true`, going-to `= false` (one byte write, with the closest
     waypoint `= 0` stored in between); scripted waypoints `= NULL`; set the car-AI state to 1 (expanded);
     the setter with 0.
   (The material has a sixth branch for state 5 commented out; there is no code for it.)

## 11. 0x00552CA0: the flee obstacle check (`void (const frame-time&)`, `ret 4`)

No exception frame (0xDC bytes of locals). Used by the collision-conditions check (0x005542D0) and by the tail
update.

1. `if` (change-lane timer `> 0.0f`) `return`.
2. A local float **old shift** `=` lane shift; lane shift `= 0.0f`.
3. A local `const` motion-state reference and a local `const float` of its heads-up speed z: never used (no
   code). A local `const` pointer **block** `=` 0x004D0B10 on the engine vehicle. Two local `const` vectors,
   **mine** `=` the vehicle's position and **ahead** `=` its direction (copies).
4. A function-scope `const static float` 2.5f; a local float **reach** `=` it; `if` (state `== 2`) { a second
   function-scope `const static float` 8.0f; reach `=` it; }.
5. A local `VehicleObject*` **for whom** (uninitialised).
6. A local float **my reach** `=` the inline maximum of (0x0054BFD0 (stopping distance, called), reach). The
   compiler keeps it in the same slot as reach.
7. A local `int` **cars** `=` the active-car set's count (LAYOUT §5: the script-object pointer at 0x0082EA78,
   read through 0x004BF5D0; the count is the `short` at set +0x38).
8. Two local `bool`s, **in front** `= false` and **change lanes** `= false`.
9. A local float **width scale** `= 0.6f` (folded). A local capsule (the math library's capsule: centre, axis,
   half length, radius; built inline, 32 bytes) from: centre `=` mine `+` (block's length forward `*` the last
   steering heading +0x88) `+` (my reach `*` the last steering heading `* 0.5f`); axis `=` the last steering
   heading; half length `=` my reach `* 0.5f`; radius `=` block's half width `*` width scale. (A debug
   rectangle follows; compiled out.)
10. A loop over the cars, with a signed counter that starts at 0, runs while it is less than the count, and is stepped with the pre-increment form — the set is fetched again through 0x004BF5D0 each time; element
    [i] is read from the set's array (+0x30) with the index as a `short`, and `static_cast` to
    `VehicleObject*` **other**:
    1. `if` (other `!=` the vehicle +0x94 `&&` other's vehicle type +0xC8 `== 1`) — a block:
       1. Local vectors **his position** and **his direction** (copies), **to him** `=` his position `-` mine.
       2. `if` (to him inline dot ahead `< 0.0f`) `continue`.
       3. A local float `=` to him's "normalise safely" (not used afterwards).
       4. A local engine pointer `=` 0x00636740 on other; a local float **his speed** `=` its heads-up speed z;
          a local `const` pointer **his block** `=` 0x004D0B10 on it.
       5. A local `int` **his lane** `= -1`; a local `CarAIBehavior*` **his AI** `= NULL`; `if` (other's
          vehicle-AI pointer +0xCC) { his AI `=` it (a C-style cast); his lane `=` his AI's inline "current
          lane"; }.
       6. A local `int` **my lane** `=` the inline "current lane" (the compiler puts it in reach's slot).
       7. A local `bool` **towards me** `=` (his direction inline dot ahead `< 0.0f`).
       8. A local `bool` **must avoid** `= false`; then `if` (`!` his AI `||` his AI's state `!= 2`) must avoid
          `= true`; `else if` (`!` towards me `&&` "nearly equal" (lane shift, 0.0f) `&&` my lane `==` his lane
          `&&` his speed `<` the metres-per-second getter) must avoid `= true`; `else if` (towards me `&&` (`!`
          "nearly equal" (lane shift, 0.0f) `||` (the road path's "is a valid street" `&&` one-way))) must
          avoid `= true`. Here "nearly equal" is the **out-of-line** 0x00402A40 (default tolerance 1e-5).
       9. `if` (must avoid) — a block:
          1. A function-scope `const static float` 8.0f; a local float **stretch** `=` the inline minimum of
             (his speed `*` his speed `*` step, 8.0f). (The game multiplies his speed by the step and then by
             his speed again.)
          2. A local float **half length** `=` (his block's length forward `+` stretch `+` his block's length
             backward) `* 0.5f`; a local float **middle** `=` his block's length forward `+` stretch `-` half
             length.
          3. A local `const` matrix reference to other's transform; a local box (the math library's oriented
             box, constructor 0x00420D50: `(const vector& centre, vector row 0, vector row 1, vector row 2,
             const vector& half sizes)`, the three rows **by value**) with (his position `+` middle `*` his
             direction, the three rows of the transform, (his block's total height `* 0.5f`, his block's half
             width, half length)). (A debug rectangle follows; compiled out.)
          4. `if` (0x00667FD0 (`__cdecl`, capsule against oriented box, `bool (const capsule&, const box&)`)):
             in front `= true`; change lanes `= true`; for whom `=` other.
11. `if` (change lanes) — a block:
    1. A function-scope `const static float` 0.7f; change-lane timer `=` it; `if` (fleeing bit) { a
       function-scope `const static float` 1.0f; change-lane timer `=` it; }.
    2. The other-vehicle pointer member +0xC8 `=` for whom (0x004BF5B0).
    3. `if` (the road path's "is a valid street" `&&` lanes in my direction `> 1`):
       1. A local `int` **lane** `= -1`; `if` (current lane `== 1`) lane `= 2`; `else` lane `=` current lane
          `- 1` (the inline getter is expanded twice, each time with its own validity call).
       2. Local `int`s **from** `=` the start intersection and **to** `=` the end intersection; `if` (the path's
          inline "crosses a sub-zone") to `=` the first sub-zone intersection.
       3. `if` (0x0044C320 on the start nav mesh with (the member path, from, to, the first step cell, and a
          fifth parameter the source does not write: the game pushes 1)): "shift to lane" with lane (by
          reference); two floats in one declaration, a vector, closest waypoint `= 0`; 0x0054D110 with (mine,
          the count as `int`, the closest waypoint, …).
    4. `else if` (the road path's "is a valid street" `&&` `!` one-way): `if` (inline "nearly equal" (old
       shift, 0.0f)) { lane shift `=` the road width at the closest waypoint `* 2.0f` (the game adds the value
       to itself); `if` (fleeing bit) { a function-scope `const static float` 4.0f; change-lane timer `=` it;
       } }.
    5. `else`: `if` (inline "nearly equal" (old shift, 0.0f)) { lane shift `=` the road width at the closest
       waypoint `* 1.5f`; `if` (fleeing bit) { a function-scope `const static float` 4.0f; change-lane timer
       `=` it; }; `if` (0x00401330 (`__cdecl`, "random unsigned in a range") with (0, 1)) lane shift `*=
       -1.0f` (a multiply by the constant −1, 0x007495E8, not a sign change). }
12. `if` (in front): 0x0054C050 (honk, called); 0x0054DA30 (taunt, called); collision state +0xB4 `= 2`;
    obstacle directly ahead +0x170 `= true`.

## 12. 0x0054CD70: check for being stuck — notes and answers to SPEC-025 A.9

SPEC-025 A.9 still describes it. The writing session reached 212 of 218 bytes and asked three questions
(its questions file of 13 December 2026). The answers, each checkable on the game's instructions:

**Is the clamp used anywhere but in the one compare?** No. It is a named, non-`const` float local, declared
with its initial value on one line, and the very next statement is the test that reads it. Nothing else reads
it. In the game it never reaches memory: it stays on the float stack from the second minimum to the compare.

**Is the compare written with the clamp expression inside it?** No. The test is a plain "my speed is less
than the clamp" between two named locals, with the speed on the left. The game loads the speed from its
stack slot on top of the clamp and compares with the instruction that pops both.

**Is "my speed" worked out before or after the clamp, and where is the absolute value taken?** The source
declares things in this order inside the block: the desired speed; a `const` reference to the engine
vehicle's motion state; the speed, a `const` float; the function-scope constant 8; the clamp. The absolute
value is taken in the speed's own declaration, around the heads-up speed along z read through the reference.
The game's instructions run in a different order from that, and the order is the compiler's:

1. The first minimum. The metres-per-second value (the km/h member times 1/3.6) is loaded and compared with
   the last goal speed in memory. The goal speed replaces it only when the goal speed is strictly the
   smaller. In terms of the helper's two arguments, the goal speed is the first and the getter's value the
   second, and the form is "when the first is less than the second, the first, otherwise the second".
2. The result is multiplied by 0.125 at once (the division by the constant 8, folded) and stays on the float
   stack.
3. The engine vehicle pointer is read, and the raw bits of the heads-up speed are read into a register.
4. 10.0 is loaded. The raw, still signed, speed bits are stored to the function's one stack slot. Then 10.0 is
   compared with the scaled value and popped.
5. The register is masked with 0x7FFFFFFF and stored to the same slot a second time. So the slot is written
   twice, first unmasked and then masked, and the mask is done on a register holding the 32 bits as an
   integer. This absolute-value helper is a different inline from the one inside "nearly equal" (SPEC-077
   §3 and §6), which clears the top bit with a byte-sized mask directly in memory. The two-store shape is
   what a helper gives that takes the float by value, treats that copy's bits as an integer to clear the sign
   and hands the copy back.
6. The second minimum has the same form as the first, with the literal 10.0 as the first argument and the
   scaled value as the second: 10.0 is picked when 10.0 is strictly less than the scaled value, otherwise the
   scaled value is kept.
7. The masked speed is loaded from the slot and compared with the clamp, popping both. When the speed is
   strictly less, the timer is advanced; otherwise the timer is set to zero.

Other facts for a close attempt. The function's whole frame is that one 4-byte slot, made by a single push of
a register. The step is read through the argument after the compare. The timer is advanced by loading the
step first and adding the stuck timer to it, then storing; that is the reverse operand order from the same
kind of statement in "process" (§1, step 2). The stuck bit is set by an "or" with 2 on the register copy of
the byte read at the top of the function, which is then written back. The 0.7 and the 1.25 are constants,
not guarded statics.

## 13. 0x00450190: the path manager's "build a road path to a destination" (not in the material)

The material only calls it. From the two callers (§7 step 2.6, §8 step 2.5.2): a `__cdecl` function of six
parameters, `int (int& closest waypoint, const int& lane, RoadPath& path, IntersectionObject** headed, const
vector& destination, bool)`, returning a road-graph solution result (§0, common fact 6). It begins with
0x0044ED80 (the path manager's "is the nav mesh loaded") and builds with 0x0044C320 and 0x0044D580 on a local
`RoadPath`. Its body needs the engine's path-manager source, which this reading did not have.
