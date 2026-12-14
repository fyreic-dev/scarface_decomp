# SPEC-084: `AICoverState`: the state function, and the cover manager's "find a cover object"

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members are named as in [SPEC-025 C.0](SPEC-025-game-objects-round-4.md); everything else as in
[LAYOUT-AICoverState](LAYOUT-AICoverState.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 – 5 | 0x0050A3E0 | 3,900 | the state function (virtual) |
| 6 | 0x0051B390 | 806 | find a cover object (a member of the cover manager; the repository files it under `AICoverState`) |
| 7 | 0x0050A110 | 406 | should leave cover: already in SPEC-025 C.3 |

## 1. The state function: frame, statics, and what runs every time

`bool (event, int state)`, virtual; the callee removes 8 bytes. Exception frame with handler 0x00710C83;
0x68 bytes of locals. Events: 0 update, 1 enter, 2 exit.

**The state-machine skeleton.** The body is written with the engine's state-machine macros, which the
material uses but does not define. What they compile to, as the game has it:

- When the state argument is negative, the result is false.
- For each state in turn, when the state argument equals it: the part marked "on enter" runs when the event
  is 1, the part marked "on update" when it is 0, the part marked "on exit" when it is 2; after any of the
  three the result is true. Any other event gives false.
- A state argument that matches none of the five gives false.

Every "result is true" below ends in its own copy of the function's exit, except where the game falls into
one of two shared ones (0x0050AE00 and 0x0050B305).

**Statics.** Six animation names are function statics declared first, in the order "CrouchCover",
"LeanLeftCover", "LeanRightCover", "StartShooting", "StopShooting", "ExitCover" (LAYOUT §4). They are
initialised on every entry path before anything else, each under its guard bit and each with its `atexit`
registration; the exception state counts 0 to 5 through them.

**Locals set on every call**, in this order:

1. The character: `LookUpHandle` of the behaviour's character handle (behaviour +0x84).
2. The current time: the game time in milliseconds (the `unsigned int` at +0x2C of the flow manager, whose
   pointer is at 0x0080AC04).
3. The cover object: `LookUpHandle` of the cover-object member (+0x18).
4. The target: `LookUpHandle` of the behaviour's +0x224.
5. The seconds of this frame: the float at +0x0C of the flow manager.

Then:

6. When the event is 0, the seconds are added to the state timer (+0x2C). Otherwise, when the event is 1,
   the state timer is set to 0.
7. A local flag **taunted** takes the taunted member (+0x48), and the member is cleared. A local flag
   **shot** takes the shot-or-near-miss member (+0x49), and the member is cleared.

"In cover mode" below means: the character's physical mode (+0x41C) equals the value at the address
0x0041EBE0 () returns. "Should leave" means 0x0050A110 called with (character, cover object, target,
taunted, current time, seconds). "Ask for state N" means 0x004ABE50 called on `this` with N. "Play a cover
animation" means 0x0050A2B0 with (cover object, address of the name).

## 2. State 0, not in cover

**On enter:** nothing. **On exit:** nothing.

**On update:**

1. When in cover mode, play the cover animation "ExitCover".
2. The rest runs only when all of these hold, tested in this order: "can use cover" (+0x40) or "has a cover
   request" (+0x45) is true; the target is not null; the current time is greater than "don't use cover
   until" (+0x34), unsigned; the process data's "melee weapon" byte (+0xFB) is false; its "movement has been
   set" byte (+0xFF) is false; the character is not in the mounted gun (0x005729B0); and either the
   behaviour's "move was asked for by a task" (+0x54E) is false or "task request" (+0x41) is true.
3. "Has a cover request" is cleared. A local `unsigned int`, the cover id, without a value.
4. **When "cover object from a task" (+0x43) is true:** the cover object local is read again from the
   member. When it is not null: with a reference to the target's position (+0x64), the local becomes null
   when the position is too close (0x0051C550), or is not in the cone (0x0051C480), or the cover object is
   obstructed (0x0051C010), tested in that order. The cover id is the object's id (+0x10) when the local is
   not null, and 0 otherwise.
5. **Otherwise:**
   1. A local float, the farthest cover to consider: 5.0 when "has found cover once" (+0x46) is true and
      "task request" is false; otherwise 10.0.
   2. A local float, the farthest the cover may be from the target: the maximum, by the call 0x004029F0,
      of (longest weapon range (+0xE4) minus 2.0, stored in a temporary) and the longest wanted range
      (+0xEC).
   3. A local flag true ("only cover away from the target") and a local flag "defending", whether the
      behaviour's defend radius (+0x34C) is greater than 0.
   4. The cover id is the result of 0x0051B390 on the cover manager with (character, address of the target's
      position, the first float, the second float, true, the address of the behaviour's defend position
      (+0x340) when defending and null otherwise, and the maximum, by 0x004029F0, of 0 and (defend radius
      minus 1.0), both in temporaries, the zero first).
6. When the current time is less than "don't change cover until" (+0x38) and the cover id differs from the
   id held in the cover-object member, the cover id becomes 0.
7. When the cover id is not 0: a local script-object pointer is `LookUpHandle` of it; the cover object local
   takes it; the cover-object member is assigned it (the script-pointer assignment 0x0055F0E0 on the
   member); ask for state 1.

## 3. State 1, finding a path, and state 2, moving

### 3.1 State 1 on enter

1. 0x0051BF80 on the cover object with (character, "cover object from a task").
2. A local vector, a copy of the target's position.
3. A local move-options record (constructor 0x004FA510). Its speed request is assigned the result of
   0x005709A0 with (ring 2, 1.0). Its tolerance is 0.5. "Is a task request" takes +0x41. "Is a move to
   cover" is true. Its avoid point is the address of the copy from step 2. Its avoid distance is the
   minimum, by the call 0x004029D0, of (the cover object's smallest distance (0x0051C0D0) minus 0.5, in a
   temporary) and the file constant 3.0 (passed by its address, 0x0073EFC0). The assignments are in that
   order in the source.
4. 0x00501A30 on the behaviour with (the cover object's standing place (0x0051C330 into a temporary), the
   options).
5. "Move-to was a task request" (+0x42) takes "task request" (+0x41).
6. The not-in-area time (+0x30) is set to 0.
7. A local float is the seconds the character has been attacking (0x005726B0). "Surprised" (+0x47) is set to
   whether that is less than 2.5 and the random float 0x004C10F0 () is less than 0.5. The random call is
   made only when the first test passes.
8. "Respond to the taunt at" (+0x3C) is set to 0xFFFFFFFF.

### 3.2 State 1 on update

- When should leave: ask for state 0.
- Otherwise, when the behaviour's "a path is being worked out" (+0x54C) is true, and the path is not pending
  (0x0044CBF0), and the path is not valid (its slot 1): "don't use cover until" becomes the current time
  plus 10000, and ask for state 0.
- Otherwise, when "a path is being worked out" is false and the path is valid: ask for state 2.

### 3.3 State 1 on exit

When the state being moved to (0x004979A0) is not 2: `AIBehavior::Stop` with (+0x42, and the default 0);
then, when the cover object is not null, 0x0051BFE0 on it with the character.

### 3.4 State 2 on enter

Nothing.

### 3.5 State 2 on update

- When should leave: ask for state 0.
- Otherwise a local vector is the cover object's standing place, and:
  - when the behaviour's 0x004FF3D0 with (its address, 0.5) is true: ask for state 3;
  - otherwise, when the steering-avoidance record is active (0x0050BCA0) and its active time (0x0050BCB0)
    is greater than 0.3: "don't use cover until" becomes the current time plus 10000, and ask for state 0;
  - otherwise the steps below.

Still moving:

1. The behaviour's +0x549 is set to true.
2. On the arbitrator: 0x0051EB00 with (0, false); 0x0051EB60 with (0, 11, false); 0x0051EAD0 with (0).
3. The process data's "facing has been set" (+0xFE) is set to true.
4. When "surprised" is true: 0x004FB5A0 on the behaviour with (500, "task request").
5. A local flag, **two-handed**, false. When the process data's weapon template (+0xD4) is not null, it
   becomes whether the weapon-group table entry for the template's weapon type is 4.
6. A dive is considered only when all of these hold, tested in this order: the cover object's type is 0;
   `CharacterObject::GetAnimationPriority` of the character is greater than the action priority at
   0x007CF5B0; the character template's "acrobatic" byte is true; two-handed is false; **shot** is true.
7. A local ratio is the distance from the behaviour's move destination (+0xDC) to this character's position
   (process data +0x08), by the call 0x00449770, divided by 2.5 (a multiplication by 0.4 at 0x00731044). The
   rest runs only when (ratio minus 1.0) is nearly equal to 0 within 0.05 (the call 0x00402A40).
8. A local vector, **to the destination**, is the move destination minus this character's position (the call
   0x004012A0); its y is set to 0; it is passed to `math::Vector::NormalizeSafe`.
