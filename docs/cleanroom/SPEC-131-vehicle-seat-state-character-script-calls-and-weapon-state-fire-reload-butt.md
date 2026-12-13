# SPEC-131: the character's vehicle-seat state, five character script calls and the weapon state's fire, reload and butt steps: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the character folder: the vehicle-seat
state source with its header and name list, the weapon state source with its header, and the character script
bindings). Every step was then read again in the PC 1.00.2 game at the addresses given and says what the game
does. No code was compiled for this page; nothing here is confirmed by a match.

Two of the three owners have no name in the game (no run-time type record, no text) and none in this
repository, so this page calls them by what they are and where they sit:

* **the seat object**: the character's vehicle-seat (driver or passenger) state, held by value inside the
  character at +0x2E8. It has no virtual table. Its constructor is at 0x00580BE0.
* **the weapon object**: the character's weapon state, a separate object that points back at its character.
  It has no virtual table either. Its per-frame step is at 0x0058E740.

The third owner is the set of `CharacterObject` script calls (the `Script::CharacterObject_RequestAnimation` family in this repository).

## The list

Every function on the list is in the material; none was already on another page.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x005827B0 | 374 | seat object | start sitting as a boat passenger | S |
| 2 | 0x00582930 | 230 | seat object | passenger, ride step | S |
| 3 | 0x00582A20 | 543 | seat object | is the space beside a door clear (ray) | S |
| 4 | 0x00583120 | 267 | seat object | bail-out finished | S |
| 5 | 0x00583230 | 408 | seat object | yacht exit into the water (fade callback) | S |
| 6 | 0x005833D0 | 214 | seat object | boat exit by bailing | S |
| 7 | 0x005834B0 | 156 | seat object | is the boat moving forward | S |
| 8 | 0x00583550 | 93 | seat object | blend the target weight toward a goal | S |
| 9 | 0x005835B0 | 173 | seat object | driver, start targeting | S |
| 10 | 0x00583660 | 173 | seat object | passenger, start targeting | S |
| 11 | 0x005837B0 | 483 | seat object | start the rail shooter | S |
| 12 | 0x005839A0 | 125 | seat object | enter by entry name | S |
| 13 | 0x00583D70 | 414 | seat object | boat exit onto a dock (fade callback) | S |
| 14 | 0x00583FC0 | 348 | seat object | boat passenger step | S |
| 15 | 0x005843A0 | 130 | seat object | helicopter exit | S |
| 16 | 0x00585330 | 705 | seat object | boat exit (choose dock or yacht) | S |
| 17 | 0x00585600 | 702 | seat object | sitting down in a boat | S |
| 18 | 0x00585D70 | 354 | seat object | entering a car | S |
| 19 | 0x00585F00 | 204 | seat object | car update | S |
| 20 | 0x005872B0 | 176 | `CharacterObject` script call | request an animation | S |
| 21 | 0x00587CE0 | 523 | script file helper (no class) | build a vocal record from script words | S |
| 22 | 0x00587EF0 | 129 | `CharacterObject` script call | request a vocal | S |
| 23 | 0x00587F80 | 215 | `CharacterObject` script call | request a vocal after a target finishes | S |
| 24 | 0x005880B0 | 274 | `CharacterObject` script call | attach an object | S |
| 25 | 0x00588370 | 220 | `CharacterObject` script call | apply damage to the grapple partner | S |
| 26 | 0x0058BC60 | 238 | weapon object | fire the secondary (alternate) mode | S |
| 27 | 0x0058BFE0 | 349 | weapon object | vehicle-mounted fixed weapons step | S |
| 28 | 0x0058C140 | 267 | weapon object | set the weapon state | S |
| 29 | 0x0058C290 | 988 | weapon object | execution move step | S, not yet written |
| 30 | 0x0058C670 | 1,440 | weapon object | melee attack step | S, not yet written |
| 31 | 0x0058CD60 | 326 | weapon object | alternate fire button request | S |
| 32 | 0x0058CEB0 | 258 | weapon object | is firing allowed now | S |
| 33 | 0x0058D0A0 | 821 | weapon object | reload step | S |
| 34 | 0x0058D3E0 | 370 | weapon object | weapon-butt step | S |

Owners: seat object 19, `CharacterObject` script calls 5 plus one file helper, weapon object 9.

