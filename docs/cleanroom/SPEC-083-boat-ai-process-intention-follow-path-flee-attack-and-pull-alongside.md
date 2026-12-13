# SPEC-083: `BoatAIBehaviour`: process, intention, follow path, flee, attack, pull alongside

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members are named as in [SPEC-025 D.0](SPEC-025-game-objects-round-4.md); helpers, enumerations and records
as in [LAYOUT-BoatAIBehaviour](LAYOUT-BoatAIBehaviour.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x0054AE90 | 532 | process (slot 30) |
| 2 | 0x00548C60 | 398 | make the intention from a target |
| 3 | 0x00549E00 | 817 | follow the path |
| 4 | 0x00548DF0 | 684 | flee |
| 5 | 0x0054AC10 | 470 | attack |
| 6 | 0x005490A0 | 2,008 | pull alongside |
| 7 | 0x005484F0 | 358 | check for crash collisions: already in SPEC-025 D.8 |

## 0. Shapes of the small helpers

Expanded in place unless a section says "called".

- **Project to 2-D** of a 3-D vector: a 2-D vector made of its x and its z, returned by value. The game just
  reads the two floats.
- **2-D dot product**: unless a section says otherwise, the y product is computed first and the x product
  added to it. **3-D dot product**: the order is given where it is used.
- **2-D length**: y times y, plus x times x, then the square root.
- **Absolute value**: a copy in a stack slot, "and" with 0x7FFFFFFF held in a register, then loaded.
- **Nearly equal to zero**: the absolute value compared with 0.00001 (0x00745E28); "less than or equal"
  counts as equal.
- **Minimum**: first tested "less than" second; when true the first, otherwise the second.
- **Maximum**: first tested "less than" second; when true the second, otherwise the first.
- **Clamp** (value, low, high): when the value is not less than low and not greater than high, the value;
  otherwise, when the value is greater than high, high; otherwise low.
- **2-D safe normalise**, when expanded (§3 only): the squared length is compared with the float at
  0x007CDFAC. When it is less, the vector becomes (0, 0) and the result is 0. Otherwise a reciprocal of the
  square root is taken, both parts are multiplied by it, and the result is 1.0 divided by that reciprocal.
  In §2 the same member is **called**: 0x004E8C80.
- **Division by a constant** is a multiplication by its reciprocal: by 3.6 → 0.277778 (0x00745E2C); by 1000.0
  → 0.001 (0x0073CB48); by 600.0 → 0.00166667 (0x00745EE8); by 50.0 → 0.02 (0x0073EB2C); by 35.0 → 0.0285714
  (0x00745EE0).
- **Game time in milliseconds**: the `int` at +0x2C of the flow manager, whose pointer is at 0x0080AC04,
  loaded as a signed integer.

## 1. 0x0054AE90: process

`bool (const flow-time record&)`, virtual; the callee removes 4 bytes. 0x24 bytes of locals. "Step" is the
float at +0x0C of the argument. It always returns true; the game has a separate copy of the exit after most
cases.

1. A reference to the intention record (boat engine (+0x3C) plus 0x18); its reset is called (0x004C8F10).
2. The step is added to the state time (+0x48) and to the attack-state time (+0x54).
3. When the active boat's health (0x006365F0 on +0x38) is less than or equal to 0, "set state" is called
   with 7. That member is defined later in the same file and is expanded here: when the state (+0x44) is not already 7, the state becomes 7, the state
   time becomes 0, and "set attack state" (also a member defined later in the file) is applied with 0 — when the attack state (+0x50) is not
   already 0, it becomes 0 and the attack-state time becomes 0.
4. **When the crashed timer (+0x80) is greater than 0:**
   1. The step is subtracted from it.
   2. A reference to the motion state. A local vector is a copy of its heading (+0x64).
   3. To it is added: the motion state's sideways vector (+0x4C) times 0.5, times the sine of (game time over
      1000.0). The vector is multiplied by 0.5 first.
   4. It is passed to `math::Vector::NormalizeSafe`; the length is discarded.
   5. 0x00548990 is called with (its address, the wanted speed in metres per second plus −10.0). The game
      subtracts 10.0 (0x00763E28).

   The three constant statics of this block (1000.0, 0.5, −10.0) are folded.
