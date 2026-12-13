# SPEC-121: `AIBehavior`: reset, task retired, stimuli, weapon pick-up, defend position, mounted gun, path failure and NPC separation

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the AI behaviour's source and header,
and the pick-up spawner's header). Every step below was read again in the PC 1.00.2 game at the address given
and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members of the behaviour are named as in [LAYOUT-AIBehavior](LAYOUT-AIBehavior.md). These fourteen
functions had no class in the class map; all of them are `AIBehavior` members in the behaviour's own source
file (one is a static member).

| § | Address | Size | What it is | Verdict |
| :--- | :--- | ---: | :--- | :--- |
| 1 | 0x005013C0 | 491 | reset the behaviour (called from the character's reset, 0x0057BD50) | S, written |
| 2 | 0x00501690 | 331 | a task has been retired (called from the character, 0x00572560) | S, written |
| 3 | 0x00501910 | 178 | try to make an event packet the new best stimulus | S, written |
| 4 | 0x00501FE0 | 259 | pick up a weapon (and drop the old one as a pick-up) | S, written |
| 5 | 0x00502140 | 128 | static: does any NPC have this character as its target to engage | S, written |
| 13 | 0x00502290 | 2,043 | fill in the per-frame process data (called from the update 0x00508CC0 and from the pedestrian-navigation update 0x00508930) | S, not yet written |
| 6 | 0x00502A90 | 2,119 | defend a position (called twice from 0x00503B20) | S, written |
| 7 | 0x005032E0 | 1,433 | use a mounted gun (called from the update 0x00508CC0) | S, written |
| 8 | 0x00503880 | 657 | look for a weapon to pick up (called from the update) | S, written |
| 13 | 0x00503B20 | 7,826 | the engagement update (called from the update) | S, not yet written |
| 9 | 0x005061E0 | 387 | movement: the path search has finished | S, written |
| 10 | 0x00506370 | 614 | steer apart from nearby NPCs | S, written |
| 11 | 0x005068F0 | 464 | is there an event about this character that needs a sight test | S, written |
| 12 | 0x00506AC0 | 485 | a sense event reaches this behaviour | S, written |

## 0. Things these functions share

### 0.1 Records read from the game

**The per-frame process data** (the first argument of most of these functions; see also
[LAYOUT-AICoverState](LAYOUT-AICoverState.md)): +0x00 this character; +0x04 the intention arbitrator;
+0x08 this character's position; +0x20 its direction; +0x58 the target's position; +0x64 the position to
move to for the target; +0x88 the flat vector to the target; +0x94 time since the target was seen (signed);
+0x9C distance to the target; +0xD0 this character's weapon; +0xD4 its weapon template; +0xE0 the shortest
weapon range; +0xE4 the longest; +0xE8 the shortest wanted range; +0xFC "within weapon range" (byte); +0xFF
"movement has been set" (byte).

**The move-options record** (0x2C bytes, default constructor 0x004FA510, which fills the speed by calling
0x005709A0 with (ring 1, 1.0)): +0x00 speed request (8 bytes), +0x08 tolerance (1.0), +0x0C point to avoid
(null), +0x10 avoid distance (0), +0x14 hard avoid (true), +0x15 move before the path is found (false),
+0x16 slow down at the end (true), +0x17 is a task request (true), +0x18 reserve (false), +0x1C a path
already found (null), +0x20 the "move finished" callback, +0x24 its user data, +0x28, +0x29, +0x2A
("force a new path search") and +0x2B, four bytes that start false.

**A smart position** (0x14 bytes): +0x00 an object id, +0x04 a vector, +0x10 a pointer to a function that
supplies the position. 0x004015D0 on one refreshes its vector from the supplier or from the object; 0x00401190
builds one from a vector (id 0, no supplier).

### 0.2 "The stop shape"

Several functions expand the behaviour's "stop" member in place. With the arguments these callers give,
the game does the following. In §1 it runs unconditionally; elsewhere it runs only when "the move was asked
for by a task" (+0x54E) is false, and the page says so where it appears.

1. "Moving to a destination" (+0x549), "the path search failed" (+0x551) and "a path is being worked out"
   (+0x54C) become false; the callback (+0xF4) and its user data (+0xF8) become null.
2. When the path (+0x9C) is still pending (0x0044CBF0 on it), 0x0044F8E0 with the path (caller cleans up)
   deletes its requests.
3. The move destination (+0xDC) is cleared (z, then y, then x), and then the last searched destination
   (+0xE8) is cleared the same way.
4. The collision-adjustment count (+0x548) and "move away active" (+0xA0) become 0. The last searched
   destination is set to −1000.0 in all three components (x, y, z in that order, the bit pattern
   0xC47A0000 held in a register).
5. "The move was asked for by a task" (+0x54E) becomes false.
6. 0x00509EF0 on the cover state (+0x2AC), its "notify stop".

### 0.3 Behaviour members called by address

0x004FF480 sets the engage target (one argument). 0x004FB5A0 (milliseconds, bool) sets how long to crouch.
0x004FDA10 sets the weapon to mount; 0x004FDAC0 sets the weapon to pick up (one argument each).
0x00501A30 (address of a position, address of an options record) starts a move. 0x00501D00 (same two)
starts a direct move. 0x004FB120 (address of a smart position, address of an options record, address of a
move-away parameters record) moves away from a point. 0x005019D0 (sense type, address of a position, range,
source character, null, null; the callee removes six words) asks whether a sense event exists and beats the
active stimulus. 0x004FF1B0 (sense type, address of a position, range, source character, script sense type,
address of a pointer to receive the best table event) asks whether a sense event exists at all.
0x004FE930 (an id) finds a line-of-sight record. 0x004FAA10 (my character, the other character, address of
a bool "aiming at me", address of a bool "gun up") asks whether the other character has a weapon.
0x00574010 on a character gives its behaviour.

## 1. 0x005013C0: reset

No arguments, plain return, no exception frame.

1. The stop shape (§0.2), without any test.
2. "Use the aim location" (+0x556) and "the aim was asked for by a task" (+0x555) become false. (The
   source's "clear the aim" member is expanded here and its test folds away.)
3. 0x004FF480 with null.
4. The target to engage: its id (+0x24C) becomes 0; the handle at +0x250 is assigned null (0x004BF5B0 with
   0); then, when `LookUpHandle` of +0x250 is not null, the id is read again from that object's +0x10. (The
   second part cannot happen but is in the game.)
5. "Dodge a melee attack" (+0x56C) becomes false and its timer (+0x354) 0. The byte +0x55A is loaded into a
   register here and not used.
6. The crouch member, expanded with a zero time: this character is `LookUpHandle` of +0x84. When it is on a
   mounted gun (0x005729B0), the crouch time (+0x220) becomes 0. Otherwise "crouch asked for by a task"
   (+0x55A) becomes false, 0x00572690 is called on the character (its result is not used), and the crouch
   time takes the game time (the word at +0x2C of the object whose pointer is at 0x0080AC04).
7. When `LookUpHandle` of the body bag (+0x98) is not null, its virtual slot +0x7C on it (the handle is
   looked up again for the call).
8. 0x004FE890 on `this` (clear the line-of-sight table).
9. 0x0050C220 on the current stimulus (+0x39C); 0x0050B600 on the staggered queue (+0x3EC).
10. The cover state is ended: 0x004ABE50 on +0x2AC with 0, then 0x004ABEC0 on +0x2AC.
11. When "uses attack-slot information" (+0x562) is true: 0x0051CBA0 on the object whose pointer is at
    0x00823A20, with `LookUpHandle` of +0x84; then the flag becomes false.
12. The task result (16 bits at +0x4DA) becomes 0; the thirteen register words at +0x4DC are cleared with one
    repeated store of zero words.
13. +0x524 takes the game time minus 10000.

## 2. 0x00501690: a task has been retired

One argument (the task), which is not used; the callee removes 4 bytes. No exception frame.

1. When "the move was asked for by a task" (+0x54E) is true: the stop shape, steps 1 to 6.
2. When "the aim was asked for by a task" (+0x555) is true: +0x556 and +0x555 become false.
3. When "has a gun-up request from a task" (+0x558) is true, it becomes false.
4. The byte +0x55A is loaded; the cover state's "task request" byte (+0x2ED, which is +0x41 of the cover
   state) and "cover object from a task" byte (+0x2EF, +0x43 of it) become false; then, when the loaded
   byte is true, 0x004FB5A0 with (0, that byte).
