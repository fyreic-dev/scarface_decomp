# SPEC-086: `FightBettingHUD`: constructor, relink resources, scroller up and down, intro sequence

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members and the members of other classes are named as in [LAYOUT-FightBettingHUD](LAYOUT-FightBettingHUD.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x005A0160 | 1,186 | constructor |
| 2 | 0x0059FE10 | 479 | relink resources (slot 29) |
| 3 | 0x005A0630 | 282 | scroller up (interface slot 0) |
| 4 | 0x005A0750 | 273 | scroller down (interface slot 1) |
| 5 | 0x005A0C90 | 1,652 | run the intro sequence |
| 6 | 0x005A08A0 | 140 | scroller right (interface slot 3): already in SPEC-050 |

## 0. Calls used throughout

- **Evaluate a script line**: `Con::evaluate` with the text and four more arguments that are defaults: 0, 0,
  0 and −1. The caller cleans up.
- **Formatted script line**: 0x00491A70, a variable-argument function (format, values); returns the result
  text.
- **Format into the shared buffer**: 0x004C0D70 (format, values); returns the buffer.
- **Text to truth value**: `IsNonEmptyNonExcludedName` 0x004C05C0 with a text (the repository's name; here it
  turns a script result into a `bool`).
- **Find a front-end object**: `FindObjectByName` 0x00438F20 with a text; the caller cleans up. Each result
  is stored with a static cast, which leaves no code.
- **Random float**: 0x004C10F0 ().

## 1. 0x005A0160: constructor

`(const char* name, allocator)`; the callee removes 8 bytes. Exception frame with handler 0x00715AF1; the
state goes from 0 to 7 as the base and the seven meters are built.

1. `MiniHUDElement::MiniHUDElement` with (name, allocator). The scroller interface's own table (0x0074C860)
   is stored at +0x28, then the two tables of this class.
2. The bet meter and the six bar meters are built in the order of their offsets.
3. The starting values of the LAYOUT table are stored (scroller, the four text pointers +0x164 … +0x170, the
   two panels, the two flags, the intro state, the cash 0, the fighter 0, the step 50, the smallest bet 0,
   the two times 0).
4. The body, in this order:
   1. The bet amounts become 1000 and 0. The odds become 1 and 2.
   2. The cash becomes the result of 0x00431600 ().
   3. The bet step becomes 1000.
   4. On the bet meter: initialise from "Fightbetting_BetMeter"; set the value 0; set visible true; set the
      colour (255, 0, 0).
   5. On each bar meter in turn: initialise from two names; set the mode 0 (0x00703300); set the largest
      value 1.0; set the value 0. The pairs of names, in order: "BS_StrengthBarTop1" and
      "BS_StrengthBarBottom1"; "BS_ToughBarTop1" and "BS_ToughBarBottom1"; "BS_SpeedBarTop1" and
      "BS_SpeedBarBottom1"; "BS_StrengthBarTop2" and "BS_StrengthBarBottom2"; "BS_ToughBarTop2" and
      "BS_ToughBarBottom2"; "BS_SpeedBarTop2" and "BS_SpeedBarBottom2".
   6. Three local floats, each a random float, in the order strength, toughness, speed. A local magnitude is
      the square root of (strength to the power 2, plus toughness to the power 2, plus speed to the power
      2). Each power is the math library's inline "power" with an `int` 2, which reaches the compiler's
      intrinsic 0x00702A26 with the exponent as the double 2.0 at 0x0074D3B8 and narrows the result to
      float. The game works the three powers out in the order speed, toughness, strength.
   7. Each of the three is divided by the magnitude (the game takes one reciprocal and multiplies) and then
      set as the value of the first fighter's three bars, in the order strength, toughness, speed.
   8. Steps 6 and 7 again with six new locals, for the second fighter's three bars.
   9. A local, the main character (the pointer at 0x00825A78). When it is not null, its virtual slot 62
      (+0xF8) is called with (true, and a second argument 1 that is a default).
   10. 0x0049BF00 (caller cleans up) with (the result of 0x0049BE20 ("duck_games"), 500, 0, 3, and a fifth
       argument 0 that is a default).

## 2. 0x0059FE10: relink resources

`void (void)`, virtual; plain return. No exception frame; one 4-byte local.

1. The base's version, 0x005AF720.
2. Thirteen members are assigned from "find a front-end object", in this order:

   | Member | Name looked up |
   | :--- | :--- |
   | +0x160 | "Fightbetting_Title" |
   | +0x164 | "Fightbetting_CashValue" |
   | +0x168 | "Fightbetting_TopBetValue" |
   | +0x16C | "Fightbetting_BottomBetValue" |
   | +0x170 | "Fightbetting_PlaceBetLabel" |
   | +0x194 | "Fightbetting_RedSelection" |
   | +0x198 | "Fightbetting_BetSelection" |
   | +0x184 | "TopIncreaseBet" |
   | +0x188 | "TopDecreaseBet" |
   | +0x18C | "BottomIncreaseBet" |
   | +0x190 | "BottomDecreaseBet" |
   | +0x19C | "Fightbetting_TopPoly" |
   | +0x1A0 | "Fightbetting_BottomPoly" |

3. A loop with an `int` index from 0 while less than 2: the name text at the index is the object found for
   the buffer formatted from "Fightbetting_Name%i" with (index plus 1); the fighter picture at the index is
   the object found for "Fightbetting_Fighter%i" with (index plus 1).
4. The layer (+0x15C) is the object found for "FightbettingLayer". Its "set visible" is called with true.
5. The script line "FightBetting_Activate(true);" is evaluated.
6. A local `int` limit, 25000. When the script line "IsInvestmentOwned('Sports');" evaluates to true, the
   limit becomes 250000.
7. The bet meter's "set the largest value" is called with the limit converted to float.
8. A local allocator is the result of 0x0043CC30 with the text "Front-end MiniGame". The scroller (+0x158)
   is a new `GenericScroller`, made with the placement form of `new` that takes an allocator
   (`AllocateInHeap` with (0x4C, the allocator), then the constructor 0x005C45F0 when the memory is not
   null).
9. 0x005C4670 on the scroller with (true, and two more arguments, 1 and 0, that are defaults). 0x005C4700 on
   the scroller with the address of this object's scroller-interface part (+0x28).

## 3. 0x005A0630: scroller up

`void (void)`, virtual through the interface table; `this` is the interface part. Offsets below are the
LAYOUT's (whole-object) ones.

When the fighter the bet is on (+0x1B4) is 1:

1. It becomes 0.
2. The top panel's colour is set from the top-panel colour static (its red, green and blue through the
   colour's inline getters). The bottom panel's colour is set from the unselected colour static.
3. The top bet text's colour is set to (255, 255, 255) and the bottom bet text's to (192, 192, 192).
4. Positions: the side highlighter to (43, 241); the bet highlighter to (50, 240); the "place bet" text to
   (135, 345).
5. Arrow positions (0x00438600): top increase to (251, 300); top decrease to (99, 300); bottom increase to
   (251, 130); bottom decrease to (99, 130).

## 4. 0x005A0750: scroller down

The mirror image. When the fighter the bet is on is 0:

1. It becomes 1.
2. The top panel's colour is set from the unselected colour static and the bottom panel's from the
   bottom-panel colour static.
3. The top bet text's colour is set to (192, 192, 192) and the bottom bet text's to (255, 255, 255).
4. Positions: the side highlighter to (43, 81); the bet highlighter to (50, 80); the "place bet" text to
   (135, 100).
5. Arrow positions: top increase to (251, 130); top decrease to (99, 130); bottom increase to (251, 300);
   bottom decrease to (99, 300).

## 5. 0x005A0C90: run the intro sequence

`void (const flow-time record&)`, a member; the callee removes 4 bytes. Exception frame with handler
0x00715B08 for the damage record of 5.6; 0xC4 bytes of locals. "Step" is the float at +0x0C of the argument.

Set on every call, in this order: the call-out (the pointer at 0x00829E88); a local array of two character
pointers, the results of `FindObject` with ("Fighter1", 0) and with ("Fighter2", 0), stored without a cast;
the camera manager (the pointer at 0x008251A8); the NIS camera (0x00655AA0 on the manager).

Then a switch on the intro state (+0x1A8); the game uses a jump table of six entries at 0x005A12EC.

### 5.1 State 0

1. 0x004310C0 on the object 0x00430570 () returns, with (0x9B, 1, and a third argument 0 that is a default).
2. 0x004632D0 (caller cleans up) with (the pointer at +0xAC of the first fighter's +0x1AC, 1); then with the
   second fighter's and 0.
3. On the NIS camera: 0x005612D0 with (0, 0, 3, 1.0); 0x005612D0 with (1, 1, 3, 2.0); `NISCamera::Clear`.
4. The saved camera position (+0x220) takes the current game camera object's position. The saved camera
   target (+0x22C) takes that object's position plus its direction. The getter 0x0055EF80 is called three
   times in all; the game adds the direction's parts first.
5. On the NIS camera: 0x00568910 with the address of the saved position; 0x00568960 with the address of the
   saved target; `NISCamera::SelectCamera2`; 0x00569520 with (the first fighter's id (+0x10), 0, the address
   of a temporary vector (−2.0, 3.0, 2.0), 1, false); 0x005695A0 with (the same id, 0, the address of a
   temporary vector (0, 1.5, 0), 1, false); 0x00568A10 with (2.0, 3); 0x00568A40 with false;
   `NISCamera::Start`.
6. The camera manager's 0x005609C0 with (true, false, and two more arguments that are 0, defaults).
7. When the call-out is not null: 0x005D8470 on it with (1, the buffer formatted from the text at 0x0074D6BC
   — "[BLOODSPORT_REDCORNER]", a line break, a space, "%s", "[BLOODSPORT_EXCLAM]" — with the first name
   buffer (+0x1C8)).
8. The intro state becomes 1.

### 5.2 State 1 and state 3

The step is added to the elapsed fight time (+0x21C). When the result is greater than 2.0, the elapsed fight
time is set to 0 and the intro state becomes 2 (from state 1) or 4 (from state 3).

### 5.3 State 2

The step is added to the elapsed fight time. When the result is greater than 2.0:

1. When the call-out is not null: 0x005D8470 with (1, the buffer formatted from the text at 0x0074D68C —
   "[BLOODSPORT_BLUECORNER]", a line break, "%s", "[BLOODSPORT_EXCLAM]" — with the second name buffer
   (+0x1E8)).
2. The elapsed fight time is set to 0 and the intro state becomes 3.
3. On the NIS camera: `NISCamera::Extend`; 0x00569520 with (the second fighter's id, 0, the address of a
   temporary vector (2.0, 3.0, 2.0), 1, false); 0x005695A0 with (the same id, 0, the address of a temporary
   vector (0, 1.5, 0), 1, false); 0x00568A10 with (1.0, 3); `NISCamera::Start`.

### 5.4 State 4

The step is added to the elapsed fight time. When the result is greater than 2.0:

1. `NISCamera::Extend`.
2. Three local floats x, y and z: each is the C run-time `atoi` (the import slot 0x0072F1F0) of the formatted
   script line whose format text is at 0x0074D664 (a call of the script function FightBetting_GetCorner with the word red in quotes and "%i") with 0, 1 and 2, converted to float. A local vector,
   the red corner, is built from them.
3. The same three locals are assigned again from the format text at 0x0074D63C (the same with the word
   blue) with 0, 1 and 2.
   A local vector, the blue corner, is built from them.
4. A local vector, the camera target, is (blue corner plus red corner) divided by 2, plus (0, 0.6, 0). The
   game adds component by component into a temporary, calls the vector-divided-by-float 0x004496F0 with 2.0,
   and then adds 0.6 (0x00747680) to the y only.
5. A local vector, the camera position, is the camera target plus (4.0, 1.7, 6.0).
6. On the NIS camera: 0x00568910 with the address of the camera position; 0x00568960 with the address of the
   camera target; 0x00568A10 with (1.0, 3); `NISCamera::Start`.
7. When the call-out is not null: 0x005D8470 with (1, "[BLOODSPORT_FIGHT]").
8. The elapsed fight time is set to 0.
9. A global sound is played: 0x004A45C0 (caller cleans up) with (the address of a temporary name built by
   0x0043FEE0 from "cockfight_ambience", the layer name that 0x004182B0 builds in a second temporary from
   ("start", and four more arguments 0, 0, 0 and 1 that are defaults)).
10. The script line "FightBetting_StartFighting();" is evaluated.
11. The intro state becomes 5.

### 5.5 State 5

1. The step is added to the elapsed fight time.
2. A local array of two floats, 20.0 and 60.0, written to the stack each time.
3. When the elapsed fight time is greater than or equal to the entry for the fight type (+0x1AC):
   1. A local damage record, built by 0x005745C0 with one argument 0 (a default). Its byte at +0x30 is set
      to true. The exception state is 0 while it lives.
   2. 0x00578DB0 is called, with the address of the record, on the fighter whose index is the random integer
      that 0x004012D0 returns for (0, 1) on the generator whose pointer is at 0x00831660.
   3. A loop with an index from 0 while less than 2: `CharacterObject::SetDamageableByMainCharacter` with
      false on the fighter at the index.
   4. The elapsed fight time is set to 0.
   5. The damage record's destructor, 0x00402380.

## 6. 0x005A08A0: scroller right

[SPEC-050](SPEC-050-hud-menu-items-meters-and-small-hud-members.md) already describes this function from the
game. What the material adds about its shape: a local `int` limit starts at 25000 and becomes 250000 on the
same script test as §2 step 6; the bet for the chosen fighter goes up by the bet step when it is less than
or equal to (limit minus step) and less than the cash; then the bet for the other fighter — the index
(chosen plus 1) modulo 2 — is set to 0; then the class's private "set the text elements" member is called.
The same "set the text elements" call ends the "left" function.

## 7. What to check first when building

- §3 and §4 are entered with `this` pointing at the interface part; the compiler adjusts every offset by
  0x28.
- §1 step 6: the powers are evaluated in the reverse of the order they are written, and each goes through
  the power intrinsic with a double exponent.
- The three colour statics are objects with storage (LAYOUT §4); their bytes are read from memory.
- §5.5: the two-entry float array is a plain local array, not a static.
