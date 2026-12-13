# LAYOUT: `GenericSpawnObject`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

## 1. Where the member table is

The class's members (+0x78 … +0x1F3), its base and the inline members of its array and bit-field types are
already written down in [SPEC-024, Part D, sections D.1 and D.2](SPEC-024-game-objects-round-3.md). The
starting values are in [SPEC-030, D.1](SPEC-030-car-danger-tasks-and-vehicle-spawner.md), the six-argument
constructor. This page does not repeat them. Total size 0x1F4.

Bases, outermost last: `GenericSpawnObject` → `SpawnObject` → `GameObject` → `GameSetObject` →
`ScriptObject` → `ConsoleObject`. Virtual table 0x0075C1C4, 57 slots.

`SpawnObject` members the open functions read: +0x64 the position (from `GameObject`); +0x74 a signed 16-bit
spawn speed in km/h; +0x77 bit 0 "enabled" and bit 4 "flagged for deletion".

## 2. Virtual slots

Slots 0 … 36 other than those listed are inherited unchanged.

| Slot | Table offset | Address | What it does |
| :--- | :--- | :--- | :--- |
| 0 | +0x00 | 0x005FBAA0 | returns the class's script class record |
| 1 | +0x04 | 0x005FC6C0 | deleting destructor |
| 4 | +0x10 | 0x005FACA0 | apply changes (one `bool`): adds the passengers' character templates, then the base's |
| 13 | +0x34 | 0x005FA010 | initialise: turns the two name keys at +0xD0 and +0xD8 into pointers |
| 37 | +0x94 | 0x005FB6E0 | release resources |
| 38 | +0x98 | 0x005FBF50 | update (address of a centre vector) — **open**, SPEC-082 §5 |
| 39 | +0x9C | 0x005FA080 | cull distance (SPEC-024 D.5) |
| 40, 41 | +0xA0, +0xA4 | 0x005FA0E0, 0x005FA190 | an object was culled; an object was killed |
| 42 | +0xA8 | 0x005FA260 | is loading — **open**, SPEC-082 §1 |
| 44 | +0xB0 | 0x00604480 | `SpawnObject`'s "is allowed to spawn" |
| 45 | +0xB4 | 0x005F9D80 | spawn usage (an `int` of flag bits) |
| 49 | +0xC4 | 0x00438400 | update extras (address of the centre); empty here |
| 50 | +0xC8 | 0x005FAAF0 | find a valid spawn position — **open**, SPEC-082 §6 |
| 51 | +0xCC | 0x005A4810 | should spawn now; returns true here |
| 52 | +0xD0 | 0x005A4810 | should load now; returns true here |
| 53, 54 | +0xD4, +0xD8 | 0x0064F920 | culled extras, killed extras; empty here |
| 55 | +0xDC | 0x005FAD40 | spawn — **open**, SPEC-082 §4 |
| 56 | +0xE0 | 0x00438400 | spawn extras (the spawned object); empty here |

The repository's class tags on several of these addresses come from other classes that share the same code
(empty functions and "return true"); the slot meanings above are this class's.

## 3. Non-virtual members used by the open functions

| Address | Arguments | Returns |
| :--- | :--- | :--- |
| 0x005FB120 | address of the centre, `bool` currently acquired, `bool` force dump (default false) | `bool` acquired — **open**, SPEC-082 §2 |
| 0x005FA460 | address of the centre | `bool`: the load policy says resources are needed |
| 0x005FB700 | address of a position to fill, address of a direction to fill | `bool` — **open**, SPEC-082 §3 |
| 0x005FA8A0 | `bool` choose the least used (default true) | index of a loaded character template, or −1 |
| 0x005FA9B0 | `bool` choose the least used (default true) | index of a loaded vehicle template, or −1 |
| 0x005F9DD0 | none | total number to spawn, after the multipliers |
| 0x005F9E80 | none | co-existing count, after the multiplier |

## 4. Other records

**The spawn-data record** (0x1C bytes, constructor 0x00604320; see LAYOUT-CopSpawnObject): +0x00 name,
+0x04 script class, +0x08 class, +0x0C template name, +0x10 weapon name, +0x14 team, +0x18 idle behaviour
(one byte), +0x19 combat behaviour (one byte).

**The load object** (`CVLoadObject`): +0x04 its name (inline getter); +0x16 the "still loading" bits (low
seven); +0x1F a byte whose high four bits are the spawn type (0 character). 0x005F7980 adds a spawn usage
(one `int` of flag bits) and 0x005F76A0 removes one.

**Statics of the class**: the unique-suffix counter, unsigned, at 0x007DB4AC, starting at 1; the pointer to
the text "none" at 0x007DB4B0. The two default distances (70.0 and 50.0) are constants folded into the
constructor.
