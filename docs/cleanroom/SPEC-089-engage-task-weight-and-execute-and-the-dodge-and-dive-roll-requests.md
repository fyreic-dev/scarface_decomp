# SPEC-089: `AITask_Engage`: weight and execute, and `AIBehavior`'s dodge and dive-roll requests

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Task members are named as in [LAYOUT-AITask_Engage](LAYOUT-AITask_Engage.md); behaviour members as in
[LAYOUT-AIBehavior](LAYOUT-AIBehavior.md).

| § | Address | Size | What | Belongs to |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 0x005139F0 | 691 | "weight", virtual slot 40 | `AITask_Engage` |
| 2 | 0x00513CB0 | 1,774 | "execute", virtual slot 41 | `AITask_Engage` |
| 3 | 0x004FB810 | 449 | request a dodge | `AIBehavior` |
| 4 | 0x004FF900 | 771 | request a dive-roll | `AIBehavior` |

§3 and §4 are filed under the task in the list but are members of `AIBehavior` and live in its source file.

## 0. Things all four use

- **Game time**: the unsigned word at +0x2C of the object whose pointer is at 0x0080AC04. Every difference of
  two times below is compared unsigned unless a step says signed.
- **The character's alert status** is the `int` at +0xAC of the character: 0 is dead, 2 is awake, 4 is
  attacking, 5 is the suicide-attacker status. Its id is the `int` at +0x10; its position the three floats
  at +0x64.
- **Random float**: 0x004C10F0, no arguments, result on the floating-point stack, between 0 and 1.
- **The animation priority limit** is the `int` at 0x007CF5B0 (its value is 20). "May play an animation"
  below means `CharacterObject::GetAnimationPriority` on the character is greater than it (signed).
- **Behaviour members called** (all members of `AIBehavior`; R is a response id):

| Address | Arguments | Gives |
| :--- | :--- | :--- |
| 0x004FB7D0 | none | the target to engage, a `CharacterObject` pointer or null |
| 0x004FB760 | a character | sets the target to engage |
| 0x004FF480 | a character or null | sets the engage target (the one being shot at now) |
| 0x004FAC30 | none | the id of the current response |
| 0x004FACB0 | R | its reaction kind (1 a script event, 4 attack, 5 find cover) |
| 0x004FAD50 | R | its script reaction text, or null |
| 0x004FAE30 | R | the id of its source |
| 0x004FAD00 | R | its sense kind (8 seeing a character aim, 0x12 a near miss) |
| 0x004FAE70 | R | the alert status it asks for |
| 0x004FAC60 | R | its priority |
| 0x004FADB0 | R | milliseconds since it happened |
| 0x004FADF0 | R | a pointer to its position (three floats) |
| 0x004FAEC0 | R | marks it handled |
| 0x005020F0 | (an id, a bool) | refreshes the known position of that character |
| 0x004FECD0 | a character | milliseconds since that character was seen |
| 0x004F9D30 | (a bool, a pointer) | asks to find cover |
| 0x004F9D50 | none | bool: is in cover |
| 0x004F9D60 | one `int` | asks for a taunt |
| 0x004FB5A0 | (milliseconds, a bool) | sets how long to crouch |
| 0x004F9E00 | (an `int`, an `int`) | asks for an engage dialogue line |

## 1. 0x005139F0: the task's weight

No arguments; returns an `int`. Exception frame with handler 0x0071147D, used only while the function static
is being made.

1. Two locals: the character (`LookUpHandle` of +0x20) and the behaviour (`LookUpHandle` of +0x24), in that
   order.
2. A function static `int` at 0x00823890, guard bit 0x1 in the word at 0x00823894: the C library's
   text-to-integer function (through the import at 0x0072F1F0) applied to the result of 0x00491F50 with
   "gAITW_FoundEnemy". Call it the **found-enemy weight**.
3. Locals: the result weight, 0; the old weight, a copy of +0x28; the chosen target, null; the game time;
   the last attacker, null; the **last target**, from 0x004FB7D0.
4. The response id from 0x004FAC30; then, each with that id, the kind (0x004FACB0), the script text
   (0x004FAD50) and the source id (0x004FAE30), called in that order.
5. The response is considered when the kind is 4, or the kind is 5, or all of these hold: the kind is 1; a
   case-blind compare (the import at 0x0072F244) of the script text with "taunt" gives 0 — the text is not
   tested for null first; 0x004FB7D0 gives a target; and the id of the target (0x004FB7D0 called a second
   time) equals the source id.