5. When "head tracking asked for by a task" (+0x559) is true: it becomes false, the head-tracking time
   (+0x210) becomes 0, and the head-track location (+0x214) is cleared (z, y, x).
6. "Dodge a melee attack" (+0x56C) becomes false and its timer (+0x354) 0 (both stored around the next look
   up).
7. When `LookUpHandle` of the engage target (+0x224) is not null: 0x004FF480 with null.
8. "Move before the path is found" (+0x54F) becomes false; the base priority (+0x435) takes the default base
   priority (+0x434).

## 3. 0x00501910: try to make an event packet the new best stimulus

One argument, the address of an event packet whose first word points to a table event (its first byte is
the priority); the callee removes 4 bytes. 0x50 bytes of locals, one temporary stimulus event. A byte
register holds **boost**, false.

1. The current stimulus is replaced when 0x0050C1E0 on it (+0x39C) says it is the null event, or when
   "stimulus handled" (+0x56F) is true, or when the active stimulus's priority is lower: 0x0051EBA0 on +0x39C
   gives its table event, and the two priority bytes, each widened without sign, are compared; when the
   active one is not below the packet's one, nothing is replaced.
2. To replace: 0x0050C530 (caller cleans up) with (the address of the temporary, the packet's address)
   builds a "true event"; 0x004FAB70 on +0x39C with the result copies it in. "Stimulus handled" (+0x56F) and
   "stimulus expired" (+0x570) become false; boost becomes true.
3. For each detector pointer from +0x420 up to +0x424 (the end is read again on every pass): 0x00528FE0 on
   it with the packet's address; when that is true, boost becomes true.
4. When boost is true, "a temporary high-priority request is pending" (+0x572) becomes true.

## 4. 0x00501FE0: pick up a weapon

Three arguments: the process data, the game time, the weapon pick-up; the callee removes 12 bytes. 0x80
bytes of locals: a text buffer of 128 characters.

1. The old weapon's id starts at 0. When the process data's weapon (+0xD0) is not null: the id is its
   +0x10, and the template's attribute "WeaponPickupName" is read (0x00444310 on the weapon template
   +0xD4, with the text and a second argument 0) and copied into the buffer by 0x006DF640 (destination,
   source, 128).