5. **Otherwise:** 0x005484F0 is called and its result ignored. Then a switch on the state:
   - 0 and 7: nothing.
   - 1: 0x0054A140 (step).
   - 2: 0x0054AC10 (step).
   - 3: 0x0054ADF0 (step); then, when the path's node count is greater than 1, 0x00549E00 (step).
   - 4: 0x0054A1B0 (step).
   - 5: 0x00548DF0 (step); then the same node-count test and call.
   - 6: 0x005488C0 (step); then the same node-count test and call.

   The game subtracts 1 from the state and jumps through a table of six entries at 0x0054B08C; states 3 and
   5 share the node-count test. The count is compared as an unsigned byte.

## 2. 0x00548C60: make the intention from a target

`void (const 2-D vector& wanted position, bool stop at the destination)`, a member; the callee removes 8
bytes. 0x20 bytes of locals.

1. A local 2-D position is the projection of the boat's position (+0x30, then +0x64). A local 2-D direction,
   the projection of the boat's direction, is declared next; it is never used and the game has no code for
   it.
2. A local 2-D vector, the **wanted direction**, is the wanted position minus the position. A local
   distance is the value the 2-D safe normalise 0x004E8C80 returns for it.
3. A local 2-D velocity is the projection of the active boat's velocity (0x00636EF0 on +0x38).
4. A reference to the motion state. A constant local **speed** is its +0x84.
5. A local **steering speed**: when the speed is less than or equal to the wanted speed in metres per second,
   it is that wanted speed; otherwise it is the square root of (the wanted speed squared plus the highest
   cornering acceleration (+0x7C) times the distance). The source calls the wanted-speed inline four times
   in this function; the game computes it once here, and squares it as the km/h value times itself times
   0.0771605 (0x00745ED4).
6. A local 2-D vector is the projection of the motion state's sideways vector (+0x4C). A constant local,
   the **cosine**, is its dot product with the wanted direction.
7. Unless the cosine is nearly equal to zero:
   - a constant local, the smallest turning radius, is speed times speed over the acceleration (the game
     divides first, then multiplies by the speed);
   - a constant local, the needed turning radius, is the distance times 0.5, over the absolute value of the
     cosine (the game divides first, then multiplies by 0.5);
   - when the smallest is greater than the needed, the steering speed becomes the square root of (the
     acceleration times the needed radius).
8. The steering speed becomes the minimum of (the wanted speed in metres per second, itself).
9. A local second speed is the length of the 2-D velocity. A local braking distance is that speed squared,
   times 0.5, over the acceleration (the game: speed over acceleration, times speed, times 0.5).
10. When "stop at the destination" is true and the distance is less than the braking distance, the steering
    speed becomes 0. The game computes the length before it tests the flag.
11. 0x00548990 is called with (the address of a temporary 3-D vector (wanted direction x, 0, wanted
    direction y), the steering speed).
12. A function static `bool` at 0x007CDFAA, starting true and not constant. When it is false, the
    intention's thrust factor (boat engine +0x1C) is set to 0.

The game keeps the steering speed in the first argument's stack slot.

## 3. 0x00549E00: follow the path

`void (float seconds)`, a member; the callee removes 4 bytes. 0x2C bytes of locals. The argument is not
used.

### 3.1 The closest point on the path

1. A local 2-D position, the projection of the boat's position.
2. A local closest squared distance, 1,000,000.0 (the square of 1000.0, folded; bit pattern 0x49742400). A
   local closest node, −1. Two local 2-D vectors without a value: the closest position on the path, and the
   closest direction to the point (the second is only written, and the game has no code for it). A local
   node count, the path's node count as an `int`.
3. A loop with a node index from 1 while less than the count:
   1. Two references: the node before (0x0055B570 with index minus 1) and this node (0x0055B570 with the
      index).
   2. A local projection is clamp (P, 0, 1.0), where P is the engine's inline "project a point on a 2-D
      line" (not in the material). As the game has it: with d the second node minus the first, P is the
      negation of (((first x minus position x) times d x, plus (first y minus position y) times d y),
      divided by (d x times d x plus d y times d y)). There is no test for a zero divisor.
   3. A local 2-D vector, the position on the path, is the first node times (1.0 minus the projection), plus
      the second node times the projection.
   4. A local 2-D vector is the position on the path minus the position; a local squared distance is its
      squared length.
   5. When it is less than or equal to the closest squared distance: the closest squared distance, the
      closest node and the closest position take the new values; and when the projection equals 1.0 exactly,
      the closest node goes up by one.

