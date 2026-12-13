# SPEC-079: `ActiveVehicleObject`: the destructor and the update before the physics step, as the source shapes them

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13.
**Outside material read:** the game-object layer C++ source of this game, in the copy on the contributor's own
computer: the vehicle object's header and source file, which also hold this class.
**Checked against:** the PC 1.00.2 game, disassembled from the contributor's `Scarface.exe` 1.00.2 and the
accepted protection-removed copy built as `portal/tools/pc_reference.py` does. Every statement was read from
the game's instructions.
**Scratch compiles:** none.
**Read first:** LAYOUT-ActiveVehicleObject (members and slots) and SPEC-032 A.7, which already says what the
update does. This page adds how the source is shaped, which the earlier pages left out. Members by offset,
functions by address; written in sentences.

---------------------------------------------------------------------------------------------------

## 0. Coverage of the thirteen open functions on the to-do list

| Address | Bytes | Whose it is | Here |
| :--- | ---: | :--- | :--- |
| 0x00638AB0 | 252 | this class's destructor | §1 |
| 0x0063A650 | 679 | this class's virtual slot 1 | §2 |
| 0x004D4340, 0x004D4BE0, 0x004D52A0, 0x004D5D60, 0x004D3100, 0x004D61F0, 0x004D33F0, 0x004D3370, 0x004DD310, 0x004D3F90 | | the engine vehicle embedded at +0x48 and its helpers | **the material does not cover them**: it holds the game-object layer only, not the engine's vehicle code |
| 0x00427030 | 69 | a member of the world-collision record | **the material does not cover it** |

So two of the thirteen can be described from the material. LAYOUT-ActiveVehicleObject §5 already says that
the 0x004D…… addresses are the engine's.

## 1. 0x00638AB0: the destructor

It is virtual and its body has six parts. The exception frame (handler 0x007191E6) is the compiler's, for the
two members that have destructors: the behaviour collection at +0x30 and the engine at +0x48. The state is 1
through the body, 0 while the engine is destroyed and −1 while the collection is destroyed.

1. The body starts with a call of the class's own "stop the fire" member, 0x00637420. It is called, not
   expanded.
2. A for loop with an `int` counter runs over the six seats. Each turn declares a character pointer and sets
   it from the "character with a role" getter, through a C-style cast. That getter is expanded: it is
   `LookUpHandle` (0x00443A00) of the seat's handle (+0x624 onwards, four bytes each). The game walks a
   pointer over the handles and counts down from six.
3. Inside the loop, when the pointer is not null, there is an if with an else. The test is the character's
   inline "is the main character", which the game shows as two tests: the global pointer 0x00825A78 is not
   null, and the character equals it. When it holds, 0x00583A20 is called on the object embedded at character
   +0x2E8 with a null pointer, false and true (the game pushes 1, 0, 0), and then 0x00572240 is called on the
   character. Otherwise 0x00444DE0 (`ScriptObject::Delete`) is called on the character.
4. Next comes the class's inline "is driven by the player": the engine exists (+0x44) and the engine's byte at
   +0x602 is set. When it holds, 0x0063BC20, a `__cdecl` function of one pointer argument, is called with
   null.
5. When the locomotion pointer (+0x10) is not null it is deleted with a plain `delete` expression. The game
   calls its first virtual slot with 1.
6. When the sound player handle (+0x18) is not zero, 0x0049AEC0 (`__cdecl`, one argument) is called with it
   and the member is set to zero.
7. The body ends with a call of the class's "destroy the engine" member, 0x00636E00, which is also called
   and not expanded.

## 2. 0x0063A650: the update before the physics step (virtual slot 1; one argument, a `const` reference to the frame time)

No exception frame; eight bytes of locals. SPEC-032 A.7 lists what happens; these are the source-shape facts,
in the order of the function.

1. **Early return.** The function begins with "when the engine does not exist, return". Everything else is
   at the top level of the function, not nested in an if.
2. **The counter.** When the reset-motion counter (+0x654) is above zero it is decremented first, and then
   the engine's "reset motion" (0x004D15F0) and the rigid body's "reset movement" (0x006C8030) are called. The
   rigid body is read through the engine's inline getter (this +0x70).
3. **The ocean.** A member of this class with no arguments is expanded here. It tests the global script-object
   pointer at 0x0082FF08 for an object and, when there is one, copies that object's pointer at +0xB0 into the
   engine's member at this +0x5B0. The pointer is converted twice (0x004BF5D0 is called once for the test
   and once for the use).
4. **Two flags.** Two `bool` locals are declared together, both false: "the aim changed" and "the aim was
   updated". Only the first has a stack byte; the second exists only as the paths the code takes.