2. 0x0060D3C0 on the pick-up with this character (the process data's +0x00).
3. When the old id is above 0 (unsigned): a key is made by 0x006DC230 with ("_SpawnedPickup", the character's
   key at +0x0C); `PickupSpawnObject::Get` (0x005FCEF0) is called after the arguments of the next call are
   pushed, and on its result 0x005FCF50 with (the key, the address of the process data's position, the
   address of its direction, the buffer, the empty text at 0x0072FC64, 0, −1). The last two are the
   defaults the source does not write. Then 0x00572770 on the character with the old id.
4. When "permitted to draw a weapon" (+0x561) is false and the character is not on a mounted gun
   (0x005729B0): 0x00572750 on it with 0.
5. 0x004FFC10 on `this` with (the process data, the game time).
6. The "update tunables for a weapon" member, expanded: when the process data's weapon is not null (read
   again) and its template (0x0060D730 on it) is not null, 0x0051CD80 on the object whose pointer is at
   0x00823A20 with (`LookUpHandle` of +0x84, the template).

## 5. 0x00502140: does any NPC have this character as its target

A static member: one argument, a character; the caller cleans up. Returns a bool. No exception frame.

1. When the character is null, return false.
2. The character set is the object at +0x40 of the object whose pointer is at 0x00822AF8; its count is the
   16-bit value at +0x38, widened with sign; its array is at +0x30.