9. A constant static float, the cosine of 10 degrees (LAYOUT §4, guard bit 0x40). The rest runs only when
   the dot product of "to the destination" and this character's direction (process data +0x20) is greater
   than it. The dot product adds the y product, then the z product, then the x product.
10. The rest runs only when the dot product of "to the destination" and the cover object's target vector
    (0x0051C050) is greater than 0 (same order of products).
11. With the character animation (0x00571640): 0x0040B480 and then 0x0040A910, each with the address of "to
    the destination". The character's slot 30 with the same address. The arbitrator's 0x0051EAA0 with (0,
    that address).
12. A static name key for "Dive_N" (guard bit 0x80; exception state 6 while it is made). The character's
    inline "request an animation by key" with (the key, the action priority): the game builds a temporary
    name from the key with 0x006ECD80, calls `CharacterObject::PlayAnimation` with (address of the
    temporary, the action priority, false), and then runs the temporary's destructor, an empty function
    (0x005E1BB0); the exception state is 7 around the call.

### 3.6 State 2 on exit

`AIBehavior::Stop` with (+0x42, 0). Then, when the state being moved to is not 3 and the cover object is not
null, 0x0051BFE0 on it with the character. (The game shares the tail of this with 3.3.)

## 4. State 3, in cover

### 4.1 On enter