6. When it is considered: the source id is fetched again (0x004FAE30), looked up with 0x00443A30 (the id and
   0), and the result is converted with the run-time checked cast from `ScriptObject` to `CharacterObject`.
   When that gives a character whose alert status is greater than 0:
   1. +0x4C takes the response id and +0x50 the kind. +0x54 takes the sense kind (0x004FAD00 with the
      local id). +0x5C takes 0x004FAE70 with the stored id (+0x4C read back).
   2. When the script text is not null it is copied to +0x60 by a string copy expanded in place (byte by
      byte up to and including the terminator); otherwise the byte +0x60 is set to 0.
   3. The priority is fetched (0x004FAC60 with +0x4C). When it is greater than or equal to +0x58 (signed),
      or the last target is null, or the last target's alert status is 0: the last attacker becomes the
      response's character, and +0x58 takes the priority, fetched by a second call of 0x004FAC60.
7. When the last attacker is still null it becomes the last target.
8. When the last attacker is null and the character's own alert status is less than 4, return 0.
9. Otherwise:
   1. When the last attacker is not null and its alert status is greater than 0: +0xA0 takes the game time,
      the result is the found-enemy weight, and the chosen target is the last attacker. (The source tests
      "not null and alive" twice in a row, once to pick a candidate and once on the candidate; the game has
      one test.)
   2. Otherwise, when the last target is not null, its alert status is 0, and the game time minus +0xA0 is
      less than 5000: the result is the found-enemy weight and the chosen target is the last target.
   3. When +0xD4 is true, the chosen target is not null and its alert status is greater than 0: 0x004FB760
      with the chosen target.
   4. Otherwise, when +0xD0 is greater than 0 and the character's alert status is at least 4: the result is
      the old weight.
   5. Return the result.

## 2. 0x00513CB0: execute

No arguments, no result, no exception frame. 0x68 bytes of locals.

### 2.1 Start

1. Locals: the character and the behaviour, as in §1.
2. The character's physical mode is the word at +0x41C. When it differs from the value at the address
   0x0041EB80 returns and also from the value at the address 0x0041EBE0 returns (both are called only as
   far as needed, in that order): 0x0057A030 on the character, and return.
3. The game time is read. With the stored response id (+0x4C, read from the member before every call):
   - the kind (0x004FACB0); a local flag **find new cover** is whether it is 5;
   - the script text (0x004FAD50); a local flag **answer a taunt** is true when the kind is 1, the text is
     not null and the case-blind compare with "taunt" gives 0;
   - the elapsed time (0x004FADB0), whose result is not used;
   - the source id (0x004FAE30);
   - the position (0x004FADF0), copied into a local vector, the **shot source**.
4. When 0x004FB7D0 gives a target and the id of the target (a second call) equals the source id:
   0x005020F0 with (the source id, false).
5. 0x004FAEC0 with +0x4C. The **enemy** is 0x004FB7D0.
6. When +0xD0 is greater than 0 and (the game time minus +0xCC), compared signed, is at least +0xD0: when
   the enemy is null, or its alert status is 0, or 0x004FECD0 with the enemy is less than the negative of
   +0xD0 (signed): 0x00577040 on the character with (2, 0), which sets its alert status to awake.
7. When the enemy is null, return.
8. A local flag **enemy is the player**: the enemy's id equals the id of the character whose pointer is at
   0x00825A78.

### 2.2 The enemy is alive (its alert status is greater than 0)

1. When 0x005722B0 on the enemy is true (it is in a scripted scene): 0x004FF480 with null, and return.
2. 0x004FF480 with the enemy.
3. A local vector **to the enemy**: the enemy's position minus the character's, with y set to 0, then
   `math::Vector::NormalizeSafe` (its result is dropped).
4. Three cases follow, tested in the order A, B, C; only the first that applies runs.

**A. "Find new cover" is true and the character's alert status is not 5.** Two local flags, **dodge** and
**dive-roll**, both false (the game reuses the bytes of the two flags of §2.1 step 3 for them).