3. For each index from 0 while below the count (the index is narrowed to 16 bits and widened again for each
   read): the entry is skipped when it equals the argument; otherwise its behaviour is found by id
   (0x00443A30 with the entry's +0xD8 and 0, then the run-time checked cast from `ScriptObject` to
   `AIBehavior`); when that is not null and `LookUpHandle` of its +0x250 equals the argument, return true.
4. Return false.

## 6. 0x00502A90: defend a position

Five arguments: the process data, the game time, and a strafe vector passed by value (three floats); the
callee removes 20 bytes. 0x60 bytes of locals, no exception frame. The first argument's stack slot is
reused for the defend radius; the second argument's slot holds "allow move" and later other floats; the
strafe vector's slots hold a temporary speed request.

1. **Allow move** is 0x004FF8A0 (process data, game time), kept in the game-time argument's slot.
   **Allow stop** is the "movement control" member expanded with "want to stop" true: false when the process
   data's "movement has been set" (+0xFF) is true, or the cover state's state (0x00673C00 on +0x2AC, the word
   at its +0x04) is not 0, or +0x54E is true; otherwise true when the character (process data +0x00) is not
   on a mounted gun (0x005729B0). (The steering test of that member folds away.)
2. When both are false, return.
3. The defend radius (+0x34C) is copied into the first argument's slot; the defend position (+0x340) into a
   local; **to defend** is that copy minus the process data's position (x, y, z).
