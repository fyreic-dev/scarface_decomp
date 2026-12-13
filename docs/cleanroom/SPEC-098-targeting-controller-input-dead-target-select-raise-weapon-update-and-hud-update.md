# SPEC-098: `Targeting`: controller input, releasing a dead target, selecting a target, the raise-weapon ray cast, the update, and the HUD updater's update

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members and the static input record are named as in [LAYOUT-Targeting](LAYOUT-Targeting.md).

| § | Address | Size | What | Belongs to |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 0x00610E40 | 397 | read the controller input | `Targeting` |
| 2 | 0x00610FD0 | 157 | bool: release the dead target | `Targeting` |
| 3 | 0x00611580 | 293 | select a target | `Targeting` |
| 4 | 0x00611E00 | 519 | the raise-weapon ray cast | `Targeting` |
| 5 | 0x00612880 | 413 | virtual slot 8: update before the simulation | `Targeting` |
| 6 | 0x00615050 | 770 | update the HUD | `TargetingHUDUpdater` |

The seventh address on the list, the constructor 0x00611420, is already described in SPEC-076. §6 is filed
under `Targeting` on the list but is a member of the HUD updater, whose source is in the same folder as the
target list's, not in the targeting object's file.

## 0. Things these functions use

- The player is the `CharacterObject` whose pointer is at 0x00825A78. The functions read that global again
  at each use unless a step says a local copy is kept.
- Game time is the unsigned word at +0x2C of the object whose pointer is at 0x0080AC04. Times are compared
  unsigned.
- On the player: `CharacterObject::IsSniping`; 0x00572880 "is in a vehicle"; 0x0057A770 "asks for a lock";
  0x00575CE0 the weapon (or null); 0x005729B0 "is on a mounted gun"; 0x005755D0 the vehicle (or null);
  0x00572CC0 the weapon type.

## 1. 0x00610E40: read the controller input

No arguments, no result, no exception frame.

