# LAYOUT: `CopSpawnObject`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13.
**Outside material read:** the game-object layer C++ source of this game, in the copy on the contributor's own
computer; this page used the cop spawner's header and source file. Every offset, value and slot below was
read from the game, not from the material.
**Checked against:** the PC 1.00.2 game's own code, disassembled from the contributor's `Scarface.exe` 1.00.2
and the accepted protection-removed copy put together as `portal/tools/pc_reference.py` does.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration. SPEC-024 Part D (D.1, D.11 to D.15) already
describes part of the layout and five functions; this page repeats its table so that the whole class is in
one place, and adds the members after +0x124, which that page left out. The open functions are in SPEC-078.
Class names are the game's run-time type names; text in quotation marks is stored in the game; functions are
named by address; members by offset.

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **Base:** `SpawnObject` (constructor 0x00604520, taking a name and an allocator), single inheritance at
  offset 0. The base's members end at +0x78.
* **Size:** 0x40C bytes. The last member is the 4-byte timer at +0x408.
* **Virtual table:** 0x0075B884. Run-time type descriptor name `.?AVCopSpawnObject@@`.
* **Constructor:** 0x005F40C0 (SPEC-078 §1). It has no exception frame of its own.
* **Class constants** (they size the arrays and bound the loops): three cop templates, two SWAT templates,
  two DEA templates, two DEA vans at once, ten visibility levels, five heat levels, eight reputation levels.
  They are compile-time integer constants of the class, so every loop bound in the game is a literal.

## 2. Members (declaration order; offsets and starting values from the constructor)

| Offset | Type | Purpose | Starting value |
| :--- | :--- | :--- | :--- |
| +0x78 | `bool` | the template records have been found | false |
| +0x7C | 3 pointers to `CVLoadObject` | cop templates | null (set in the body) |
| +0x88 | 3 `bool` | cop templates acquired | false (set in the body) |
| +0x8C, +0x90 | pointer, `bool` | patrol car template, acquired | null, false |
| +0x94, +0x98 | pointer, `bool` | SWAT van template, acquired | null, false |
| +0x9C, +0xA0 | pointer, `bool` | DEA van template, acquired | null, false |
| +0xA4, +0xAC | 2 pointers, 2 `bool` | SWAT templates, acquired | null, false (body) |
| +0xB0, +0xB8 | 2 pointers, 2 `bool` | DEA templates, acquired | null, false (body) |
| +0xBC, +0xC0 | pointer, `bool` | helicopter template, acquired | null, false |
| +0xC4 | 2 pointers | the DEA vans that are out now | null (body) |
| +0xCC, +0xD0 | `int`, `int` | cop templates loaded, cop templates acquired | 0 |
| +0xD4, +0xD8 | `int`, `int` | SWAT templates loaded, acquired | 0 |
| +0xDC, +0xE0 | `int`, `int` | DEA templates loaded, acquired | 0 |
| +0xE4 | `int` | cops out now | 0 |
| +0xE8 | `int` | patrol cars out now | 0 |
| +0xEC | `int` | SWAT vans out now | 0 |
| +0xF0 | `int` | DEA vans out now | 0 |
| +0xF4 | `int` | helicopters out now | 0 |
| +0xF8 | `int` | SWAT out now | 0 |
| +0xFC | `int` | DEA out now | 0 |
| +0x100 | `int` | cops waiting to spawn | 0 |
| +0x104 | `int` | vehicles waiting to spawn | 0 |
| +0x108 | `int` | SWAT waiting to spawn | 0 |
| +0x10C | `int` | cops waiting on a table timer | 0 |
| +0x110 | `int` | vehicles waiting on a table timer | 0 |
| +0x114 | `unsigned int` | DEA timer | 0xFFFFFFFF ("not running") |
| +0x118 | float | seconds before the DEA spawn | −1.0f |
| +0x11C | `bool` | a DEA van is wanted | false |
| +0x120 | `unsigned int` | helicopter timer | 0xFFFFFFFF |
| +0x124 | `bool` | a helicopter is wanted | false |
| +0x128 | `int` | last frame's visibility points | 0 |
| +0x12C | `int` | last frame's visibility level | 0 |
| +0x130 | `int` | last frame's heat level | 0 |
| +0x134 | `bool` | visibility was at its maximum (red) last frame | false |
| +0x138 | `int` | the heat level when red was reached | 0 |
| +0x13C | one-bit `bool` bit-field, bit 0 | a roadblock is allowed | false (the game clears the bit with an "and") |
| +0x140 | `int` | the roadblock type that is waiting (0, 1 or 2), or −1 for none | −1 |
| +0x144 | `unsigned int` | roadblock timer | 0xFFFFFFFF |
| +0x148 | float | seconds before a roadblock | −1.0f |
| +0x14C | pointer to `StatePropObject` | the spike-belt prop | null |
| +0x150 | two one-bit `bool` bit-fields: bit 0 traffic has been disabled, bit 1 dealers were enabled | | both false (one "and" with 0xFC) |
| +0x154 | 10 `int` | the visibility level thresholds | zeroed, then set in the body |
| +0x17C | 5 `int` | the heat level thresholds | zeroed, then set |
| +0x190 | 8 `int` | extra vehicles by reputation level | zeroed, then set to 0 |
| +0x1B0 | 10 × 5 records of 12 bytes | the visibility-by-heat spawn table (see below) | zeroed, then set |
| +0x408 | `unsigned int` | the "heat is at its maximum" timer | 0xFFFFFFFF |