5. **The drivable block.** An if on the "can be driven" byte (+0x63C). Inside it, an if with an else-if:
   * The if tests the engine's inline "is driven by the player" (the byte at this +0x602). Inside it, when
     the player-intention pointer (+0x40) is not null: its first virtual slot is called with the frame time;
     "the aim changed" is set from its inline getter (the byte at +0x08 of that object); "the aim was updated"
     becomes true.
   * The else-if calls this class's "is input control active" member with its default argument of null. That
     member is expanded: it is false when the engine does not exist, otherwise the engine's 0x004D2190 with
     the argument. Inside the else-if are four statements: a call that the game shows as 0x005E1BB0 with the
     argument 11; "the aim changed" is set from 0x00639DC0 with the frame time; "the aim was updated" becomes
     true; and a second call of 0x005E1BB0 with no argument. 0x005E1BB0 is an empty function shared by many
     empty functions; both calls are `__cdecl` statics of a profiling helper.
6. **Reset.** After the drivable block, when "the aim was updated" is false, this object's virtual slot 10
   (+0x28) is called. The game reaches that call from three places: not drivable, player-driven with no
   intention, and input control not active.
7. **The engine's AI state.** An if on the vehicle pointer. The vehicle is a script-object pointer member at
   +0x08, so every use is a `LookUpHandle` call; the game makes three of them for the vehicle in this part. Inside: when the
   character with role 0 (the same expanded getter as in §1) is null, the engine's 0x004D08B0 is called with
   3; else, when the vehicle's AI pointer (vehicle +0xCC, read directly as a member) is not null, the same
   function is called with the result of that AI's virtual slot 36 (+0x90). The game shares the one call
   instruction between the two arms.
8. A local pointer is set from an inline getter of the engine and never used. It leaves no code.
9. **Rest detection.** A `bool` local "allow rest", true. Then an if with an else. The if tests the
   cut-scene locomotion pointer (+0x1C), written as "null is not equal to the member", and calls its first
   virtual slot with no arguments. The else holds an if on the locomotion pointer (+0x10); inside it, when
   "the aim changed" is true, "allow rest" becomes false and the engine's 0x004D16F0 is called; then the
   locomotion's second virtual slot (+0x04) is called with the frame time.
10. A local rigid-body pointer is read from the engine. When it is not null its inline "enable rest
    detection" setter is called with "allow rest". The setter writes bit 2 of the rigid body's first byte
    through a one-bit bit-field assignment; the game shifts the flag left twice and merges it with an
    exclusive-or, an "and" with 4 and a second exclusive-or.
11. This object's virtual slot 17 (+0x44) is called. The engine's 0x004D4340 is called with the frame time.
    A `const` matrix reference is bound to the engine's transform (this +0x7C) and 0x00441F60 is called on
    the vehicle with it. The vehicle is not tested for null here.
12. **The plug-in props.** A second local rigid-body pointer is read from the engine, and two `const` vector
    references are bound to its linear velocity (+0x4C) and its angular velocity (+0x58) **before** the pointer
    is tested. Then an if on the pointer. Inside it an `int` counter is declared on a line of its own, and a
    for loop of four with a pre-increment visits the plug-in prop members (+0x20 onwards, four handles): a
    local prop pointer is set from the member (a `LookUpHandle` call); when it is not null a second local is
    set from the prop's engine object (prop +0xC8); when that is not null, 0x004AD500 is called on it with
    the two references and true.
13. When the locomotion pointer is not null, its third virtual slot (+0x08) is called with the frame time.
    Then 0x004D03F0 is called on the behaviour collection (+0x30) with the frame time.
14. An if with an else-if: when the cut-scene locomotion is not null, its second virtual slot (+0x04) is
    called with no arguments; else when the locomotion is not null, its eighth virtual slot (+0x1C) is called
    with the frame time. Then the engine's 0x004D3530 is called with the frame time.
15. **The health meter.** When the "meter is shown" byte (+0x64C) is set and this object is not driven by the
    player (the inline of §1 step 4, negated): a local pointer is set from the engine's 0x004D0B10; when it
    is not null a block declares a vector copy of the fourth row of the engine's transform, a function-scope
    `const` static float 0.3f, and adds to the vector's y. None of that block is used afterwards, so the game
    keeps only the call of 0x004D0B10.
16. **The stopped timer.** An if with an else. When the squared length of the linear velocity (the reference
    of step 12, expanded in place) is less than the inline square of 1.0f, the frame time's step (+0x0C) is
    added to the stopped timer (+0x620); otherwise the timer is set to zero. The game loads the step first and
    adds the timer to it.
