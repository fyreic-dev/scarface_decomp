# SPEC-093: steering avoidance: the state function, and `AIBehavior`'s path adjustment around a vehicle

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members are named as in [LAYOUT-AISteeringAvoidanceState](LAYOUT-AISteeringAvoidanceState.md) and
[LAYOUT-AIBehavior](LAYOUT-AIBehavior.md).

| § | Address | Size | What | Belongs to |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 0x0050BCF0 | 1,172 | the state function, virtual slot 1 | `AISteeringAvoidanceState` |
| 2 | 0x005059C0 | 2,066 | adjust the path around a vehicle the character has walked into | `AIBehavior` |

§2 is filed under the state class in the list, but it is a member of `AIBehavior` and lives in that class's
source file. Its one caller is §1.

## 0. Vector helpers both functions call

None of these is expanded in place where a step names it.

| Address | Called on | Arguments | What |
| :--- | :--- | :--- | :--- |
| 0x00401840 | the result vector | (address of A, address of B) | cross product of A and B |
| 0x00401970 | a vector | one float | multiplies the vector by it |
| 0x00401910 | a vector | address of another | adds the other to it |
| 0x004012A0 | a vector | (address of a result, address of another) | this minus the other; returns the result's address |
| 0x004018E0 | a vector | (address of a result, address of another) | this plus the other; returns the result's address |
| 0x0044E9A0 | a vector | address of another | squared distance, a float |
| 0x00402A70 | (plain, caller cleans up) | (address of a result, a float, address of a vector) | the float times the vector; returns the result's address |
| 0x004015A0 | (plain, caller cleans up) | (address of a result, address of a vector, a float) | the vector times the float; returns the result's address |

`math::Vector::NormalizeSafe` returns the length it had, on the floating-point stack. Where a step says a dot
product is "summed z, y, x", the three products are added in that order.

## 1. 0x0050BCF0: the state function

Two arguments: the event (0 update, 1 enter, 2 exit) and the state; the callee removes 8 bytes. Returns a
bool: true when the pair was handled. No exception frame. 0x3C bytes of locals.

### 1.1 Before the states

These run on every call, whatever the event.

1. The character is `LookUpHandle` of the owner's +0x84. (The source also reads the game time into a local
   that is never used; nothing of it is left.)
2. A local **seconds**: the float at +0x0C of the clock, copied as raw bits.
3. A local vector **push-out**: a copy of the vector 0x00572EE0 returns on the character, with the
   character's fall-correction vector added to it, component by component, x first. Then
   `math::Vector::NormalizeSafe` on it, the result dropped.
4. A local **push-out y**: the y of the push-out, copied. Then the y is set to 0 and the push-out is
   normalised again; this time the returned length is kept in a local, the **push-out length**.
5. When the event is 0: +0x48 becomes itself plus seconds (seconds is the first term of the addition).

The three scalars and the push-out are separate locals; three more 12-byte temporaries follow them on the
stack (§1.3 step 4).

### 1.2 State 0, inactive

- Enter and exit: nothing; return true.
- Update: the state 1 is asked for (0x004ABE50 with 1) when all four of these hold, tested in this order:
  1. the squared length of the wanted direction (`math::Vector::MagnitudeSqr` on +0x18, a call) is greater
     than 0.00001 (the float at 0x0073F05C);
  2. the push-out y is less than 0.9 (the float at 0x0075F8FC);
  3. the push-out length is greater than 0.00001;
  4. the dot product of the push-out and the wanted direction is less than −0.9 (the float at 0x0073C5A4).
     It is summed z, y, x, each product with the push-out's component as the first factor.

  Return true either way.
- Any other event: return false.

The game tests the event against 1 first, then 0, then 2. A negative state returns false before any of
this.

### 1.3 State 1, active

**Enter.**

1. +0x48, +0x4C and +0x50 are set to 0, in that order.
2. The vehicle id is the word at +0x194 of the character. When it is not 0: §2 is called on the owner with
   (the process-data pointer +0x14, the id). When it returns true: the state 0 is asked for, and return true.