**The bit-fields are in three separate storage units.** The one at +0x13C stands alone because an `int`
follows it; the two at +0x150 are declared together later, after the spike-belt pointer. That is why the
game touches +0x13C and +0x150 as separate bytes.

**One table record** (12 bytes, 4-byte alignment): +0 `unsigned int` timer; +4 `unsigned short` seconds until
spawn; +6 `unsigned char` extra seconds; +7 `unsigned char` cops on foot; +8 `unsigned char` vehicles; three
bytes of padding. The record for visibility level v and heat level h is at +0x1B0 + (v × 5 + h) × 12. The game
often reaches a record of the last visibility row from a heat level as "(heat + 0x51) × 12" from `this`, which
is the same place.

**The initialiser list** names every scalar member in the table above in declaration order with these two
exceptions, which change nothing in the code: the helicopter count (+0xF4) is listed after the DEA count
(+0xFC), and the arrays are not in the list at all (the body fills them).

## 3. Virtual table slots this class fills (0x0075B884)

Slots 2, 3 and 5 to 36 hold the same addresses as `SpawnObject`'s table (0x0075CE24). Slots 0, 1 and 4
are this class's own, all matched: 0x005F48C0 (repository name `CopSpawnObject::GetClassRep`), 0x005F6220 (the
scalar deleting destructor) and 0x005F3680. From slot 37:

| Slot | Offset | Address | What it does | State |
| ---: | :--- | :--- | :--- | :--- |
| 37 | +0x94 | 0x005F48D0 | release the resources | matched |
| 38 | +0x98 | 0x005F6240 | update, given a centre position | open: SPEC-078 §9 |
| 39 | +0x9C | 0x005F5FA0 | the cull distance for a spawned object | matched |
| 40 | +0xA0 | 0x005F3C10 | an object was culled | matched (SPEC-024 D.12) |
| 41 | +0xA4 | 0x005F3D70 | an object was killed | matched (SPEC-024 D.13) |
| 42 | +0xA8 | 0x005F6020 | is loading | matched (SPEC-024 D.14) |
| 43 | +0xAC | 0x00652590 | the same address as the base's slot 43 | matched |
| 44 | +0xB0 | 0x00604480 | the same address as the base's slot 44 | matched |
| 45 | +0xB4 | 0x00680D40 | this class's own | matched |

## 4. Other records and helpers the functions use

* **The spawn-data record** (0x1C bytes; constructor 0x00604320, which zeroes the six words and sets the two
  bytes at +0x18 and +0x19 to 3 and 1; no destructor): +0x00 the name, +0x04 the script class, +0x08 the
  weapon, +0x0C the template name, +0x14 the team; these five are plain `const char*`. The word at +0x10 is not
  written by this class.
* **A `CVLoadObject`**: its name is the pointer at +0x04 (inline getter). "Is loaded" is inline: true when the
  low seven bits of the byte at +0x16 are all zero. Out of line: 0x005F7980 "add a spawn usage" and
  0x005F76A0 "remove a spawn usage" (each takes the usage value; this class always passes 0x20), and
  0x005F74F0 "number of uses" (returns an `int`).
* **The three private "pick a loaded template at random" members** (all matched): 0x005F3AF0 for cops,
  0x005F3B50 for SWAT, 0x005F3BB0 for DEA. Each returns an index, or −1 when none is loaded.
* **0x005F4080** (matched): the cop difficulty, 0 easy, 1 medium, 2 hard.
* **The "is loading" members.** Three hold a loop (cops, SWAT, DEA) and three are a single test (patrol
  car, DEA van, helicopter); the seventh, for a roadblock, is in SPEC-078 §9. Where the game expands a loop one in place, it shows as:
  a flag starts false; for each template that is acquired, the flag becomes "not loaded" and the loop is left
  as soon as the flag is true; the flag is tested once more after the loop. The single-test ones show as:
  when the acquired flag is set, the answer is "not loaded", otherwise false.
* **The four "acquire or release one template" members** (patrol car, SWAT van, DEA van, helicopter; none of
  them has an address of its own in the game, each use is expanded). With a true argument: when the template
  is not yet acquired, add a spawn usage and set the flag. With a false argument: when it is acquired, and it
  is either not loaded or has no uses, remove the spawn usage and clear the flag. The source writes this as
  an if with an else-if, the else-if testing "not the argument, and acquired", and the release test nested
  inside it.
* **The random number helpers.** The math library's "random unsigned in a range" is sometimes a call
  (0x00401330, taking the low and the high end) and sometimes expanded in place. Expanded, it advances the two
  32-bit words of the generator state that the global pointer 0x00831660 points at: the first becomes 36969
  times its low 16 bits plus its high 16 bits, the second 18000 times its low 16 bits plus its high 16 bits;
  the value is the first shifted left 16 plus the low 16 bits of the second; the result is that value's
  unsigned remainder by (high − low + 1), plus the low end. When the divisor is 2 the remainder is an "and"
  with 1 of the second word alone. The inline "random float" masks the same value to its low 23 bits, sets the
  bits of 1.0f (0x3F800000), reads the result as a float and subtracts 1.0f.