4. **Distance** is the square root of the squared length of (the process data's position minus the copy),
   summed x times x, plus z times z, plus y times y.
5. **The good test**:
   - When "moving to attack range" (+0x566) is true: it passes on to the next test when the process data's
     distance (+0x9C) is below the wanted attack distance (+0x2A0); otherwise it fails.
   - When it is false: it passes on when "within weapon range" (+0xFC) is true; otherwise it fails when the
     distance is below the shortest weapon range (+0xE0) or is not below the wanted attack distance.
   - Then it fails unless the distance from the defend position is below the radius, and unless the time
     since the target was seen (+0x94) is greater than the negated class static at 0x007C8B7C (signed).
6. **When the good test passes:** when allow stop is false, return. Otherwise the stop shape when +0x54E is
   false; the defend state (+0x33C) becomes 0 and "moving to attack range" false. Then "movement has been
   set" becomes true only when all of these hold, tested in order: (radius minus distance) is below 0.5;
   the strafe vector's squared length (0x00401880 on the argument copy) is greater than 0.00001 (0x0073EAAC);
   to defend's squared length is greater than 0.00001; and the dot product of the strafe vector and to
   defend, summed y, then x, then z with the strafe vector as the first factor, is below 0.0.
7. **When it fails:** when allow move is false, return. Otherwise:
   1. The value (distance to the target minus the shortest wanted range, +0xE8) is formed on the floating
      stack; "movement has been set" becomes true; the old state is read from +0x33C.
   2. When (radius plus 1.0) is below the distance from the defend position, the state becomes 1.
   3. Otherwise a "toward" group is decided. It is chosen when the time since seen is below −300 (signed),
      or the value above is greater than 0.0, or when (the wanted attack distance minus 1.0) is greater than
      the target distance and the wanted attack distance is greater than the longest weapon range (+0xE4).
      Otherwise the "away" group is chosen.
      - Toward: the state becomes 2 when the dot product of the vector to the target (+0x88) and to defend
        is greater than 0.0, or when (radius minus 1.5) is greater than the distance from the defend
        position.
      - Away: the state becomes 3 when that dot product is below 0.0, or when (radius minus 1.5) is greater
        than the distance.
      - Every dot product here is summed z, then y, then x, with to defend as the first factor.
   4. When the state changed and the old state was not 0: the stop shape when +0x54E is false.
   5. **State 1:** half the radius (radius times 0.5) is stored in the game-time slot. When the distance
      from the defend position is below it: the stop shape when +0x54E is false, the state becomes 0, and
      return. Otherwise an options record (constructor 0x004FA510); its speed from 0x005709A0 with (ring 2,
      1.0); its tolerance is the larger of 0.0 and (half minus 0.1): 0.0 is tested as less than the value,
      and the value is taken when it is, otherwise 0.0; "is a task request" false; "move before the path
      is found" true; 0x00501A30 with (the defend position copy, the record).
   6. **State 2:** when the dot product is below 0.0 and (radius minus 1.5) is below the distance: the stop
      shape when +0x54E is false, the state becomes 0. Otherwise an options record with speed (ring 2,
      1.0), tolerance 0.0, not a task request, move before the path is found; 0x00501A30 with (the process
      data's position to move to, +0x64, the record); "moving to attack range" becomes true.
   7. **State 3:** when the dot product is greater than 0.0 and (radius minus 1.5) is below the distance: the
      stop shape when +0x54E is false, the state becomes 0. Otherwise an options record with speed (ring 2,
      1.0), not a task request, move before the path is found; then a move-away parameters record of 0x10
      bytes is built in place over the to-defend local: +0x00 the larger of (the shortest wanted range,
      10.0), from the real call 0x004029F0 (address of the range, address of a 10.0 held in the game-time
      slot); +0x04 the smaller of (the shortest wanted range, 5.0), from 0x004029D0 (address of the range,
      address of a 5.0 held in the first argument's slot); +0x08 100.0; +0x0C a byte false. Both calls are
      caller-cleaned together with the speed call (0x1C bytes at once). A smart position is built from the
      process data's target position (+0x58) by 0x00401190, and 0x004FB120 is called with (that smart
      position, the options, the parameters).

The state numbers are 0 stopped, 1 moving to the defend position, 2 moving toward the target, 3 moving away
from it. The three "stop and set state 0" paths share their tails in the game.

## 7. 0x005032E0: use a mounted gun

Three arguments: the process data, the game time, the elapsed seconds (not used); the callee removes 12
bytes. 0x50 bytes of locals.

1. **When "allowed to use the mounted gun" (+0x541) is false:** when the character (`LookUpHandle` of +0x84)
   is on a mounted gun and (the game time minus the time the target was acquired, +0x228) is greater than
   5000 (signed): 0x0060E800 on the process data's weapon (+0xD0) with null, then 0x00575160 on the
   character (get off the gun). In every case 0x004FDA10 with null, and return.
2. **When it is on a mounted gun:** when the gun's "NPC may mount" byte (the process data's weapon +0x160) is
   true, return; otherwise 0x00575160 on the character and 0x004FDA10 with null (the same tail as step 1).
3. When neither the engage target (+0x224) nor the object to destroy (+0x31C) looks up to an object, return.
4. **When a weapon to mount is chosen (+0x298 above 0, signed):**
   1. When 0x004FB670 (process data, game time) is true and (game time minus the mount start time +0x29C) is
      below 10000 (unsigned): the gun is 0x004FA650 (id +0x298, 0; caller cleans up).
      - When it is null, or its "NPC may mount" byte is false, or it has an owner (0x00575460): the stop
        shape when +0x54E is false; 0x004FDA10 with null.
      - Otherwise: a local copy of the gun's direction (+0x54) has y set to 0 and is made unit length
        (`math::Vector::NormalizeSafe`, result dropped). The place to stand is each of (1.5 times that
        direction) plus the gun's position (+0x64), using the constant 1.5 at 0x0073EB58. An options record:
        speed from 0x004F98C0 (address of the result, 1.0; caller cleans up), tolerance 0.25, not a task
        request, move before the path is found; 0x00501A30 with (the place, the record). Then the
        character's position minus the place, with y set to 0, gives a squared length (0x00401880). A
        guarded function static (guard bit 0x1 of 0x00823704, value 0.49 at 0x00823700, stored as a
        ready-made constant) is compared: when the squared length is below it, the stop shape when +0x54E is
        false, 0x005772D0 on the character with the gun's id (+0x10, read before the character is looked
        up), and 0x004FDA10 with null.
      - In both cases "movement has been set" (process data +0xFF) becomes true.
   2. Otherwise: when (game time minus the mount start time) is greater than 10000 (unsigned), "allowed to
      use the mounted gun" becomes false. Then 0x004FDA10 with null.