## Layout used

**Seat object** (inside the character at +0x2E8; the constructor at 0x00580BE0 sets these):
+0x00 state (int, 0), +0x04 next state (int, 0), +0x08 sub-step (int, 7), +0x0C animation type (int, 0),
+0x10 seat number (byte, 0xFF), +0x11 exit door (byte, 0xFF), +0x14 target weight (float, 0.5),
+0x18 and +0x2C two door-check records of 0x14 bytes each, +0x40 force (0), +0x44 duration (0),
+0x48 a 4x4 matrix (identity), +0x88 and +0x89 bytes (0), +0x8A byte (1), +0x8B byte (0),
+0x8C the owning character (pointer), +0x90 the vehicle as a script handle (looked up with `LookUpHandle`),
+0x94 a 16-bit inventory id (0).

File-level data used below: a 64-bit collision mask at 0x00825EB0/0x00825EB4 filled from
"CollisionVehiclePropRayBehaviourGroup"; a teleport flag byte at 0x00825EB8; a lock ticket at 0x00825EBC;
two writable seven-byte text buffers "Seat0" at 0x007CF8C4 (digit at 0x007CF8C8) and "Entry0" at 0x007CF8CC
(digit at 0x007CF8D1) which act as the static arrays of two small name helpers that the game always expands
in place (write '0' plus the seat byte into the digit, then make a key with 0x006DC190(text, 0), caller
removes 8 bytes); the targeting step 0.065 at 0x007CF8A8; the vector (0, 0, -1) at 0x007CF8B8; the zero
vector at 0x00831664; and a table of animation-name text pointers from 0x007CF7E8 to 0x007CF8A4 (for
example 0x007CF810 "Steer_Forward", 0x007CF818 "TM_Vehicle_Car_Seat_Pass", 0x007CF81C the name ending Target_Back,
0x007CF820 the name ending Target_Pass). The main character pointer is at 0x00825A78.

**Weapon object**: +0x00 inventory set id, +0x04 weapon as a script handle (every use goes through
`LookUpHandle` again, the game never keeps the result between uses), +0x08 character, +0x0C weapon state
(int), +0x10 delay-fire timer, +0x14 last fire time (unsigned milliseconds), +0x18 time since put away,
+0x1C vehicle reload start time, +0x20 last weapon id, +0x24 primary button (short), +0x26 alternate button
(short), +0x28 reload wanted (byte), +0x2A alternate fire wanted (byte), +0x2B fixed vehicle weapon armed
(byte), +0x2C endless ammo (byte). Weapon states used here: 0 idle, 1 fire, 5 reloading, 7 weapon butt.
Game time in milliseconds is the int at +0x2C of the object pointed to by 0x0080AC04.

The character's intention block sits at character +0x1B0; its button words used here are +0x16 (primary
fire), +0x18 (alternate fire) and +0x28 (reload, read as character +0x1D8). Button values: 0 up, 1 pressed,
2 held. Animation priorities are read from memory, not immediates: 0x007CF5A8 (10), 0x007CF5B0 (20),
0x007CF5B8 (100).

## 1. Start sitting as a boat passenger (0x005827B0)

Callers 0x00584141 and 0x00584496. Has an exception frame (one temporary name).

1. Look up the vehicle handle at +0x90 and ask it for its active object (0x00636650); keep that, and the
   address of its engine part at active object +0x48.
2. Look up the vehicle handle again and write -1 into the vehicle's engaged-door word at +0xE4.
3. Make the "Entry" key for this seat (in-place helper, see layout) and ask the engine part for that joint's
   index with 0x004D1850(key, 1); the 1 is a default argument and is really pushed. Then do the same with the
   "Seat" key. The two indexes are separate values (one in a kept register, one in the return register).
4. If either index is -1: clear state and next state (both 0) and return.
5. Otherwise make the "Entry" key again and detach it from the active object with 0x006365B0(key). Then make
   the "Seat" key and attach the character's object id (character +0x10) at it with
   0x006365A0(id, key, address of the zero vector, address of the (0, 0, -1) vector).
6. Build a temporary name from the text at 0x007CF818 ("TM_Vehicle_Car_Seat_Pass") with 0x00668440 and pass
   its address to the character's seat-animation request at 0x005749D0; destroy the temporary with
   0x005E1BB0.