1. When the character may play an animation:
   - When +0x54 is 0x12 (a near miss): dive-roll becomes true; +0xC4 goes up by 1; +0xC8 takes the game
     time. A local vector **to this shot** is the character's position minus the shot source, y set to 0,
     normalised; +0xB8 takes it. When +0xC4 is now greater than 1 (signed): a local vector **to the last
     shot** is the character's position minus +0xAC (the subtract member 0x004012A0 called on the position
     with the output and +0xAC), y set to 0, normalised. Their dot product is summed z, then x, then y, each
     product with "to the last shot" as the first factor. When it is greater than 0.0 and the byte at
     +0x9B of the character's template (the pointer at +0xB4 of the character) is true, +0xB8 takes "to the
     last shot" (and dive-roll stays true); otherwise dodge becomes true. In every case +0xAC then takes
     the shot source.
   - Otherwise, when +0x54 is 8: dodge becomes true.
2. When dodge is true: a random float is drawn, and when it is less than the behaviour's +0x60, 0x004FB810
   (§3) is called with "to the enemy" passed by value. Then the **dive-roll reset**: +0xC4 is set to 0 and
   the vectors +0xB8 and +0xAC are cleared; the game writes the seven words from the highest offset down.
3. Otherwise, when dive-roll is true and +0xC4 is greater than 1: a random float is drawn, and when it is
   less than the behaviour's +0x60, 0x004FF900 (§4) is called with the negation of +0xB8 passed by value
   (each component negated into the argument). Then the dive-roll reset.
4. When neither flag is true: a random float is drawn. When it is less than (the behaviour's +0x60 times
   0.5, plus 0.25) and the game time is greater than +0xA8:
   - 0x004FB5A0 with (1500 minus the truncation of (a random float times −1000.0), false);
   - +0xA8 takes the game time, minus the truncation of (a random float times −2000.0), plus 6000.

   The constants are −1000.0 (0x007310A8) and −2000.0 (0x007400EC), and the game subtracts; the material
   adds products with positive constants. Both truncations are plain float-to-`int` conversions. The second
   random float is drawn after the first call.
5. When dive-roll is false: 0x004F9D30 with (true, null).

Because a near miss always sets dive-roll, the compiler has folded steps 4 and 5 away on that path: after a
near miss the function returns straight after step 2 or step 3 (or at once, when neither ran). Only the
"aiming" path (dodge true, dive-roll false) and the path with neither flag reach step 5. The source should
keep the plain form above.

**B. Otherwise, when +0xC4 is not 0 and the game time minus +0xC8 is greater than 150.** A random float is
drawn, and when it is less than the behaviour's +0x60, 0x004FB810 is called with +0xB8 passed by value. Then
the dive-roll reset.

**C. Otherwise, when "answer a taunt" is true.** When 0x004F9D50 is false: a random float is drawn, and
when it is less than (the behaviour's +0x6C times 0.3333, the float at 0x007400E8), 0x004F9D60 with 0.

### 2.3 The enemy is dead

Runs when the behaviour's defend radius (+0x34C) is not greater than 0.0, or "enemy is the player" is true.

1. Two local vectors, copies of the character's position and of the enemy's position, in that order. The
   squared distance is taken from (the character's minus the enemy's), summed z, then y, then x.
2. When it is greater than 9.0: 0x004FF480 with null. Then, in a block of its own, a move-options record is
   built by 0x004FA510; a temporary speed request is built by 0x00570980 with (1, 0, 0.3) and its two words
   are copied to the start of the record; the record's float at +0x08 is set to 3.0; 0x00501A30 with (the
   address of the enemy-position copy, the address of the record). +0xA4 takes the game time.
3. Otherwise: `AIBehavior::Stop` with (true, 0); 0x004FF480 with the enemy; and when the game time minus
   +0xA4 is less than 1500 and "enemy is the player" is true, 0x004F9D60 with 0.

## 3. 0x004FB810: `AIBehavior`, request a dodge

One argument, a direction vector passed by value (12 bytes; the callee removes them). Returns an `int`, the
animation request id or 0. Exception frame with handler 0x007107E8, for the temporary name.

Statics of the class: the time of the last dodge by anyone, an unsigned word at 0x008236B4; the least
delay, a float at 0x007C8BAC (1500.0); the greatest delay, a float at 0x007C8BB0 (7000.0).

1. The character is `LookUpHandle` of +0x84. When 0x005729B0 on it is true (it is on a mounted gun),
   return 0.