### 3.2 Looking ahead

1. "Approaching the end" (+0x148) is set to false.
2. **When the closest node is greater than 0:**
   1. A local 2-D velocity, the projection of the active boat's velocity; a local speed, its length.
   2. A local look-ahead distance: speed times speed over the acceleration (+0x7C), times 0.5 (the game:
      speed over acceleration, times speed, times 0.5).
   3. A constant static 20.0, folded. The block attributes pointer (0x004D0B10 on the vehicle engine,
      +0x34). A local smallest look-ahead is the attributes' length forward (+0x00) plus 20.0 (0x00746614).
   4. The look-ahead distance becomes the maximum of (the smallest look-ahead, itself).
   5. A local 2-D look-ahead position, a copy of the closest position. A local look-ahead node, declared
      without a value before the loop.
   6. A loop with the look-ahead node from the closest node while less than the count: a local 2-D
      direction is the node's position (0x0055B570) minus the look-ahead position; a local distance is its
      safe normalise (expanded). When the look-ahead distance is less than that distance, the look-ahead
      position has (direction times the look-ahead distance) added and the loop ends. Otherwise the
      look-ahead position has (direction times the distance) added, and the distance is subtracted from the
      look-ahead distance.
   7. "Approaching the end" becomes whether the look-ahead node is greater than or equal to the count.
   8. 0x0055C350 is called on the path with (closest node, address of the closest position, look-ahead node
      plus 1, address of the look-ahead position).
   9. 0x00548C60 is called with (address of the look-ahead position, "approaching the end").
3. **Otherwise** the path is cleared (0x0055B540).

## 4. 0x00548DF0: flee

`void (float seconds)`, a member; the callee removes 4 bytes. 0x2C bytes of locals. The argument is not
used.

1. Four local floats that are not constants: 60.0; its square; the cosine of 45 degrees; 2.0. The first,
   second and fourth are folded where they are used (3600.0 at 0x00745EDC; 60.0 plus 2.0 as 62.0 at
   0x00745ED8; 60.0 times 0.5 as 30.0 at 0x00737760). The third is **not** folded: the game loads the
   double 0.785398… at 0x00730DA8 and takes its cosine at the point of use.
2. A local target type; the target is 0x00559010 with (address of the type, the engage id (+0x24)). When it
   is null, the path is cleared and the function returns.
3. Local 2-D vectors in this order: the target position and the target direction (projections of the
   target's +0x64 and +0x54), the boat's position, and "from the target", the position minus the target
   position.
4. A local float is the **length** of "from the target" (the source names it as a square, but it is the
   length). A local flag, **make a path**, true.
5. When that length is less than 3600.0:
   - **When it is less than 1.0:** make a path becomes false; with a reference to the intention record, its
     thrust factor is set to 1.0 and then its steering factor to 0.
   - **Otherwise:**
     1. A local distance is the square root of that length. "From the target" is divided by it (one
        reciprocal, two multiplications).
     2. The wanted position (+0x5C) becomes the target position plus ("from the target" times 62.0).
     3. When the dot product of "from the target" and the target direction is greater than the cosine of 45
        degrees: a local 2-D sideways vector is (minus target direction y, target direction x); when its dot
        product with "from the target" is less than 0, it is scaled by −1.0 (a multiplication by the
        constant at 0x007495E8); the wanted position has (sideways times 30.0) added.
     4. When the water manager's 0x0055BDB0 with (address of the wanted position, "can use shallow water"
        (+0x75)) returns true:
        - a local 2-D vector, sideways from the target, is (minus "from the target" y, "from the target"
          x); when its dot product with the target direction is greater than 0, it is scaled by −1.0;
        - the wanted position becomes the target position plus (that vector times 62.0);
        - when the same water test returns true again, the wanted position becomes the target position
          minus (that vector times 62.0);
        - when the same water test returns true a third time, make a path becomes false and 0x00548C60 is
          called with (address of the target position, false).