7. Set the sub-step to 4.

## 2. Passenger ride step (0x00582930)

1. Store 0.5 into the target weight (+0x14) and pass the same 0.5 to the character's 360 weight setter at
   0x00572F60.
2. Compare the seat byte unsigned: above 1 picks the back-seat targeting name (0x007CF81C), otherwise the
   front passenger targeting name (0x007CF820). Request it through 0x005749D0 with a temporary name (same
   shape as §1 step 6).
3. Set the sub-step to 1 and store the result of 0x005824A0 (the current target weight) back into +0x14.

## 3. Is the space beside a door clear (0x00582A20)

Takes one pointer (the door record); the callee removes 4 bytes. Returns a byte.

1. A function-level static 64-bit mask at 0x00825EE0/0x00825EE4 is guarded by bit 1 of 0x00825EE8. On first
   use it is filled from "CollisionAILineOfSightBehaviourGroup" with bit 63 also set. The game builds it but
   the ray below does not read it: the ray uses the file mask at 0x00825EB0. Keep the guarded static; it is
   dead in the game but still present.
2. Take the seat-side start point from the record, raise it by 0.8 (0x007303C8), then build the end point
   from the record's direction scaled by 0.2 and raised by 0.2 (0x007495EC).
3. Turn ray casting off on the character (0x00442CF0), cast the ray with 0x00424050 (the caller removes 0x28
   bytes; arguments in order: seat point, ray, address of the result, the file mask, 1.0, then 0, 0, 0, 1),
   and turn ray casting back on.
4. Return true when the ray call returned 0 (nothing hit).

## 4. Bail-out finished (0x00583120)

1. Look up the vehicle; when present call its slot at +0x7C with 0 (stop the roll).
2. End game state 0xA with 0x004F65B0.
3. Clear the 16-bit inventory id at +0x94.
4. Clear state and next state.

## 5. Yacht exit into the water (0x00583230)

A plain function used as a fade callback; its one argument is the seat object.

1. Measure the boat's length forward and backward from its template and choose the backward side when the
   forward length is the smaller one (strictly less), otherwise the forward side.
2. Build the drop point on that side and push it out a further 5.0 (0x00764544).
3. Turn the character's collision off through its slot at +0xA8, tell the character that the exit started
   through its slot at +0x118, and move it to the drop point through its slot at +0x74.

## 6. Boat exit by bailing (0x005833D0)

1. Copy the character's transform (sixteen words from character +0x34) into a local matrix, replace row 2
   with the boat's direction, and hand the local to the character through its slot at +0x80.
2. Through the intention at character +0x1B0 call 0x00570890, then 0x00570A00.

## 7. Is the boat moving forward (0x005834B0)

1. Get the vehicle engine (0x00636740), read the thrust state at engine +0x1AC and its steering word at +4.
2. Compute (steering + 1.0) times 0.5 using 1.0 at 0x00763FFC and 0.5 at 0x007644EC and compare it with the
   thrust value; return the comparison.

## 8. Blend the target weight toward a goal (0x00583550)

Takes the goal as a float.

1. Form the difference goal minus the member at +0x14; take its absolute value by clearing the sign bit.
2. When that absolute value is greater than the step at 0x007CF8A8 (0.065): if the difference is above zero
   return member plus step, otherwise member minus step.
3. Otherwise return the goal.

## 9. Driver, start targeting (0x005835B0)

No callers in the game. Request "Steer_Forward" (0x007CF810) through 0x005749D0 with a temporary name
(exception frame), then set the sub-step to 2.

## 10. Passenger, start targeting (0x00583660)

Same shape as §9 with the seat-pass name at 0x007CF818 and sub-step 4.

## 11. Start the rail shooter (0x005837B0)

Takes three words; the callee removes 0x0C bytes.

1. The game expands the low-level vehicle exit in place here (no call).
2. The entry template is reached as vehicle +0xAC, then its handle at +0xA0 is looked up, then the animation
   type is read from +0x24 and stored at +0x0C.
3. A seat number of at least 4 takes the mounted-gun path (enter the mounted weapon by id, then attach to it);
   any other seat attaches at the seat key as in §1 step 5.
4. Set next state 0, state 5, sub-step 6, and request "Steer_Forward".

