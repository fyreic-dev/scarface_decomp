# SPEC-095: `ActiveBoatObject`: the place to get out, the sound update and the constructor, as the source shapes them

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source of this game, in the copy on the contributor's own
computer: the boat object's header and source file and the vehicle sound source file.
**Checked against:** the PC 1.00.2 game's own code. Every statement was read from the game's instructions.
**Scratch compiles:** none.
**Read first:** [LAYOUT-ActiveBoatObject](LAYOUT-ActiveBoatObject.md) (members, statics and slots) and
[SPEC-032](SPEC-032-active-vehicle-boat-and-cut-scene-vehicle-action.md) Part C, which already says what
slot 4 and slot 17 do. This page adds how the source is shaped, which the earlier pages left out. Members by
offset, functions by address; written in sentences.

---------------------------------------------------------------------------------------------------

## 0. Coverage of the six open functions on the to-do list

| Address | Bytes | Whose it is | Here |
| :--- | ---: | :--- | :--- |
| 0x00633FD0 | 1,569 | this class's virtual slot 4 | §1 (what it does: SPEC-032 C.1) |
| 0x0063B170 | 273 | this class's virtual slot 17 | §2 (what it does: SPEC-032 C.4) |
| 0x00633CC0 | 147 | this class's constructor | §3 (what it does: LAYOUT-ActiveBoatObject §1) |
| 0x004C6ED0 | 165 | `BoatEngine`'s constructor; this class's constructor is its one caller | **the material does not cover it** |
| 0x004CE530 | 755 | a member of the record at +0x24 of the object behind the static pointer 0x0082E2DC; slot 1 is its one caller | **the material does not cover it** |
| 0x0049E030 | 229 | the sound system's "make a boat sound player"; slot 16 is its one caller | **the material does not cover it** |

So three of the six can be described from the material, and all three were already described by what they
do. What follows is only the shape of their source.

## 1. 0x00633FD0: a place to get out (virtual slot 4; one argument, a reference to a vector; returns a bool)

Exception frame with handler 0x00718FAD. It is the compiler's, for the second function static (step 13); the
state is 0 only while that static is made. 0xB4 bytes of locals.

**The outline.** The function has one big "if" and a single `return false` after it. Inside the "if" there
are four places that return true: one in the dock part and one after each of the three shore probes.

1. **First static.** The first statement declares a function static `const` float whose starting value is
   the square of 6.0 written through an inline square helper, so the compiler makes it at run time behind a
   guard: bit 0x1 of the word at 0x0082E334, value 36.0 stored as a ready constant at 0x0082E330.
2. The class's shared "needs fixing" byte (0x0082E2D8) is set to false. (A local "found" flag that the
   source declares next is never used and leaves nothing.)
3. A reference to the boat's position: the base's vehicle-object member is a script handle (+0x08), so
   reading it is a call of `LookUpHandle`; the position is at +0x64 of the result. The game keeps this
   pointer for the dock part.
4. A reference to the velocity, from the base's getter 0x00636EF0. Its squared length is an inline helper,
   summed x, then y, then z, into a float local.
5. The big "if" tests "the squared speed is less than the static". The game compares and leaves for the
   final `return false` when it is not less.

**The dock part.**

6. A two-float local, the boat's flat position, is made by an inline helper from the position reference: it
   takes x and z.
7. A local dock pointer is the result of 0x0055BAD0 on the object 0x0055C440 returns, with (the address of
   the flat position, 10.0, and a third argument that the source leaves to its default, false).