3. Otherwise (no vehicle, or §2 returned false): the steering direction (+0x24) becomes the cross product of
   the push-out and the constant up vector (three floats (0, 1.0, 0) in the file's data at 0x007C8D20).
4. "Steering to the right" (+0x58) is whether the dot product of the wanted direction and the steering
   direction is greater than or equal to 0.0 (summed z, y, x, each with the wanted direction's component as
   the first factor). When it is false, the steering direction is multiplied by −1.0 (0x00401970).
5. +0x30 takes a copy of the steering direction. +0x3C takes the character's position from the process data
   (+0x08). Return true.

**Update.**

1. When the squared distance from +0x3C to the process data's position (0x0044E9A0 called on +0x3C) is
   greater than 100.0 (a float in the file's data at 0x007C8D2C): the state 2 is asked for; return true.
2. A float **scale**: 1 shifted left by the failure count (+0x54), converted from `int` to float. For the
   conversion the shifted value is stored in the stack slot of the function's own first argument (the
   event), not in a local.
3. When +0x48 is greater than twice the scale: the state 2 is asked for; return true. The game forms the
   "twice" by adding the scale to itself and compares that with the member, as "twice the scale is less than
   +0x48". Steps 1 and 3 share the one copy of "ask for state 2 and return".
4. Otherwise:
   1. When +0x50 is greater than the scale (tested as "the scale is less than +0x50", with the scale still
      on the float stack from step 3): +0x58 is turned over (true becomes false and false true); +0x30
      is multiplied by −1.0; +0x50 is set to 0.
   2. **When the push-out length is greater than 0.00001** (still colliding): +0x4C is set to 0. Then:
      - A first dot product, of the push-out and the wanted direction (summed z, y, x, the push-out's
        component first). When it is greater than 0.0, a difference is formed, the process data's position
        minus +0x3C (0x004012A0, into a temporary), and its dot product with the wanted direction is taken
        (summed z, y, x; in the z and y products the wanted direction's component is the first factor, in
        the x product the difference's). When that is also greater than 0.0: the state 0 is asked for.
      - In every other case: +0x24 becomes the cross product of the push-out and the up vector; when +0x58
        is false it is multiplied by −1.0. The first dot product is worked out again from memory, and when
        it is less than 0.0: 0.1 times the wanted direction is formed (0x00402A70, into a first temporary);
        0.9 times +0x24 is formed (0x00402A70, into a second temporary; the source writes 1.0 minus 0.1, and
        the game has the single constant 0.9); the two are added (0x004018E0 called on the second product
        with a third temporary for the result and the first product as the other); the sum is copied to
        +0x24, which is then normalised. Last, +0x30 takes a copy of +0x24.
   3. **Otherwise** (no collision this frame): +0x4C becomes seconds plus itself. When the new value is
      greater than 1.0 (the float at 0x0073F058): the state 0 is asked for. Otherwise +0x24 becomes the
      cross product of +0x30 and the up vector, and when +0x58 is false it is multiplied by −1.0.
   4. Last, whichever branch ran: the dot product of the wanted direction and +0x24 (summed z, y, x; the
      wanted direction's component is the first factor in the z and y products, +0x24's in the x product).
      When it is less than 0.0, +0x50 becomes seconds plus itself; otherwise +0x50 is set to 0. Return true.

   The temporary of the difference and the first product temporary share one 12-byte slot; the third and
   the second temporaries have slots of their own.

**Exit.** +0x24 is cleared (z, then y, then x) and +0x48 is set to 0. Return true.

Any other event: return false.

### 1.4 State 2, failed

Enter, update and exit do nothing and return true (the game tests the event against 1, then 0, then 2).
Any other event, and any other state, returns false.

## 2. 0x005059C0: `AIBehavior`, adjust the path around a vehicle

Two arguments: the address of the process data and a vehicle id; the callee removes 8 bytes. Returns a bool:
true when the path was changed. No exception frame. 0xEC bytes of locals.

### 2.1 Checks

Return false when any of these holds, tested in this order:

1. "a path is being worked out" (+0x54C) is true;
2. the path (+0x9C) is still pending (0x0044CBF0);
3. the path is not valid (its virtual slot 1);
4. "moving to a destination" (+0x549) is false;
5. the count of adjustments (the byte +0x548, unsigned) is 2 or more.

Then a local **node count**: the path's 16-bit count (+0x0C of the path), sign-extended. Return false when
it is above 25, compared unsigned.

The vehicle is `LookUpHandle` of the id. Return false when it is null or its type (+0xC8 of the vehicle) is
not 1, a wheeled vehicle. (The source finds the script object by id and converts it with a checked
conversion; the game has just the handle look-up.)

The vehicle's active object is 0x00636650 on the vehicle; its engine is the object embedded at +0x48 of
that (its address is formed by adding, nothing is loaded); the engine's transform is the matrix at +0x34 of
the engine, whose address is kept in a local. A local **box**
record is filled by 0x004D0B30 on the engine; return false when that returns false.

### 2.2 The box in world space

The box's centre is transformed in place (0x006610F0 on the transform with the centre's address as both
arguments). Each of the three axis vectors is rotated in place by `math::Matrix::RotateVector` on the
transform, in a loop of three.

### 2.3 Where the path enters and leaves the box

Locals: a **current node**, the path node index (the signed 8-bit +0x544) minus 1; two **face numbers**,
both −1; an array of two **crossing points**, built by the compiler's array-construction helper 0x00401A90
with (its address, 12, 2, the empty function 0x0046D130), which removes its own four arguments; a **found count**, 0; two points, **from** and
**to**. "To" starts as the position of the node at the current node. Every node is fetched with the index
cut to 16 bits and sign-extended.

Then a loop:

1. "From" takes "to". "To" takes the position of the node after the current node.
2. A local **ray direction** is "to" minus "from"; it is normalised and the returned **length** is kept.
3. A local result record of four words: two distances along the ray (+0x00 and +0x04) and the two faces
   they go with (+0x08 and +0x0C). 0x004BF3D0 (plain, caller cleans up) with (the address of "from", of the
   ray direction, of the box, of the result) returns whether the ray meets the box.
4. When it does:
   - When the first distance is greater than or equal to 0.0 and at most the length: the face
     number at the found count takes the first face; the crossing point at the found count takes "from"
     plus (the ray direction times the first distance; 0x004015A0 into a temporary); the found count goes
     up by 1.
   - Otherwise, when the first distance is at most 0.0 and the current node equals the path
     node index minus 1 (the member read again): the face number takes the first face, the crossing point
     takes "from", and the found count goes up by 1.
   - Then, in either case or neither: when the second distance is greater than or equal to 0.0 and at most the length: the face number at the found count takes the second face; the crossing point
     takes "from" plus (the ray direction times the second distance, into a second temporary); the found
     count goes up by 1.
5. When the found count is 2 or more, leave the loop. Otherwise the current node goes up by 1; the loop goes
   on while it is below the node count minus 1, compared unsigned. When the loop ends this way the function
   returns false at once.

Each sum "from plus the product" adds x, y and z with "from"'s component as the first term.

### 2.4 Checks on the faces

Return false when the first face number's remainder on division by 3 is 1, or the second's is, or the two
face numbers are equal. The divisions are signed.

### 2.5 Rebuilding the path

1. When the path node index is not greater than the current node: the node at the path node index is removed
   (0x0044D3E0) once for each index from the path node index to the current node inclusive. The member is
   read again for every call.
2. The box's first half-size has 0.25 added (the float at 0x007652E4) and its third has 0.75 added (the
   float at 0x00746138).