6. When make a path is true, 0x005487D0 is called; otherwise the path is cleared.

The water manager is fetched (0x0055C440) again before each of the three tests. The game has no storage for
the flag: each "false" outcome clears the path and returns on the spot.

## 5. 0x0054AC10: attack

`void (float seconds)`, a member; the callee removes 4 bytes. This function sets up a frame pointer and
aligns its stack to 8 bytes; 0x28 bytes of locals.

1. A local target type; the target is 0x00559010 with (address of the type, the engage id). When it is null,
   the path is cleared and the function returns.
2. Local 2-D vectors in this order: the target position; the target direction; the target velocity; the
   boat's position; the boat's direction.
   - The target velocity is the projection of what a file-level helper returns. That helper (a plain
     function defined just before this one, taking the type and the target, returning a reference to a 3-D
     vector) is expanded here: for type 0 the result of 0x00572E60 on the target; for types 1 to 4 the
     result of 0x00636EF0 on the result of 0x00636650 on the target; for anything else the engine's
     zero vector at 0x00831664.
   - **The game has no target-direction local.** Where the calls below take "the target direction", the
     game passes the address of the boat's position local. The material declares and passes a real
     target-direction vector; the game wins.
3. When the attack state (+0x50) is 0, it becomes 1.
4. When the attack type (+0x4C) is 2 and the target type is not 2, the attack type becomes 1. Otherwise,
   when the attack type is not 2 and the target type is 2, the attack type becomes 2.