8. Inside "if the dock pointer is not null":
   - Two two-float locals declared on one line, the dock point and then the outward direction, and an `int`
     that is never given a value. 0x0055B390 on the dock with (the dock point, the direction, the `int`,
     the flat position), all four by reference.
   - A block-level `static const` float 1.3; it is folded (the game reads 1.3 from the constant at
     0x0076400C).
   - A local vector, the ground point, made by the inline "flat to world" helper from (the dock point minus
     the direction times 1.3). The two-float product is formed first — the game multiplies the direction's
     second part and then its first part by 1.3 — and then subtracted from the dock point.
   - A ray-result record local, and a 64-bit mask local that starts at 0 and then has (1, as the 64-bit
     mask type, shifted left by the world bit, 63) or-ed into it. The game has only the finished value: low
     word 0, high word 0x80000000.
   - "If" 0x004258B0 with (the ground point plus a temporary vector that points up, a temporary vector
     (0, −1.0, 0), 6.0, the mask, the result record). The source writes five arguments; the game pushes a
     sixth, 1, which is the function's default. **The game differs from the material here:** the game
     stores the start vector's y directly as 4.0 and performs no addition, while the material adds an
     upward 2.0 to the ground point. The x and z of the start are the two parts of the subtraction above.
     Either the "flat to world" helper gives the point a height of 2.0 that the compiler added to the 2.0,
     or the game's constant is 4.0; the game's bytes cannot tell these apart.
   - When the ray hits:
     - The argument takes the record's hit point (at +0x08 of the record). The game copies x through the
       float unit and y and z as plain words.
     - The same dock pointer variable is assigned again from the same search, this time with the third
       argument written as true.
     - Inside "if the dock pointer is not null": the dock's 0x0055B390 again with the same four variables.
       A local vector, the new heading, is constructed from (minus the direction's second part, 0.0, the
       direction's first part). "If" its dot product with the vehicle object's direction is less than 0.0
       — the handle is looked up again for this, the direction is at +0x54, and the sum runs z, then y,
       then x with the new heading as the first factor — the heading's inline "scale" member is called
       with −1.0: the game multiplies x, y and z in that order by the constant −1.0 (0x007495E8); it does
       not use a sign change. Then a two-float local, the new flat position, is the dock point plus the
       direction times (0.5 plus the half width). The half width is at +0x08 of the record 0x004D0B10
       returns for the engine (+0x48); the game loads the half width and adds 0.5 to it, multiplies the
       direction's first part and then its second part, and adds each to the dock point's part.
     - Then, in this order in the source: the "needs fixing" byte is set to true; the position row of the
       shared matrix is set with (the new flat position's first part, 0.0, its second part);
       `math::Matrix::IdentityProjection` on the matrix (0x0082E2E8); 0x00660D10 on the matrix with (the
       new heading, a temporary vector (0, 1.0, 0)). The game sets the byte and the row's 0.0 before the
       two products are finished, and stores the row's x (0x0082E318) and z (0x0082E320) last.
     - `return true`, placed after the inner "if", so it is reached whether or not the second search found
       a dock.
   - The "else" of the ray test holds only an assertion and leaves nothing.

**The shore part** follows the dock "if" directly, still inside the big "if". It is reached when no dock was
found or when the dock's ray missed.

9. Two block-level `static const` floats, 2.0 and 2.5, both folded. A float local **width**: the half width
   (the engine's record again, +0x08) plus 2.0. A float local **length**: the record's first float (+0x00)
   plus 2.5. The record getter is called once for each. A third folded `static const`, 1.0, is declared
   after them and used in step 14.
10. A `const` reference to the vehicle object's transform: a third `LookUpHandle` of +0x08; the transform is
    at +0x34 of the object, so its first row is at +0x34 and its position row at +0x64. The game keeps the
    object pointer and the address of the position row for the rest of the function.
11. A folded `static const` 8.0. A local vector, the ray start, is a copy of the position row; then its y
    has 8.0 added by a separate statement.
12. Two more folded `static const` floats, 0.875 and 2.5.
13. A second ray-result record local, separate from the dock part's (the game gives them different stack
    slots). Then the **second function static**, a 64-bit mask: the result of 0x004216C0 with
    "CollisionAILineOfSightBehaviourGroup", or-ed with (1 shifted left by the world bit). Guard bit 0x2 of
    the same word 0x0082E334; value at 0x0082E328 (low) and 0x0082E32C (high). The game or-s 0x80000000
    into the high word only.
14. **Forward probe.** A local vector **target** is declared here: the position row plus (the vehicle
    object's direction times the length). The direction is read through a fourth `LookUpHandle`, at +0x54.
    A local vector **way** is declared as the target minus the ray start. A float local is the result of
    `math::Vector::NormalizeSafe` on the way, plus 1.0. "If" 0x004258B0 with (the ray start, the way, that
    float, the static mask, the second record) — again with the default sixth argument 1 — then a nested
    "if" with two tests joined by "and":
    - the hit point's y (the record's +0x0C) is less than 2.5;
    - the dot product of the record's normal (+0x14) with a temporary vector (0, 1.0, 0) is greater than
      0.875. The game really performs it: the normal's z times 0.0, plus the normal's x times 0.0, plus the
      normal's y (the product with 1.0 is dropped).

    When both hold the argument takes the hit point and the function returns true.
15. **Right probe.** The same target, way and float variables are assigned again (not declared again): the
    target is the position row plus (the transform's first row times the width); the rest is the same as
    step 14.
16. **Left probe.** The same with the target being the position row minus (the first row times the width).
17. The big "if" ends. `return false`.

Where the game keeps the folded constants of steps 9 to 14 (all in the file's read-only data, next to one another): 1.3 at 0x0076400C, 2.0 at 0x00764008, 2.5 at 0x00764004, 8.0
at 0x00764000, 1.0 at 0x00763FFC, 0.875 at 0x00763FF8. The two uses of 2.5 (step 9 and step 12) read the
same word.

In each probe the scaled vector is formed with the scalar (the length or the width) as the first factor of
every product, x, then y, then z; the way is then target minus ray start, x, y, z. The ray call's arguments are pushed
as: 1, the record's address, the mask's high word, its low word, the float, the way's address, the ray
start's address; the caller removes seven words. The first two probes go on to the next probe when any of
the three tests fails; the third goes to the final `return false`.

The game shares one copy of "the argument takes the hit point, return true" among the three probes. The
float that carries "length plus 1.0" reuses the stack slot of the **length** local of step 9.

## 2. 0x0063B170: the sound update (virtual slot 17; no arguments)

No exception frame; 0x54 bytes of locals: a 12-byte vector and a 0x48-byte record.

1. Two pointer locals come first: the engine, from the base's inline getter (the address of +0x48), and the
   boat engine, from the class's inline getter (the address of +0x660).
2. One "if" holds the whole body. It has three tests joined by "and", in this order: the sound player
   handle (+0x18) is not zero; the engine pointer is not null; the boat engine pointer is not null. The
   game keeps all three tests, although the last two are addresses of members.
3. Inside, "if the sound collision type (+0x14) is less than 0", it is set from 0x0049B8C0 with "boat".
4. A local vector is a **copy** (not a reference) of the velocity 0x00636EF0 returns. A `const` reference
   to the engine's transform (its third row is at +0x54 and its position row at +0x64 of the engine).
5. A local parameter record, declared without a starting value. Its fields, by offset in the record, are
   assigned by twelve statements in this order:

| Order | Record offset | Value |
| :--- | :--- | :--- |
| 1 | +0x00 | the sound player handle |
| 2 | +0x04, three floats | the transform's position row (+0x64 of the engine) |
| 3 | +0x10, three floats | the velocity copy |
| 4 | +0x1C, three floats | the transform's third row (+0x54 of the engine) |
| 5 | +0x28 | the engine's float at +0x1AC |
| 6 | +0x2C, a bool | the engine's inline "touched the water": bit 0x02 of its byte at +0x180 (the game shifts right by one and masks with 1) |
| 7 | +0x30 | −1 |
| 8 | +0x34, three floats | set through the vector's "set" member with (0.0, the boat engine's float at +0x2C, 0.0) |
| 9 | (a bool local) | the result of 0x004C6D20 on the boat engine |
| 10 | +0x40, an `int` | 1 when that local is true, else 0, written as a conditional expression |
| 11 | +0x44, a bool | that local |
| 12 | +0x45, a bool | the result of the base's 0x00636610 on `this` |

6. 0x0049D1D0 (caller cleans up) with the record by reference.

The game fills the record in a different order from the statements; that order is the compiler's.

## 3. 0x00633CC0: the constructor (two arguments, the boat object and the boat template; `ret 8`)

Exception frame with handler 0x00718F56; the state is 0 once the base is built and 1 once the boat engine is
built.

1. The initialiser list has four entries: the base, with the two arguments; the boat handle (+0x658), from
   the first argument; the template handle (+0x65C), from the second argument; the boat engine (+0x660),
   from the base's inline engine getter (the address of +0x48). Each handle is built by 0x004BF590 with the
   pointer.
2. The steering object (+0x788) is not in the list; its default constructor 0x004CB150 runs after the boat
   engine's because it is declared after it.
3. The body is one statement: the base's spawn type (+0x644) is set to 2.
4. The destructor is declared virtual and its body is empty.

## 4. What to check first when building

- §1: the two function statics share one guard word (bits 0x1 and 0x2); only the second needs the exception
  frame. The first is a float made from a square helper, the second a 64-bit mask.
- §1: `LookUpHandle` of the vehicle-object handle is called four times (steps 3, 8, 10 and 14), because the
  source reads the handle member afresh each time and keeps only references.
- §1: the dock part and the shore part each have their own ray-result record.
- §2: the null tests of the two member addresses are in the game.