## 12. Enter by entry name (0x005839A0)

Takes a name key; the callee removes 0x10 bytes. Three entry keys are kept in statics at 0x00825ED0,
0x00825ED4 and 0x00825ED8. The first two are tested with ordinary branches; the third is folded into a
branch-free value: ((name differs from the third) minus 1) AND 3. The result picks the entry and is passed
to 0x00582EE0. Finally the character's renderable is told to stop level-of-detail switching through its
slot at +0x9C.

## 13. Boat exit onto a dock (0x00583D70)

A fade callback (plain function).

1. Ask the active object for its exit position through its slot at +0x10.
2. When the character holds passenger role 1 on the vehicle, bail out with 0x00583A20(null, false, true).
3. Place the character at the exit point plus half of the matrix's row 2, with the height raised by 0.5.

## 14. Boat passenger step (0x00583FC0)

The switch on the sub-step is compiled as a chain of subtractions, not a table. The case that sets sub-step
4 shares its tail with another case. States 0, 1 and 2 each make a temporary name inside the exception frame.

## 15. Helicopter exit (0x005843A0)

1. The seat test in the game is unsigned: seat above 0 goes on; otherwise seat at most 3 goes on. Both arms
   continue, so the test never stops the exit; keep it, it is in the game.
2. Copy the vehicle matrix into +0x48, call the exiting-vehicle step (0x00584150), return true.

## 16. Boat exit, choose dock or yacht (0x00585330)

1. A static key at 0x00825EEC guarded by bit 1 of 0x00825EF0 is made from "YachtBoatTemplate" with
   0x006DC230(text, 0).
2. The boat's template hash (template +0xC) is compared with it. A yacht uses the water callback (§5, at
   0x00583230); anything else uses the dock callback (§13, at 0x00583D70).
3. Both paths share one fade-request tail: 0x005CD400 is called with ten words, the caller removes them,
   in this order: 0.5, 0, 0.5, 0, 0, 0, callback, the seat object, the done callback, 0. Both paths pass
   the same done callback, 0x00581AB0 (two identical bodies folded into one).

## 17. Sitting down in a boat (0x00585600)

1. Send a meta message 0x40 plus (holder +0xB0 equals 2).
2. The gunner-seat test and the seat-1 test are both expanded in place; the second writes '1'
   into the "Seat" buffer and pushes a default 0.
3. Fade the vehicle out through its slot at +0xC4 with (5.0, 0) and mark it fading for delete through +0xCC.
4. Two entry keys are statics with their own guard bits (bits 1 and 2 of 0x00825EFC): 0x00825EF8 from
   "Entry0" (the text at 0x0074314C) and 0x00825EF4 from "Entry1" (0x00749608).
5. The wait helper is expanded: next state 1, state 8. Then set +0x8B to 1.

## 18. Entering a car (0x00585D70)

1. With no vehicle: clear state and next state, return.
2. Read the engaged door at vehicle +0xE4.
3. The test for the character leaving the vehicle is expanded in place: state not 0 and next state 6 or 7.
4. A kick-out flag is kept as a stack local.
5. Finish with next state 3 or 4, sub-step 0 and state 8.

## 19. Car update (0x00585F00)

Takes one word; the callee removes 4 bytes. States 1 to 7 go through the jump table at 0x00585FB0; any
other state returns.

* 1 (entering): when the character is the main character, no screen effect has a callback (0x005CC830),
  and the physics attributes (0x004C6B90 on the active object +0x67C) have their +0x26C flag set, enter as
  a bus with 0x00585EE0(0). Otherwise, when the teleport flag at 0x00825EB8 is clear, run §18.
* 3: call 0x00583F70. 4: call 0x00584120. 6: call 0x00584150. 7: call §4 (0x00583120).
* 2 and 5: return.

## 20. Script: request an animation (0x005872B0)

1. With exactly four words: the temporary name lives in the argument-count slot of the caller's frame; the
   priority is the number of the fourth word through the imported text-to-int at 0x0072F1F0. The trailing
   0 is pushed before the name is built. Call `CharacterObject::PlayAnimation`(&name, priority, 0).
2. Otherwise use a local name, the priority read from 0x00825B3C and the same trailing 0.

## 21. Build a vocal record from script words (0x00587CE0)

