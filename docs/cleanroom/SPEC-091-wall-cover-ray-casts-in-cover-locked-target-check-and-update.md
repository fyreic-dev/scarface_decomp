# SPEC-091: `WallCover`: the ray casts, the in-cover step, the locked-target check, and the update

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members, stages and the small members are named as in [LAYOUT-WallCover](LAYOUT-WallCover.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x0056CF20 | 1,173 | update the ray records |
| 2 | 0x0056C9A0 | 896 | the in-cover step |
| 3 | 0x0056C880 | 124 | bool: a locked target is behind the wall |
| 4 | 0x0056D5D0 | 1,024 | virtual slot 8: update before the simulation |

0x0056BA20, the fifth address on the list, is already described in SPEC-057 §5.

## 0. Things these functions use

- The player is the `CharacterObject` at +0xD4; its position is at +0x64 and its direction at +0x54.
- The targeting object is what 0x006112E0 (no arguments) returns. On it, 0x00610E00 is "has a locked
  target" and 0x00610CF0, with the address of a vector, gives the direction to the reticle.
- An animation name made once: a function static name object with a guard bit. On first use the text's
  identifier is made by 0x006683B0 (caller cleans up), the static is built from it by 0x006ECD80, and a
  destructor is registered with `atexit`. The animation is then started by `CharacterObject::PlayAnimation`
  on the player with (the static's address, the `int` at 0x007CF5B0, 0).
- **"Ready to shoot now"**, a member of the class expanded in place: false when the stage is 0; when the
  stage is 2, 8, 9 or 7 (tested in that order), true when the right shoulder's bool (+0x6C) is false; when
  the stage is 3, 5, 6 or 4 (in that order), true when the left shoulder's bool (+0x50) is false;
  otherwise false.

## 1. 0x0056CF20: update the ray records

No arguments, no result, no exception frame. 0x70 bytes of locals.

1. The function does something only when the stage is 0, 3 or 2 (tested in that order); otherwise return.
2. A local bool **moving**: the address of the player's velocity comes from 0x00572E60; its squared length,
   summed x, then y, then z, is tested as greater than 0.1.
3. The next ray (+0x34) is chosen by the stage:
   - stage 0: when it is 2 it becomes 3, otherwise 2;
   - stage 2: when moving, 1; otherwise, when it is not 2 it becomes 2, else 1;
   - stage 3: when moving, 0; otherwise, when it is not 2 it becomes 2, else 0.
4. When the next ray is 3: the close-to-wall check (0x0056BFE0), and return.
5. A local **ray direction** from 0x0056C190. A local **shoulder position**: the player's position with
   the shoulder height (+0xC0) added to y. A local **start**: the shoulder position plus the ray direction
   times −0.8 (the float at 0x007303CC).
6. The ray length is +0xCC; when the stage is not 0 it is +0xC8 instead.
7. A local **finish**: the ray direction times the length, plus the start.
8. A local **left** vector: (minus the direction's z, 0, the direction's x), each times the shoulder width
   (+0xC4); the game really multiplies the 0.0 by the width. When the next ray is 0, left is multiplied by
   0.8 (0x007303C8) and added to finish; when it is 1, left is subtracted from finish (the source
   multiplies by a constant 1.0 first, which leaves nothing).
9. A local ray-result record (its hit point is at +0x08 and its normal at +0x14). 0x00424950 (caller
   cleans up) with (the address of start, the address of finish, the address of the record, false, true,
   true, true).
10. When that is false, or the absolute value of the normal's y is greater than 0.01: the "it hit" bool of
    the record for the next ray (+0x34 read again) is set to false, and return. The absolute value is taken
    by clearing the sign bit of a copy.
11. When the next ray is 2: two differences are formed, (hit point minus start) and (shoulder position
    minus start). When the squared length of the first is less than that of the second, return. Each
    squared length is summed z, then y, then x.
12. A local **normal**: the record's normal with y set to 0, then `math::Vector::NormalizeSafe`.
13. When "first hit" (+0xE7) is false and the next ray is not 2: the normal is replaced by the result of
    0x00566DD0 (caller cleans up) with (the address of a temporary for the result, the address of a copy of
    the wall's normal +0x7C, the address of the normal, 0.1).
14. "First hit" is set to false.
15. When the next ray is not 2: the centre record gets "it hit" true, the hit point and the normal.
16. When moving: the first three records (left, right, centre) each get "it hit" true, the hit point and
    the normal, in a loop of three. Otherwise the record for the next ray gets the same three; the game
    reads +0x34 again for each of the three stores.

## 2. 0x0056C9A0: the in-cover step

No arguments. Exception frame with handler 0x007140EA, for the two static names.

1. The wall's normal (+0x7C) is copied to +0xA8 (and the game keeps the copy for step 6). The player's
   position is copied to +0xB4.
2. When "ready to shoot now" is true and +0xE4 is false: +0xE4 becomes true and a camera blend is asked
   for. Otherwise, when "ready to shoot now" (worked out a second time) is false and +0xE4 is true: +0xE4
   becomes false and a camera blend is asked for. Asking for the blend is a member expanded in place: when
   0x00564F80 (no arguments) is not null, 0x005632B0 on it. The game shares one copy of it between the two
   cases.
3. When no wall is nearby (+0x88 false), or 0x00572A70 on the player (it holds a melee weapon) is true:
   0x0056C5F0, and return.
4. The rest of this step runs only when +0xE4 is true and 0x0056BEC0 is true.
5. A local **target direction** from the targeting object (0x00610CF0), with y set to 0, then normalised.
6. A local **east** vector: (the normal's z, 0, minus the normal's x). A local **position**, a copy of the
   player's position. These, the normal copy and the target direction are four separate locals.
7. When the stage is 3: the stage becomes 5; the name made once from "WallCover_Out_E" (static at
   0x008258E8, guard bit 0x1 of 0x008258EC, destructor stub 0x0072D410) is played; east times 0.6 (the
   float at 0x00747680) is added to the position. Otherwise: the stage becomes 8; the name from
   "WallCover_Out_W" (0x008258E4, bit 0x2, stub 0x0072D400) is played; east times 0.6 is subtracted. Only
   x and z change; y is copied onto itself.
8. 0x0056C750. 0x0056B8D0 with (the address of the position, the address of the target direction).
9. +0xE5 becomes false and +0xE0 becomes 0. 0x0040B1E0 with false is called on the object at +0x178 of
   the object at +0x1AC of the player.
10. (Always, after steps 4 to 9 or when they were skipped.) The action-state object is looked up: 0x004BF5D0
    on the static script-object pointer at 0x00825904 with the word at 0x00825908. When it is not null and
    the 16-bit value at +0x1CC of the player is 1 (the taunt button of the player's intention, which starts
    at +0x1B0, is "pressed"): 0x0056BC00 on the action state with (1, the address of the player's +0x1B0,
    the player). The button test is the action state's "check for a taunt" member expanded in place.
11. 0x0056BF70.

## 3. 0x0056C880: a locked target is behind the wall

No arguments; returns a bool. No exception frame. Two local vectors.

1. When the targeting object has no locked target, return false.
2. A local copy of the wall's normal (+0x7C). A local direction to the reticle (0x00610CF0; the targeting
   object is fetched again for this call).
3. Their dot product is summed z, then y, then x, each product with the direction as the first factor.
   When it is greater than 0.0: 0x0056C5F0, and return true. Otherwise return false.

## 4. 0x0056D5D0: update before the simulation (slot 8)

One argument, a pointer to the flow-time record (its unsigned milliseconds are at +0x04); the callee removes
it. Exception frame with handler 0x0071411A, for the two static names.

1. +0xD4 takes the player (the pointer at 0x00825A78). When it is null, return.
2. When 0x00572C30 (dead), 0x00572880 (in a vehicle) or 0x00572E30 (swimming) on the player is true, each
   tested in turn with the player read from +0xD4 again: 0x0056BA20, then +0xE6 becomes false, and return.
3. §1.
4. When 0x00572CA0 on the player (a fire request) is true and the player's weapon (0x00575CE0) is not null:
   +0xDC takes the game time (the word at +0x2C of the object whose pointer is at 0x0080AC04).
5. A function static unsigned word at 0x00825900, starting at 0 and never written, is the **aim delay**.
6. A jump on the stage (a table of ten entries for stages 1 to 10; anything else returns):
   - **1:** 0x0056C970; then the player's position is copied to +0xB4.
   - **2 and 3:** §2; then the flow-time milliseconds are added to +0xD8.
   - **5:** when the animation has finished (0x0056B8B0) the stage becomes 4. The milliseconds are added to
     +0xE0, and when +0xE0 is greater than the aim delay (unsigned), 0x0056B830.
   - **8:** the same with the stage becoming 7.
   - **4:** when §3 is true, nothing more. Otherwise, when 0x0056BEC0 is false: the stage becomes 6;
     0x0056B8D0 with (the address of +0xB4, the address of +0xA8); the name made once from
     "WallCover_Into_E" (static at 0x008258F8, guard bit 0x1 of 0x008258FC, stub 0x0072D3F0) is played;
     0x0056B860; 0x0056C750.
   - **7:** the same with the stage becoming 9 and the name from "WallCover_Into_W" (0x008258F4, bit 0x2,
     stub 0x0072D3E0).
   - **6:** when the animation has finished the stage becomes 3. +0xD8 becomes 0.
   - **9:** when the animation has finished the stage becomes 2. +0xD8 becomes 0.
   - **10:** the player's position is copied to +0xB4; when the animation has finished, 0x0056BA20.

   In the source the cases are written in the order 0, 1, (3 and 2 together), 5, 4, 6, 8, 7, 9, 10.

## 5. What to check first when building

- §1: the locals ray direction, shoulder position, start, finish, left, normal and the ray-result record
  are all separate; the temporary of step 13 and the copy of the wall's normal reuse two of their slots.
- §2 and §4 each have two static names sharing one guard word; the guard words differ (0x008258EC and
  0x008258FC).
- "Ready to shoot now", the camera-blend request and the taunt check are members expanded in place.