3. For an index of 1 and then 0: the face number at the index is divided by 3 (signed). A local **amount**
   is 0.25 when the remainder is 0, otherwise 0.75. A local **sign** is 1.0 when the quotient is 0,
   otherwise −1.0. The box's axis vector numbered by the remainder is multiplied by the sign (0x004015A0)
   and the result by the amount (0x004015A0 again); that is added to the crossing point at the index
   (0x00401910); and the crossing point is inserted in the path at the path node index (0x0044DA30 with the
   point's address, the index, 0 and 0xFFFD). The amount is pushed before the first call's three arguments
   and stays on the stack to be the second call's last argument; the two products go into two separate
   temporaries.
4. A local **ground height**: the float at +0x34 of the transform (the y of its position row), copied as
   raw bits.

### 2.6 Which corners to walk round

Locals **corner one** and **corner two**, both −1.

A constant table of twelve rows of four signed bytes is at 0x0073EE2C. Read from the game:

| Row | first face | second face | corner one | corner two |
| :--- | :--- | :--- | :--- | :--- |
| 0 | 0 | 2 | 2 | −1 |
| 1 | 0 | 3 | 3 | 4 |
| 2 | 0 | 5 | 3 | −1 |
| 3 | 2 | 0 | 2 | −1 |
| 4 | 2 | 3 | 5 | −1 |
| 5 | 2 | 5 | 2 | 3 |
| 6 | 3 | 0 | 4 | 3 |
| 7 | 3 | 2 | 5 | −1 |
| 8 | 3 | 5 | 4 | −1 |
| 9 | 5 | 0 | 3 | −1 |
| 10 | 5 | 2 | 3 | 2 |
| 11 | 5 | 3 | 4 | −1 |

The rows are looked at in groups of three. For a group whose first row's first byte equals the first face
number: its three rows are tried in turn, and the first whose second byte equals the second face number
gives corner one (third byte) and corner two (fourth byte). The search over groups stops as soon as corner
one is 0 or more.

**When corner two is 0 or more**, the far side of the vehicle is weighed against the near one:

1. A local **point of interest** and a local bool **nearest wins**. When `LookUpHandle` of the engage target
   (+0x224) is not null: the point is the process data's target position (+0x58) and the bool is false.
   Otherwise the point is half the sum of the two crossing points (each sum has the second point's component
   as the first term; each is then multiplied by 0.5) and the bool is true.
2. Two more constant byte tables, read from the game. The **pair table**, two rows of four at 0x0073EE14:

   | Row | byte 0 | byte 1 | byte 2 | byte 3 |
   | :--- | :--- | :--- | :--- | :--- |
   | 0 | 3 | 4 | 2 | 5 |
   | 1 | 3 | 2 | 4 | 5 |

   The **order table**, four rows of four at 0x0073EE1C:

   | Row | byte 0 | byte 1 | byte 2 | byte 3 |
   | :--- | :--- | :--- | :--- | :--- |
   | first | 0 | 1 | 2 | 3 |
   | second | 1 | 0 | 3 | 2 |
   | third | 2 | 3 | 0 | 1 |
   | fourth | 3 | 2 | 1 | 0 |

   For each row R of the pair table, and inside that for each row P of the order table: when R at position
   P[0] equals corner one and R at position P[1] equals corner two, the **opposite corners** are R at P[2]
   and R at P[3], and the search ends. The source leaves the two opposite corners without a value when
   nothing matches; in the game both then take the word in the stack slot that holds the transform's
   address.
3. Four corner points are fetched with 0x00662EE0 on the box, in this order: corner one, corner two, the
   first opposite corner, the second opposite corner; each into its own local vector.
4. Two averages: half of (corner two's point plus corner one's), and half of (the second opposite point plus
   the first). Each is a sum then three multiplications by 0.5.
5. Two squared distances from the point of interest, each taken from (the point minus the average) and
   summed z, y, x.
6. When "nearest wins" is true and the opposite distance is less than the corner distance, or it is false
   and the opposite distance is greater: corner one and corner two are replaced by the opposite corners.

### 2.7 Adding the corners, and the end

1. Corner one's point is fetched (again) with 0x00662EE0 and its y is set to the ground height.
2. When corner two is 0 or more: its point is fetched, its y is set to the ground height, and it is inserted
   in the path at the path node index plus 1 (0x0044DA30 with 0 and 0xFFFD as before).
3. Corner one's point is inserted at the path node index plus 1.
4. 0x00500CC0 on `this` with (the process data, the address of a local float that is not used afterwards).
   The local sits in the stack slot that held the transform's address until now.
5. The steering-avoidance member's wanted direction is set: 0x0050BC60 on +0x17C with the process data's
   move vector (+0x104) passed by value.
6. The byte +0x548 goes up by 1. Return true.

## 3. What to check first when building

- §1 is the state-machine macro shape the cover state (SPEC-084) and the strafe state use: the common part
  of §1.1 runs before the dispatch on state and event, and unknown pairs return false.
- §1.3: the limits "2 seconds times the scale" and "1 second times the scale" share one conversion of the
  shifted value; the 1.0 leaves no multiplication.
- §2 belongs in `AIBehavior`'s source file. Its locals from, to, ray direction, the result record, the box,
  the two crossing points, the four corner points, the point of interest and the two product temporaries are
  all separate objects, though the compiler lets some that are not alive together share stack slots (the
  point of interest uses "to"'s slot; the second opposite corner's point uses the face numbers' slot).
- The three byte tables of §2.6 are function-level constants and sit together in the read-only data, the two
  small ones before the large one.