5. **When none is chosen:** 0x0060FBC0 (address of the character's position, 25.0; caller cleans up) finds a
   gun. It is used only when it is not null, its "NPC may mount" byte is true, no NPC is trying to mount it
   (0x0060E7F0 gives null) and it has no owner (0x00575460 gives null). A local copy of its position is
   made; the squared length of (that copy minus the character's position) is stored in the game-time
   argument's slot. When the engage target looks up to an object, its attackers set is `LookUpHandle` of
   that object's +0xE4. When that set is not null and its 16-bit count is above 0, a loop runs with its
   index kept in the first argument's slot: each entry other than this character (looked up again on each
   pass) is considered when its behaviour (0x00574010) is null or has +0x541 true; when the squared length
   of (gun position minus the entry's position) is below the stored one, the function returns at once.
   After the loop, or with no set, 0x004FDA10 with the gun.

## 8. 0x00503880: look for a weapon to pick up

Three arguments: the process data, the game time, the elapsed seconds (not used); the callee removes 12
bytes. 0x58 bytes of locals.

1. When "allowed to pick up" (+0x301) is false, return. The character is the process data's +0x00.
2. **When "moving to the weapon" (+0x300) is true:**
   - When (game time minus the move start time +0x2FC) is greater than 3000 (unsigned), or the weapon
     (`LookUpHandle` of +0x2F8) is null: 0x004FDAC0 with null.
   - Otherwise, when the character's animation priority (`CharacterObject::GetAnimationPriority`) is not
     greater than the `int` at 0x007CF5B0, return. A temporary vector is the weapon's position (+0x64) minus
     the process data's position (0x004012A0 on the position with the address of the result and the
     address of the other). The absolute value of its y is kept in the game-time argument's slot (the game
     time itself stays in a register); when it is not below 2.0, return. Its y is set to 0; when its squared
     length (0x00401880) is not below 1.0, return. Otherwise §4 with (process data, game time, weapon), then
     0x004FDAC0 with null.
3. **Otherwise**, only when the character's alert status (+0xAC) is 4 and 0x004F9D90 (process data, game
   time) is true:
   1. The pick-up set is the static script pointer at 0x0082FEF8 looked up by 0x004BF5D0 with the word at
      0x0082FEFC; when it is null, return.
   2. The current priority is 0, or, when the weapon template (+0xD4) is not null, its signed byte at
      +0xC0. When it is below 0, return.
   3. The smallest squared distance starts at 9.0 and the closest weapon is null. For each index of the set
      (16-bit, widened with sign): an entry is skipped when someone is already trying to pick it up
      (0x0060D560 gives non-null). Its priority is the signed byte +0xC0 of its template (+0x130). With a
      closest weapon already found, it is considered when the current priority is at most its priority;
      without one, when the current priority is below it. The vector to it is formed as in step 2 into a
      second temporary, its absolute y kept in a local; when that is below 2.0, y is set to 0 and, when the
      squared length is below the smallest, the smallest takes it, the closest becomes this weapon and the
      current priority this weapon's priority.
   4. With no closest weapon: 0x004FDAC0 with null.
   5. When the smallest is below 1.0: §4 with (process data, game time, closest), and return.
   6. Otherwise an options record: "move before the path is found" true (stored between the pushes of the
      next call), speed from 0x005709A0 (address of a temporary, ring 1, 1.0), "is a task request" false;
      0x00501A30 with (the closest weapon's position, the record); 0x004FDAC0 with the closest weapon;
      "moving to the weapon" true and the move start time the game time.

## 9. 0x005061E0: movement after the path search has finished

Two arguments: the process data and the game time; the callee removes 8 bytes. 0x38 bytes of locals.

1. When the path's virtual slot 1 (+0x04, "valid") is true: "a path is being worked out" becomes false and
   "moving to a destination" true; 0x004FA1C0 on `this` (reset the steering avoidance); when "move-to is a
   reservation" (+0x54D) is true, 0x0044CE50 on the path. Return.
2. Otherwise, only when "move away active" (+0xA0) is false and the cover state's state is 0:
   1. 0x004F9F20 on `this` with (the process data, 1).
   2. A local vector is the move destination (+0xDC) minus the process data's position, then made unit length
      (`math::Vector::NormalizeSafe`, result dropped).
   3. A guarded function static: guard bit 0x1 of 0x00823718, value at 0x00823714, the cosine (taken by the
      floating-point instruction) of the double 0.785398185 at 0x00730DA8.
   4. The absolute value of the vector's y is kept in the first argument's stack slot. When it is greater
      than the static, step 5 is skipped.
   5. An options record (constructor 0x004FA510), then: speed from +0xD0 and +0xD4, tolerance from +0xD8,
      "is a task request" from +0x54E, the callback from +0xF4 and its user data from +0xF8 (stored between
      the two pushes of the call), "force a new path search" true; 0x00501D00 with (the address of +0xDC, the
      record).
   6. "The path search failed" (+0x551) becomes true; +0x11C takes the game time (read from its slot).
   7. When +0x54E is true: `LookUpHandle` of the character's current task id (+0xE0 of the process data's
      character); when not null, its virtual slot +0x88. There is no type test.