A plain function with a hidden return pointer: (return record, character, word count, words); the caller
removes 0x10 bytes.

1. The interrupt flag is kept in the words argument's slot and the pass-through flag in the count's slot; a
   back-door flag is a local byte. Text-to-bool is 0x004C05C0; text-to-int is the import, held in a
   register for all its uses.
2. A mix word that is the text 0 means no mix (null).
3. The record is built with 0x0041A5A0. Names are made with 0x006EB7A0(text, 1), the 1 being a default
   that is pushed; they are assigned with 0x006EB9D0 and destroyed with 0x006EBBD0.
4. Priority letter: 'n' gives 0; 'h' or 's' gives 1; stored at record +0x0C. Handling at +0x28 starts at 0
   and becomes 1, 2 or 3 from its word. Mix at +0x10, fade in at +0x1C, fade out at +0x20, extend at +0x24.
5. Copy-construct the result into the return record with 0x0052C700, then destroy the local's +0x10 name and
   then its +0 name.

## 22. Script: request a vocal (0x00587EF0)

Build the record with §21, hand it to the character's vocal request at 0x00571F50, then destroy the record's
names.

## 23. Script: request a vocal after a target finishes (0x00587F80)

1. `FindObject`(third word, 0), then a run-time cast from the script object type to the character type.
2. A shared counter is built by 0x00529C40 in the words argument's slot; 0x0057C4B0(&counter, 2000) where
   2000 is a pushed default.
3. Run §21 with count minus 1 and words plus one word, then 0x00576E90(&record, &counter).
4. Destroy the counter with 0x0052C290.

## 24. Script: attach an object (0x005880B0)

1. Find the object first by number (0x00443A30(number, 0) and a cast to the game object type); when that
   fails, by name (`FindObject`(text, 0) and the same cast).
2. Joint above 0: read the sixth word then the fifth word as vectors (0x004C11A0, two temporaries) and call
   0x005722C0(id, joint, &position, &direction).
3. Otherwise make a key from the joint name (0x006683B0), pass it through 0x00409360, and call 0x005723F0
   with the joint index.

## 25. Script: apply damage to the grapple partner (0x00588370)

1. Get the grapple partner with 0x00402180 on character +0x1AC.
2. Build a damage record with 0x005745C0(0), set its type to 8 with 0x00571A60, store the amount and the
   killer id.
3. Amount above 0 and (partner health minus amount) at most 0: call 0x00402140(1, 0). Amount below 0: call
   0x00402140(1, 1). Otherwise pass the record to the damage handler at 0x00578DB0. Partner health is read
   with 0x006E51D0 on the partner's parent +0x50.
4. Destroy the record with 0x00402380 on every path.

## 26. Fire the secondary mode (0x0058BC60)

Caller 0x0058D6E1. Returns a byte. No exception frame.

1. Work out the intention (character +0x1B0, or null with no character). The alternate button is read in
   place: for the main character the word at +0x26, else the intention's word at +0x18. Sign-extend it.
2. Look up the weapon and call its slot at +0x124 with one byte: (button equals 2). Keep the result as
   fired.
3. Look up the weapon again and call its slot at +0x12C (has a separate alternate clip). When true: play the
   recoil step (0x0058B5E0) only if fired, then go to step 5.
4. When false: look up the weapon and ask 0x0060D720 (automatic). If automatic: when 0x0060D590 (has burst)
   is false, fired becomes true; when it is true, fired becomes true only if 0x0060D5C0 (ammo left in the
   burst) is true, otherwise fired stays as it was. If not automatic: recoil only if fired.
   The recoil call is shared by the two recoil-if-fired arms in the game.
5. When fired: store game time into +0x14. Then, when the character is the main character (in-place
   pointer compare with 0x00825A78) and 0x005722B0 on it returns false, call 0x005EE510 (rage-mode count).
6. Return fired.

## 27. Vehicle-mounted fixed weapons step (0x0058BFE0)

Takes one byte (shut down); the callee removes 4 bytes. Callers 0x0058D58F and 0x0058E7B9.

1. A local armed byte starts at 0. Get the vehicle twice with 0x005755D0 (the first result is kept); with
   no vehicle go to step 6.