1. 0x0051BEF0 on the cover object with the character. A local, the cover type (0x0051C040). "Has found
   cover once" (+0x46) is set.
2. **When not in cover mode:**
   1. When the character's animation priority is less than the action priority, ask for state 0. The
      function carries on regardless.
   2. A local name pointer, null. A switch on the cover type:
      - 0: the pointer is the "CrouchCover" static; the line-of-sight offset (+0x1C) takes a static vector
        (0, 0.6, 0);
      - 1: the "LeanLeftCover" static and a static vector (−0.5, 0, 0);
      - 2: the "LeanRightCover" static and a static vector (0.5, 0, 0);
      - anything else: the line-of-sight offset is cleared (the game stores z, y, x).

      Each static vector is declared inside its case, so each has its own guard bit (LAYOUT §4).
   3. When the pointer is not null, play that cover animation.
3. Two constant statics, 0.5 and 2.0. The in-cover timer (+0x28) is set to 0.5 plus (2.0 minus 0.5) times
   the random float. The game multiplies the random float by 1.5 (0x0073EB58) and adds 0.5.
4. The character's "infinite ammunition" byte (+0x2D8) is set to true.

### 4.2 On update

The seconds are subtracted from the in-cover timer. Then:

- when not in cover mode: ask for state 0;
- otherwise, when should leave: ask for state 0;
- otherwise, when the behaviour's "firing is enabled" (+0x55F) is true: with a reference to the target's
  position, when the in-cover timer is less than 0 and the position is in the cover object's cone, and then
  when the process data's +0x94 is greater than the negated class static at 0x007C8B7C (a signed `int`
  comparison): ask for state 4.

The game has the first two "ask for state 0" as one piece of code.

### 4.3 On exit

Everything here runs only when the state being moved to is not 4.

1. When in cover mode, play the cover animation "ExitCover".
2. When the cover object is not null:
   1. 0x0051BF50 and then 0x0051BFE0 on it, each with the character.
   2. When the target is not null: a local, the cover type; when it is 1 or 2, 0x005017E0 on the behaviour
      with (the target's id, false, the current time, the address of the target's position, 0, false).
3. The character's "infinite ammunition" byte is set to false. The line-of-sight offset is cleared. "Don't
   change cover until" (+0x38) becomes the current time plus 5000.

## 5. State 4, in cover and shooting

### 5.1 On enter

1. When the character's animation priority is less than the action priority, ask for state 0. The function
   carries on regardless.
2. Play the cover animation "StartShooting".
3. Two constant statics, 2.0 and 4.0. The in-cover timer is set to 2.0 plus (4.0 minus 2.0) times the random
   float. The game adds 1.0 to the random float and doubles the sum.

### 5.2 On update

The seconds are subtracted from the in-cover timer. Then:

- when not in cover mode: ask for state 0;
- otherwise, when should leave: ask for state 0;
- otherwise, when the in-cover timer is less than 0: ask for state 3;
- otherwise, when **shot** is true and the state timer (+0x2C) is greater than 1.0: three local floats, the
  class static at 0x007C8BC4, the class static at 0x007C8BC8 and the behaviour's +0x78; a local chance is
  the first plus the third times (the second minus the first); when the random float is less than the
  chance, ask for state 3.

### 5.3 On exit

- **When the state being moved to is not 3:** when in cover mode, play "ExitCover"; when the cover object is
  not null, 0x0051BF50 and 0x0051BFE0 on it with the character; the "infinite ammunition" byte is set to
  false; "don't change cover until" becomes the current time plus 5000.
- **Otherwise:** play the cover animation "StopShooting".

## 6. 0x0051B390: find a cover object

`unsigned int (CharacterObject* character, const vector& target position, float farthest from the character,
float farthest from the cover to the target, bool only away from the target, const vector* defend position,
float defend radius)`, a member of the cover manager; the callee removes 0x1C bytes. No exception frame;
0x64 bytes of locals. It returns a cover object's id, or 0.

Locals, in order: the character's id (+0x10); a copy of the character's position; a copy of the target
position; the number of cover records (the size of the array at +0x04, 0x20 bytes each); a best index, −1; a
smallest squared distance, the square of the third argument; the square of the fourth argument.

A loop with a signed index from 0 while less than the count. Each pass works on the cover data record at
that index and gives up on the record as soon as any test fails:

1. The record's occupier is 0 or the character's id.
2. A local vector is the record's position minus the character's position. A local is the absolute value of
   its y (masked in a register). Its y is then set to 0. A local squared distance is its squared length (the
   game adds z times z and x times x only).
3. The squared distance is less than the smallest so far, and then the absolute y is less than 2.0.
4. When "only away from the target" is true: a local vector is the target position minus the character's
   position, its y set to 0; a local is its squared length. When that is less than the squared distance: a
   local is the square root of (the two squared values multiplied); when it is greater than 0.00001
   (0x0074101C), the record is given up unless (the dot product of the two flattened vectors, divided by it)
   is less than 0.25.
5. A local vector is the target position minus the record's position. The absolute value of its y is less
   than 10.0.
6. A local 2-D vector is made of that vector's x and z. Its squared length (x times x, plus z times z) is
   greater than the record's +0x1C, and then less than the squared fourth argument.
7. The 2-D vector is normalised (the call 0x0051B360). Its dot product with the record's 2-D direction
   (+0x10) is greater than the record's cosine (+0x18).
8. With the extra record at the same index: its obstruction flags (+0x0B) are 0.
9. When its reserver (+0x04) is not 0 and is not the character's id: its "locked" byte is false; and, with
   the reserver's position (`LookUpHandle` of the reserver, plus 0x64), the squared distance from that
   position to the record's position (0x0044E9A0), times 0.81 (0x00741020), is not less than the squared
   distance of step 2.
10. When the defend position argument is not null: its squared distance to the record's position
    (0x0044E9A0) is not greater than the square of the defend radius.
11. When the extra record's "has a prop" byte is true: its "prop is destroyed" byte is false; and the cover
    object (`LookUpHandle` of the extra record's id) still gives cover (0x0051C770). When that last call
    returns false, the "prop is destroyed" byte is set to true before the record is given up.
12. The best index takes the index and the smallest squared distance takes the squared distance.

After the loop: when the best index is greater than or equal to 0, the result is the id (+0x00) of the extra
record at that index; otherwise 0.

The source nests these tests and uses five local `bool`s for steps 4, 9, 10 and 11; the game has no storage
for any of them.

## 7. 0x0050A110: should leave cover

[SPEC-025 C.3](SPEC-025-game-objects-round-4.md) already describes this function step by step and it agrees
with the material; there is nothing to add.

## 8. What to check first when building

- The state-machine macros are engine code that this session could not read; §1 gives only what they
  compile to here.
- The eleven guarded statics and their bit order (LAYOUT §4). The three offset vectors are declared inside
  their switch cases.
- 4.1 step 2.1 and 5.1 step 1 ask for state 0 and then carry on.
- The by-address constants 0.5, 3.0 and 2.5 at 0x0073EFBC … 0x0073EFC4 are file-level constant statics.