## 10. 0x00506370: steer apart from nearby NPCs

Three arguments: the process data, the address of the movement direction, the address of the result
vector; the callee removes 12 bytes. 0x44 bytes of locals; the first argument's slot is reused for the force
sum and the second argument's slot for a temporary.

1. Locals: this character (process data +0x00), the engage target (`LookUpHandle` of +0x224), and a copy of
   the process data's position.
2. **Across** is the cross product of the direction and the file's static up vector, which is read from
   memory (0x007C8BEC, 0x007C8BF0, 0x007C8BF4: 0, 1, 0). Each component is (one up component times one
   direction component) minus (another up component times another direction component), with the up
   component as the first factor of each product.
3. The force sum starts at 0. The character set's count is read once (16 bits, widened with sign).
4. For each index (16-bit, widened with sign), entry C:
   - skipped when C is this character, or the engage target local, or `LookUpHandle` of +0x224 (looked up
     again), or when 0x00572C30 on C (dead) is true;
   - a vector to C is C's position minus the position copy, z first; when the absolute value of its y is
     greater than 2.0, C is skipped;
   - y is set to 0; its length from `math::Vector::NormalizeSafe` stays on the floating stack; when it is
     greater than 2.5, C is skipped;
   - the dot product of that unit vector and the direction, summed y, then x, then z (the vector as the
     first factor), is tested: below 0.0 skips C;
   - the length is replaced by 0.25 when it is below 0.25 (the larger of the two);
   - the force is ((1.0 divided by the length squared) minus 0.16) times 0.505050, with the constants at
     0x00763FFC, 0x0073EE64 and 0x0073EE60 (the source's expression folded);
   - a cross product of the direction and the unit vector is made by 0x00401840 (on a local, with the two
     addresses); when its y is below 0.0 the force is multiplied by −1.0;
   - the force is added to the sum.
5. The sum is clamped: two compares are made first, against −4.0 and against 4.0. When the sum is below
   −4.0 it becomes −4.0 (the compare against 4.0 decides between −4.0 and 4.0, and always gives −4.0);
   otherwise, when it is greater than 4.0 it becomes 4.0; otherwise it is kept.
6. The result is across times the sum, each component stored (x, y, z).

## 11. 0x005068F0: an event about this character needs a sight test

One argument, the candidate character; the callee removes 4 bytes. Returns a bool. One local; the "aiming
at me" bool lives in the argument's own stack slot and the "gun up" bool in the top byte of the local.

1. Return true when the candidate equals `LookUpHandle` of the engage target (+0x224), or of the target to
   engage (+0x250).
2. P is the address of the candidate's position (+0x64). Each test below calls 0x005019D0 with (the sense
   type, P, the range, the candidate, null, null) and returns true when it is true:
   - sense 4 at range 50.0;
   - when the candidate is crouching (0x00572690): sense 5 at 50.0;
   - when it is melee attacking (0x005727A0): sense 0xC at 50.0;
   - when it was hit by a melee attack (0x005754E0): sense 0xD at 50.0.