2. Driver test, in place: the seat object (character +0x2E8, address tested for null) has state 3.
3. When not the driver and the armed member +0x2B is 0, go to step 6.
4. Ask the vehicle for fixed weapon 1 (0x00638580) and fixed weapon 2 (0x006385A0). When both are null go to
   step 6. When the driver has no weapon of its own (weapon handle looks up null) and shut down is false,
   armed becomes 1.
5. The shut-down argument's slot is reused for firing. When armed: call the fire-button helper
   0x0058B940; equal to 1 sets firing, otherwise call it again (the game does not reload the object
   register: the helper leaves it unchanged) and equal to 2 sets firing. Then the button is read again in
   place (main character: +0x24; else intention +0x16) and held is (button equals 2). For weapon 1 then
   weapon 2, each only when present: when firing, set its owner to the character with 0x0060E7E0 and call
   its slot at +0x120 with held; otherwise call 0x0060FA20 (release).
6. Expanded setter: when armed differs from +0x2B, store it and call 0x0058B6C0 with the looked-up weapon
   (refresh the weapon display).

## 28. Set the weapon state (0x0058C140)

Takes the new state; the callee removes 4 bytes.

1. Same state: return.
2. Has a fire walk: weapon present and (automatic, 0x0060D720, or weapon type 0x0058BA50 equals 5).
3. Without it, store the state.
4. With it and new state 1: request the "Fire" walk type with 0x00572140(&name, 0). The name is a static
   at 0x008272B8 guarded by bit 1 of 0x008272BC (exit clean-up 0x0072D670). Store the state.
5. With it and new state 0, coming from 1: the delay is a static int at 0x007D1550 holding 400, not guarded.
   When the character is the main character (a call to 0x004019A0 here, not in place) request "GunsUp"
   (static 0x008272B4, guard bit 2, exit clean-up 0x0072D660) and store. Otherwise compare (last fire
   time + delay) with game time unsigned: when it is at least the game time, do not store; otherwise request
   "GunsUp" and store.
6. Any other new state: store.

## 29. Execution move step (0x0058C290): not yet written

Identified by its game text ("ExecutionFront", "ExecutionBack", "duck_execution" and the formatted
"MgACTION_Execution( %d );" line) and by its place in the per-frame step. Not yet written.

## 30. Melee attack step (0x0058C670): not yet written

Identified by its place in the per-frame step and its calls. Not yet written.

## 31. Alternate fire button request (0x0058CD60)

Caller 0x0058D962. Returns a byte.

1. Intention as in §26 step 1.
2. Weapon present and 0x0060D7F0 (has alternate fire) false: clear +0x2A, return false.
3. Weapon present and the intention's alternate word (+0x18) equal to 0: reset the burst with 0x0060D5B0.
4. Weapon present and has burst (0x0060D590) and no ammo left in it (0x0060D5C0): return false.
5. Ready is true when the weapon is mounted (weapon present and its slot +0x138), else when it is a hand
   weapon (no weapon, or its slot +0x13C true), else when the character is sniping (0x005729C0); otherwise
   ready is the result of 0x0058B5A0 (ready to fire: out of wall cover, or the delay timer reached).
6. When the intention's alternate word is 1 or 2, set +0x2A.
7. When +0x2A is set and ready is true: clear +0x2A and return true. Otherwise return false.

## 32. Is firing allowed now (0x0058CEB0)

Caller 0x0058D7FB. Returns a byte.

1. Call the targeting getter 0x006112E0 and ignore the result (only a debug check used it).
2. When the character is outside any vehicle (0x00572880) and not in a mounted weapon (weapon present and slot
   +0x138) and its animation priority (`CharacterObject::GetAnimationPriority`) is at most the value at
   0x007CF5A8: false.
3. When in a vehicle, the seat object's address is not null, and 0x00580920 (seated) is false: false.
4. Action state from 0x0056BDC0; when present and 0x0056C900 (firing allowed) is false: false.
5. Dancing (0x00572E00): false. Aiming at a civilian (0x00572DE0) and `CharacterObject::CanShootPeds`
   false: false. On the phone (0x005725B0): false.
6. Weapon state neither 0 nor 1: false.
7. For the main character (in-place compare): weapon type (0x0058BA50, called twice) 0x14 or 0x15 and gun
   not up (0x005731B0): false.
8. Otherwise true.

## 33. Reload step (0x0058D0A0)