5. A switch on the attack type:
   - **0:** 0x0054A630 with (seconds, address of the position, address of the direction, address of the
     target position, "the target direction", address of the target velocity); then 0x00549E00 (seconds).
   - **1:** a local water-boundary pointer, null. When the water manager's 0x0055BA40 with (address of that
     pointer, 1, address of the target position, "can use shallow water") returns more than 0: 0x00549880
     with the same six arguments as above and the boundary pointer as a seventh. Otherwise 0x0054AA40 with
     the six. Then, in both cases, 0x00549E00 (seconds); the game has that call once in each arm.
   - **2:** when the target type is 2: a local boat pointer is the target; 0x005490A0 is called with
     (seconds, the target, the result of 0x00633E80 on the target with this object's boat (+0x30)).
   - anything else: nothing.

## 6. 0x005490A0: pull alongside

`void (float seconds, BoatObject* target, escort position)`, a member; the callee removes 12 bytes. 0x54
bytes of locals. The seconds are not used.

### 6.1 Set up

In this order:

1. The target's engine (0x00636740 on the target); a reference to its motion state; a constant local target
   speed, the motion state's +0x84; the target's block attributes (0x004D0B10).
2. A local vector, the target position (copy of the target's +0x64); a local vector, the target facing (copy
   of +0x54).
3. A constant local top speed (LAYOUT-BoatAIBehaviour §4); this boat's block attributes; a reference to this
   boat's motion state.
4. A local vector, the **steer-at position**, a copy of the target position.

### 6.2 The place beside the target

Three constant statics, 25.0, 10.0 and 16.0, folded.

- **Escort position 1:** an offset is the target's length forward plus this boat's length backward plus
  25.0 (the game loads this boat's value first). The steer-at position has (target facing times the offset)
  added.
- **Escort position 3:** an offset is the target's length backward plus this boat's length forward plus
  16.0. The steer-at position has ((the negated target facing) times the offset) added. The game negates
  each part and then multiplies.
- **Otherwise:** an offset is the target's half width plus this boat's half width plus 10.0 (again this
  boat's first). A local vector, the side, without a value: for escort position 2 it is the two-argument
  cross product of (0, −1.0, 0) and the target facing; for any other it is the cross product of (0, 1.0, 0)
  and the target facing. Both are expanded with the multiplications by 0 kept. The steer-at position has
  (side times the offset) added.

### 6.3 Drift while fighting

1. A local driver is the character in seat 0 of this boat (0x00637370 with 0 on the result of 0x00636650 on
   the boat). A local target driver is the same for the target.
2. When the escort position is 4 or 2, tested in that order, and the target driver is not null, and
   0x004FF030 with the target driver, called on the result of 0x00574010 on the driver, returns true:
   - the steer-at position has added: the target facing times 4.0 (0x0074660C), times the sine of (game time
     over 1000.0);
   - then: the target's sideways vector (target engine +0x204) times 4.5 (0x00745EEC), times the sine of
     (game time over 600.0);
   - then: the target facing times 10.0.

   The six constant statics of this block are folded. The game converts the time to float once.
   (0x00574010 returns the character's AI behaviour; the repository's name on that address is another
   class's.)

### 6.4 When the place is on the far side of the target

A constant static 20.0, folded.

When the dot product of (steer-at position minus target position) and (target position minus this boat's
position) is greater than 0 (x product, then z product added, then y product added):

1. A local vector, the shift, is the steer-at position minus the target position; it is replaced by its
   one-argument cross product with (target position minus this boat's position). Only the y of that product
   is needed and the game computes only that: shift z times the other's x, minus shift x times the other's
   z.
2. In both of the following arms the shift is assigned (steer-at position minus target position) again, its
   y is set to 0, it is normalised with 0x00660640, it is replaced by its one-argument cross product with a
   constant vector, and the steer-at position has (shift times 20.0) added. When the y of step 1 is greater
   than 0 the constant vector is (0, 1.0, 0); otherwise (0, −1.0, 0).

The game has the normalise call once in each arm and shares the final multiplication and addition.

### 6.5 Heading and speed

1. A local vector, the direction, is the steer-at position minus this boat's position. A local distance is
   the value `math::Vector::NormalizeSafe` returns for it.
2. A constant local, the **heading cosine**, is the dot product of the direction and the target's heading
   (target engine +0x21C). A constant local, the **facing cosine**, is the dot product of this boat's
   heading (its motion state's +0x64) and the target's heading. Both add the z product, then the y product,
   then the x product.
3. **When the facing cosine is greater than 0:**
   1. A constant static 50.0. A local steering factor is clamp (50.0 minus the distance, 0, 50.0) divided
      by 50.0.
   2. A local vector, the steering heading, is (steering factor times the target's heading) plus ((1.0
      minus the steering factor) times the direction).
   3. A local wanted speed, 0.
   4. When the heading cosine is greater than 0: a constant static 35.0; a local speed factor is clamp (35.0
      minus the distance, 0, 35.0) divided by 35.0; the wanted speed becomes ((1.0 minus the speed factor)
      times (top speed minus target speed)) plus the target speed; then it is multiplied by the facing
      cosine.
   5. Otherwise the wanted speed becomes clamp (target speed minus (distance times 0.5), 0, target speed).
   6. The wanted speed becomes clamp (itself, 0, the wanted speed in metres per second of +0x28).
   7. 0x00548990 is called with (address of the steering heading, the wanted speed).
4. **Otherwise:**
   - when the distance is greater than 40.0 (0x00730C88): a local wanted speed is clamp (top speed, 0, the
     wanted speed in metres per second); 0x00548990 with (address of the direction, that speed);
   - otherwise: a local wanted speed is clamp (distance minus 25.0, 0, the wanted speed in metres per
     second); 0x00548990 with (address of the direction, that speed).

The game has the call to 0x00548990 once, reached from every arm with the vector's address already chosen.
It keeps the target speed in the second argument's stack slot and reuses the third argument's slot for the
wanted speed.

## 7. 0x005484F0: check for crash collisions

[SPEC-025 D.8](SPEC-025-game-objects-round-4.md) (with A.12) already describes this function step by step and
it agrees with the material. One fact to add about the shape: the four-part condition that opens the function
is one `if` with its parts in this order — "was in a collision"; the other vehicle is not null; (the other
vehicle is driven by the player, or its game object is the engage target); the other vehicle's AI state type
is not the traffic one. The target is fetched (with a local target type) before the collision state is read.

## 8. What to check first when building

- §5: the game's missing target-direction local, and the 8-byte stack alignment of that function.
- §4: the cosine of 45 degrees is computed at run time from a double; the other three "constants" are plain
  locals that fold.
- §3 expands the 2-D safe normalise while §2 calls it.
- §1: "set state" and "set attack state" are ordinary members that the compiler expands there.