2. The game time is read. When it minus the last-dodge static is less than 2000, return 0.
3. When 0x005731B0 on the character is false (its gun is not up), return 0.
4. The result starts at 0. The rest runs only when the game time is greater than the dodge weapon time
   (+0x360).
5. When "press fire" (+0x560) is false and the character may play an animation:
   - A local copy of the character's direction (three floats at +0x54 of the character).
   - A side value: (the argument's x times the copy's z) minus (the argument's z times the copy's x). The
     source also computes a dot product that is never used; nothing of it is left.
   - A local array of four text pointers: "Dodge_R", "Dodge_L", and two nulls. The index is 1 when the side
     value is less than 0.0, else 0.
   - A temporary name is made from the chosen text (0x00668440); `CharacterObject::PlayAnimation` on the
     character with (the name's address, the animation priority limit read from 0x007CF5B0, 0); the result
     is the function's result. The name's empty destructor (0x005E1BB0) runs.
   - 0x004F9E00 with (2, 0). The last-dodge static takes the game time.
6. +0x360 takes the game time. Then a random float is drawn; it is multiplied by (1.0 minus the behaviour's
   +0x68), then by (the greatest delay minus the least delay); the least delay is added; the truncated
   `int` is added to +0x360.
7. Return the result.

## 4. 0x004FF900: `AIBehavior`, request a dive-roll

Same argument and return shape as §3. Exception frame with the same handler, 0x007107E8.

Statics: the time of the last dive-roll by anyone, an unsigned word at 0x008236B8. A table of five text
pointers at 0x007C8CB0 (writable data): "Dive_R", "Dive_L", "Roll_R", "Roll_L", "dive_N". A constant table
of five rows of three floats at 0x0073ED0C: (2.462, 0, 1.102), (−2.357, 0, 0.016), (3.326, 0, 0.016),
(−3.431, 0, 0.016), (0, 0, 3.1).

1. The character is `LookUpHandle` of +0x84. Return 0 when 0x005729B0 on it is true; otherwise the game
   time is read into a local, and return 0 when it minus the last-dive static is less than 5000.
2. The result starts at 0. When the character may not play an animation, return it.
3. A local copy of the vector whose address 0x00574A50 on the character returns (the upper body's facing).
   The side value is formed as in §3 from the argument and this copy, and kept in a local float.
4. A local index. When `LookUpHandle` of the engage target (+0x224) is not null: a local vector is that
   target's position (the handle looked up a second time) minus the character's, y set to 0, normalised.
   Its dot product with the vector 0x00574A50 returns (called again), summed z, then y, then x with the
   local vector as the first factor, is compared with −0.75; when it is less, the index is 4.
5. In every other case: a random float is drawn; the index is 0 when it is greater than 0.5, else 2; and
   when the side value is greater than or equal to 0.0 the index goes up by 1.
6. A temporary vector is filled from the table row for the index. `math::Matrix::RotateVector` on the
   character's transform (+0x34 of the character) with (the temporary, the address of a local **dive
   vector**).
7. A local copy of the character's position; a local **new position** is that copy plus the dive vector.
   The dive vector is then normalised.
8. 0x004FD1E0 on the behaviour with (the address of the new position, the address of the dive vector,
   true, 0). When its result is not 0, return the result so far (0).
9. A local test position, not initialised. 0x0044E410 (caller cleans up) with (the address of the new
   position, 1.0, 1.0, the address of the test position, 0, 0).
   - When true: a temporary name from the text for the index; `CharacterObject::PlayAnimation` with (its
     address, the `int` read from 0x00825AA8, 0) gives the result; the name's empty destructor; 0x004F9E00
     with (2, 0); the last-dive static takes the game time saved in step 1.
   - When false: the result is §3's function called on the behaviour with the argument passed on by value.
10. +0x360 takes the game time, read afresh; then the same random delay as §3 step 6 is added.
11. Return the result.

## 5. What to check first when building

- §1 and §2 call the response getters with the member +0x4C re-read each time where the text says so, and
  with the local id elsewhere; the difference shows in the bytes.
- §2: the two pairs of byte flags share stack slots, and the vectors "shot source", "to the enemy", "to
  this shot" and "to the last shot" are separate locals; the move-options record and its speed request sit
  in an inner block.
- §3 and §4 belong in `AIBehavior`'s file. In the material's source they are next to each other, the dodge
  first.