1. 0x0055EAA0 (caller cleans up) with (`LookUpHandle` of the action map +0xE4, the address of the stick's
   x, the address of the stick's y).
2. "The stick is centred" below means x equals 0.0 and y equals 0.0, tested in that order, each with the
   0.0 loaded first and an unordered compare.
3. A switch on the flick state; the game tests 0, then 1, then 2, and lays the code out 2, 1, 0.
   - **State 0.** When the stick is centred, the centred time (0x0082CD7C) takes the game time. Otherwise,
     when the centred time plus the flick time (+0x130) is greater than the game time: when x is greater
     than a function static, the state becomes 1; otherwise, when the negated static is greater than x
     (the negated static is loaded and compared with x), the state becomes 2. The static is a float at
     0x007DDE28, 0.75 in the data, with no guard.
   - **State 1.** When the centred time plus the flick time is greater than the game time: when the stick
     is centred, the state becomes 0 and "flick right" (0x0082CD81) becomes true; when it is not centred,
     nothing is changed. When the sum is not greater than the game time (the time has run out), the state
     becomes 0 and nothing else is written.
   - **State 2.** The same with "flick left" (0x0082CD80).

   The sum is always formed as the member plus the static timer.

## 2. 0x00610FD0: release the dead target

No arguments; returns a bool. No exception frame.

1. A local unsigned time: the hold seconds (+0x11C) times 1000.0, added to the death time (+0x114)
   converted from unsigned to floating point (with the usual add of 2 to the 32nd when the top bit is set),
   then truncated to a 32-bit integer by the inline conversion. The product is formed first. The player
   pointer is not tested for null in this function.
2. When 0x00575670 on the player with 5 (the chain saw is the weapon in hand) is true, 4000 is added.
3. Return true when the dead target (+0x110) is not null, `LookUpHandle` of the target (+0xE0) equals it,
   and the time is less than the game time. Otherwise false.

## 3. 0x00611580: select a target

No arguments, no result, no exception frame.

1. A local copy of the player pointer. Each of these three cases calls 0x00611070 with null and returns:
   - the player is sniping;
   - the player is in a vehicle, and 0x0058B690 on the member object at +0x2AC of the player (the
     vehicle's weapon is armed) is false, and the player's weapon is null;
   - 0x005865E0 (no arguments: rage is on) is false, and the player does not ask for a lock, and the
     player's weapon is not null, and virtual slot +0x134 of the weapon (fetched a second time) is true (a
     projectile weapon), and the player is not on a mounted gun.
2. A local direction choice, 0. "Has a locked target" is expanded in place here (the player global read
   again and not null, the player asks for a lock, `LookUpHandle` of the target is not null). When it
   holds: when "flick right" is true the choice becomes 2; then, when "flick left" is true, it becomes 1.
3. "Flick right" and then "flick left" are set to false.
4. 0x00614C20 on the target list (+0x3C) with (the player, read from the global again; the choice).
5. A local **best** is 0x006131B0 on the target list.
6. 0x00611070 with best when any of these holds, tested in this order: the choice is not 0 and best is not
   null; `LookUpHandle` of the target is null; 0x00610E00 (called, not expanded) is false.

## 4. 0x00611E00: the raise-weapon ray cast

No arguments, no result. Exception frame with handler 0x007180CD, used only while the function static of
step 4 is made. 0x54 bytes of locals.

1. Return when the player's weapon is null, or the weapon's virtual slot +0x13C (a melee weapon) is true,
   or the player is in a vehicle. The three are tested in that order.
2. A local vector **aim position**: a copy of the player's position (+0x64 of the player), with a function
   static added to y. The static is a float at 0x007DDE58, 0.95 in the data, with no guard; the game loads
   the static and adds y to it.
3. A local vector **target position** from 0x00611DC0.
4. A function static 64-bit mask at 0x0082CDA0, guard bit 0x1 of the word at 0x0082CDA8: the result of
   0x004216C0 (caller cleans up) with "CollisionShotgunRayBehaviourGroup".
5. A local ray-result record of 0x30 bytes (its hit point is at +0x08). 0x00424050 (caller cleans up, ten
   words of arguments) with (the address of the aim position, the address of the target position, the
   address of the record, the mask, 0.0, true, true, 0, 1). The last two are defaults.
6. When it returns true:
   - The distance to the target is the length of (aim position minus target position); the distance to
     the hit is the length of (aim position minus the hit point). Each is a square root of the squares
     summed z, then y, then x, expanded in place.
   - When the distance to the hit is less than the distance to the target: the difference (hit point minus
     target position) is put in a temporary vector and `math::Vector::MagnitudeSqr` is called on it; when
     the result is greater than a second static (a float at 0x007DDE54, 1.0 in the data, no guard), the
     raise time (+0x118) takes the game time.
7. A local bool is true when the raise time plus 500 is greater than the game time. When it differs from
   "the weapon is raised" (+0x144): the member takes it, and when the player (the global read again) is not
   null, 0x00572160 on the player.

The locals sit in this order from low to high addresses: the aim position, the temporary vector (shared by
the two differences that need storing), the target position, the record.

## 5. 0x00612880: update before the simulation (slot 8)

One argument, a pointer to the flow-time record; the callee removes it. No exception frame.

1. A local copy of the player pointer. When it is null: 0x00611070 with null, and return.
2. The player's intention is the object at +0x1B0 of the player; 0x00570BB0 is called on it. The game
   keeps a test of that address against null before the call.
3. §1.
4. When `LookUpHandle` of the target is null, or 0x00611130 with the target (looked up a second time) is
   false, or §2 is true: 0x00611070 with null.
5. When 0x006134E0 (caller cleans up) with the target is false: when the dead target (+0x110) differs from
   the target (looked up again), the dead target takes the target (looked up once more) and the death time
   (+0x114) takes the game time. Setting the time is a member expanded in place.
6. 0x00611300.
7. A switch on the job (+0x10C):
   - **0:** when the player is not sniping, §3.
   - **1:** §4.
   - **2:** a local collidable pointer, null. When the player has a vehicle, and 0x00636740 on the vehicle
     is not null, the pointer takes the word at +0x20 of that object (the vehicle and the object are each
     fetched again for this). When the pointer is not null, 0x00420830 (caller cleans up) with (it,
     false). Then "the locked target is visible" (+0x143) takes the result of 0x00612DB0 (caller cleans
     up) with the target. When the pointer is not null, 0x00420830 with (it, true).
8. 0x00612780.
9. When the pointer at +0x1AC of the player is not null and the pointer at +0x178 of that object is not
   null: 0x0040D150 on the latter with the flow-time argument. The game makes this a jump at the very end,
   passing its own argument on.

## 6. 0x00615050: the HUD updater's update

`TargetingHUDUpdater` is a script class (its class-record type is in the game's type information); its
own members start at +0x20. Members used: +0x24 the main reticle (a record of 0x1C bytes: a
world position, a camera-space position at +0x0C, a bool at +0x18); +0x40 the secondary reticle's offset
(three floats); +0x4C four more reticle records, the corners of the lock reticle; +0xC8, +0xCC, +0xD0 and
+0xD4 the last clip count, total count, alternate clip count and alternate total count sent out.

Statics of the class: a script-object pointer to the target HUD at 0x0082CDFC (word at 0x0082CE00), and one to
the targeting object at 0x0082CDF4 (word at 0x0082CDF8). Each use below
looks the object up afresh with 0x004BF5D0 on the pointer and its word.

No arguments, no result, no exception frame. 0x58 bytes of locals.

1. A local copy of the player pointer; when null, return.
2. 0x00614D80 on `this` (the reticle offsets).
3. Return when the target HUD is null, or the targeting object is null, or bit 0x01 of the byte at +0x58 of
   the HUD manager (pointer at 0x00827508) is clear, or the word at +0x44 of the object whose pointer is at
   0x00822C18 is not 0. Tested in that order.
4. Locals, initialised in this order: x = 0.0, y = 0.0, a bool **off screen** = false, a bool **behind** =
   false. 0x00613970 on the main reticle with the addresses of (x, y, behind, off screen).
5. 0x005D4140 on the target HUD with the addresses of x and y.
6. **When behind is false:**
   1. A local reticle record is default-constructed in place (both vectors zero, the bool false). A
      temporary vector receives the main reticle's camera-space position (+0x30) plus the secondary offset
      (+0x40), through the vector-add member 0x004018E0 (called on +0x30 with the temporary's address and
      the address of +0x40); 0x00613B10 is then called on the local record with the address that member
      returned.
   2. 0x00613970 on the local record with the same four addresses as step 4. 0x005D4190 on the target HUD
      with the addresses of x and y.
   3. When 0x00610E00 on the targeting object is true: three local arrays, four floats of corner x, four
      floats of corner y and four bools; and an inner pair of floats separate from the outer x and y. For
      each of the four corner records in turn: 0x00613970 with the addresses of (inner x, inner y, behind,
      off screen); the corner's x and y are stored; its bool is true when behind is false and off screen is
      false. Then 0x005D4A10 on the target HUD with (the x array, the y array, the bool array). The loop steps a
      pointer through the corner records by 0x1C and counts 0 to 3. On the stack, the bool array is
      lowest, then the y array, then the x array; the y array lies over the temporary vector of step 6.1,
      which is dead by then.
7. **When behind is true:** 0x00611070 on the targeting object with null.
8. 0x00614C70 on `this` with the player. 0x006143D0 on `this`.
9. Locals: the weapon type (0x00572CC0), the weapon (0x00575CE0), the data broker (0x00430570, no
   arguments), fetched in that order. When the weapon is null, return.
10. Four "send when changed" steps of one shape: the getter is called on the weapon; when the member
    differs from the result, the getter is called a second time, the member takes that result, and
    0x004310C0 on the data broker is called with (a key, the value, 0).
    - `WeaponStateProp::GetClipAmmoCount`, member +0xC8, key 0x7D;
    - `WeaponStateProp::GetTotalAmmoCount`, member +0xCC, key 0x7E;
    - and only when the weapon type is 14 or 12 (tested in that order):
      `WeaponStateProp::GetAlternateClipAmmoCount`, member +0xD0, key 0x7F; then 0x0060D880, member +0xD4,
      key 0x80.

## 7. What to check first when building

- §1: the three states repeat the same time test and the same "centred" test as written text, not through
  a shared helper; the compiler has merged only the common tail that sets the state to 0.
- §3 has "has a locked target" twice: once expanded in place and once as a call.
- §4 and §1 have function statics with a starting value and no guard; only the mask of §4 has a guard.
- §6 belongs in the HUD updater's file.