3. Both bools become false; 0x004FAA10 with (this character, `LookUpHandle` of +0x84; the candidate; the two
   bools' addresses). When it is false, return false.
4. With range 20.0: sense 6; when the candidate has a visible gun (0x00576A30), sense 7; when 0x00575670 with
   5 on it is true, sense 0x28.
5. When "aiming at me" is true and the candidate is the main character (0x004019A0) or its alert status
   (+0xAC) is at least 4: when "gun up" is true, sense 8; then sense 9.
6. Return false.

## 12. 0x00506AC0: a sense event reaches this behaviour

Seven arguments: sense type, the address of a smart position, the range, the source character, the script
sense type, the script sense data, the address of a shared integer (or null); the callee removes 28 bytes.
0x64 bytes of locals: the best table event pointer (0 at the start), a smart-position copy, and the event
packet.

1. When the smart position's supplier (+0x10) or its id (+0x00) is not 0, 0x004015D0 on it. Its vector is
   at +0x04.
2. 0x004FF1B0 with (sense type, the vector's address, range, source, script sense type, the address of the
   best pointer). When it is false, return.
3. The copy takes the five words of the smart position. When the source is not null, the copy's id takes the
   source's id (+0x10) and 0x004015D0 is called on the copy.
4. 0x0050C370 (caller cleans up) with (the packet's address, the best pointer, the vector's address, the
   copy's address, the script sense data) fills the packet.
5. When the shared integer is not null: 0x0050B7E0 on the staggered queue (+0x3EC) with (the packet's
   address, the shared integer). Otherwise §3 with the packet's address.
6. **Sense type 2**, when the source is not null and its id equals the engage target's handle (+0x224):
   the line-of-sight record is 0x004FE930 with that id; when not null, the "update the record" member is
   expanded with "has sight" true and "from a ray test" false:
   - this character is looked up (`LookUpHandle` of +0x84) after the game time is read;
   - the record's +0x14 takes the game time;
   - when bit 0x01 of the record's byte +0x0C is clear: the record's +0x10 takes the larger of itself and
     (game time minus the class static at 0x007C8B7C), compared unsigned, the value kept when it is not
     below; and the bit is cleared again;
   - the record's +0x18 takes the source's position (+0x64) and its +0x24 this character's position.
   
   Then return. In the game the "has sight" flag is bit 0 of the byte at +0x0C.
7. **Sense type 0x12 or 0x15**, with the same source test: 0x00509FC0 on the cover state (+0x2AC).
8. **Sense type 1**, with the same source test and a script sense type that is not null and compares equal,
   ignoring case (the import at 0x0072F244), to "taunt": 0x00509FD0 on the cover state.

## 13. Not yet written

- **0x00502290** (2,043 bytes), three arguments (process data, game time, seconds), callee removes 12 bytes,
  0x2C bytes of locals, no exception frame. It fills in the process data: position and directions, whether
  the character is on camera, the target's position with a perception lag and the averaged target velocity
  (+0x238), the vector and distances to the target, the line-of-sight times, the position to move to, then
  0x004FFC10, clears the intention bools and vectors, and switches off the fire button not in use through
  0x0051EB60. Its float steps were not checked line by line for this page.
- **0x00503B20** (7,826 bytes), three arguments (process data, game time, seconds), callee removes 12 bytes,
  an exception frame with handler 0x007109AB, 0xE4 bytes of locals. It is the engagement update: it calls
  §6 twice, uses the texts "PROXIMITYWEAPONATTACK" and "gAINoFiring", and is too long for this page.

## 14. What to check first when building

- §1, §2, §6, §7: the stop shape is expanded in place every time; in §1 its test folds away, elsewhere it
  tests +0x54E. The aim and crouch members are expanded in §1; in §2 the crouch member is a real call.
- §6: the dot products are summed z, y, x with to defend first, except the strafe test (y, x, z, strafe
  first); the distance is summed x, z, y. The larger and smaller in state 3 are real calls; the larger in
  state 1 is expanded.
- §6, §7, §8, §9, §10, §11: argument slots are reused for locals as described; the frame sizes are given.
- §7 and §9 each have one guarded function static.
- §4: the spawn call takes two default arguments; `Get` is called after the arguments are pushed.
- §12: the "update the record" member is expanded with its constant arguments folded.