Caller 0x0058E7C7. Exception frame for one temporary name.

1. No weapon: return. Weapon is a hand weapon (slot +0x13C) and its type (0x0060D710) is not 5: return.
   Endless ammo (+0x2C): return. State neither 0 nor 5: return.
2. **Idle (0)**: "reload" starts false. When 0x005721D0 (upper-body animation running) is false: when the
   reload word (character +0x1D8) is 1 or 2, reload becomes the weapon's answer from 0x0060DBF0 (needs a
   reload). Then when the character is the main character (0x004019A0) and 0x0058BA80 (clip empty but ammo
   left) is true, reload becomes true. When reload: set state 5 through §28; for the main character post
   broker event 0xD9 (0x00430570 for the broker, then 0x004310C0 with 0xD9, 0 and a pushed default 0);
   in a vehicle store game time into +0x1C, else set +0x28.
3. **Reloading (5)**: for the main character call 0x005729F0 (reset sniper zoom). In a vehicle: when
   (+0x1C + 1000) is below the game time (unsigned), call the reload-finished step 0x0058CFC0. On foot:
   * When +0x28 is set and no upper-body animation runs: a wall-cover wait flag is true for the main
     character when the wall-cover object (0x0056C6E0, fetched afresh for each use) exists, is active
     (0x0056B9F0) and is not in cover (0x0056B9D0). The wait is a static float at 0x007D1558 holding 500.
     The last fire time is turned into a float as unsigned (adding 2 to the power 32 when its top bit is set),
     500 is added, and the result is compared with the game time as a float. When that sum is below the
     game time and the flag is false: make a temporary name "Reload" and pass it to 0x005721B0 (start the
     upper-body animation). When that succeeds: clear +0x28; ask the weapon's sound part (the object at
     weapon +0xA8, its slot at +8) for a player and, when there is one, call 0x004A6450(player, "reload");
     for the main character stop the pad rumble with 0x0060E0D0(0).
   * Otherwise: when no upper-body animation runs, call 0x0058CFC0; else for the main character when the
     weapon-changed byte at 0x008272AC is set, call 0x005721C0 (clear the upper-body animation).

## 34. Weapon-butt step (0x0058D3E0)

Caller 0x0058E7A2. Exception frame for one static's set-up.

1. In state 7 and with an animation priority of at least the value at 0x007CF5B8: set state 0 through §28.
2. Return when there is no weapon, or it is a hand weapon (slot +0x13C), or the character is not the main
   character (in-place compare), or it is in a vehicle (0x00572880), or 0x0057A870 (target locked) is false.
3. Return unless state is 0 and the intention's primary word (+0x16) is 2 or 1 (the game tests 2 first).
4. Get targeting (0x006112E0); with none return. Get the vector to the target with 0x006118B0 into a stack
   local, take its length with 0x00402AA0 and compare it with the static float at 0x007D155C (1.0, not
   guarded). Go on only when the length is below it.
5. Set state 7 through §28. A static name at 0x008272E8 (guard bit 1 of 0x008272EC, exit clean-up
   0x0072D700) is made from "PROXIMITYWEAPONATTACK" with 0x006683B0 and 0x006ECD80. Call
   `CharacterObject::PlayAnimation`(&name, value at 0x007CF5B0, 0): the material asks through a request
   helper that the game expands to this direct call with the trailing default 0 pushed.

## What to check first when building

1. The weapon object never keeps the looked-up weapon: each use calls `LookUpHandle` again. Writing it once
   into a local will not match.
2. The main-character test is an in-place pointer compare in §26, §27, §31, §32 and §34, but a call to
   0x004019A0 in §28 and §33.
3. Priority limits and the reload wait and butt distance are loaded from memory (0x007CF5A8, 0x007CF5B0,
   0x007CF5B8, 0x007D1558, 0x007D155C, 0x007D1550), not encoded as immediates.
4. §27's second call to 0x0058B940 needs the compiler to know that helper leaves the object register alone.
5. The seat object's name helpers write into the static "Seat0"/"Entry0" buffers before every key; they are
   expanded in place, never called.
6. §3 keeps a guarded static mask that the ray does not use.
7. §16's two done callbacks are one folded function in the game.
8. §8's absolute value is a sign-bit clear, and its compare is greater than the step.
