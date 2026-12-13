# SPEC-139: pad vibration, impact decals, the plane drop, two field lists, vehicle script and fire helpers, the address manager and the meta-game: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the template, trigger, vehicle and
world-gameplay sources and headers). Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.
Where the game and the material part ways, the page says what the game does.

Related pages: [SPEC-116](SPEC-116-spawn-objects-address-manager-trigger-objects-and-spawn-mixer-loaders.md)
(the address manager's layout and constructor, section 8 there).

## The list

Verdict: S = the material has this function; N = not in the material; R = already on another page.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x0061A1B0 | 527 | `VibeTemplate` (static) | start the vehicle pad vibration and camera shake | S |
| 2 | 0x0061A3C0 | 208 | `VibeTemplate` (static) | start a named pad vibration | S |
| 3 | 0x0061A6F0 | 180 | `WeaponDecalTemplate` | put an impact decal down | S |
| 4 | 0x0061A7B0 | 831 | `WeaponDecalTemplate` | start an impact particle effect | S |
| 5 | 0x0061BB20 | 342 | the vehicle drop-object properties class | per-frame plane drop check | S |
| 6 | 0x0061FAD0 | 849 | `HelicopterPhysicsTemplate` | field list (28 fields) | S |
| 7 | 0x006200B0 | 699 | `VehicleShaderProperties` | field list (25 fields) | S |
| 8 | 0x00631EB0 | 159 | `TriggerVolumeObject` | get the box (static default) | S |
| 9 | 0x00634E20 | 161 | script command | set a wheel destroyed | S |
| 10 | 0x00635580 | 343 | script command | attach an object to a vehicle | S |
| 11 | 0x00637390 | 137 | `ActiveVehicleObject` | call a script on the riders | S |
| 12 | 0x00638FF0 | 80 | `ActiveVehicleObject` | reset health | S |
| 13 | 0x00639120 | 460 | `ActiveVehicleObject` | zero-health script step | S |
| 14 | 0x00639610 | 443 | `ActiveVehicleObject` | start the vehicle fire | S |
| 15 | 0x0063D140 | 165 | the packed address record | read back the position | S |
| 16 | 0x0063D250 | 191 | `AddressManager` | direction from an address | S |
| 17 | 0x0063D3A0 | 345 | the packed address record | store a position | S |
| 18 | 0x0063E5B0 | 139 | the packed address record | constructor from position and rotation | S |
| 19 | 0x0063E6E0 | 217 | `AddressManager` | get an address for a request | S |
| 20 | 0x0063E950 | 113 | `AddressManager` | the singleton accessor (inline in a header) | S |
| 21 | 0x0063EAF0 | 104 | `AddressObject` | add a position from a text line | S |
| 22 | 0x0063EBE0 | 101 | `MetaGameManager` (static) | split a mission tag | S |
| 23 | 0x0063ECD0 | 66 | `MetaGameManager` (static) | mission failed | S |
| 23 | 0x0063ED20 | 66 | `MetaGameManager` (static) | mission done | S |
| 24 | 0x0063F810 | 92 | `MetaGameManager` (static) | add a visibility sphere | S |
| 25 | 0x0063F870 | 338 | `MetaGameManager` (static) | play the cop radio sound for a trigger | S |
| 26 | 0x0063D6B0 | 1436 | `AddressManager` | one of the location searches (called from §19's helper) | S, not yet written |
| 26 | 0x0063DC50 | 1438 | `AddressManager` | the other location search | S, not yet written |
| 26 | 0x0063E1F0 | 947 | `AddressManager` | the random location search | S, not yet written |
| 26 | 0x0063F4E0 | 363 | `MetaGameManager` | the meta-game data constructor | S, not yet written |
| 26 | 0x0063FB80 | 372 | `MetaGameManager` | a cop-response helper (callers 0x006400A7, 0x00641674) | S, not yet written |
| 26 | 0x0063FD00 | 840 | `MetaGameManager` | a heat-level helper (called from 0x006408BA) | S, not yet written |
| 26 | 0x006400C0 | 926 | `MetaGameManager` | cop heat HUD and investment check ("IsInvestmentOwned", "[HUD_COPHEAT] %c%d") | S, not yet written |
| 26 | 0x00640850 | 322 | `MetaGameManager` | a per-update helper (called from 0x0064174B) | S, not yet written |

None were N or R. Owners: `VibeTemplate` 2, `WeaponDecalTemplate` 2, vehicle drop-object properties 1,
`HelicopterPhysicsTemplate` 1, `VehicleShaderProperties` 1, `TriggerVolumeObject` 1, script commands 2,
`ActiveVehicleObject` 4, the packed address record 3, `AddressManager` 6, `AddressObject` 1,
`MetaGameManager` 10.

## Layout used

- `VibeTemplate`: +0x24 priority (signed int), +0x28 first phase time, +0x2C first phase large motor,
  +0x30 first phase small motor, +0x34 second phase time, +0x38 second phase large motor, +0x3C second
  phase small motor, +0x40 loop flag (byte).
- The vibration sample handed to the pad (0x18 bytes, local): +0 first time, +4 second time, +8 and +0xC
  the two small-motor values, +0x10 and +0x14 the two large-motor values.
- `WeaponDecalTemplate`: nine surface records of 0x28 bytes from +0x24. In each record: two shader names,
  then size 1 (+0x08 in the record), size 2 (+0x0C), handle 1 (+0x10), handle 2 (+0x14), particle name
  (+0x18), particle size low (+0x1C), particle size high (+0x20), particle handle (+0x24).
  So for surface i: size 1 at this+0x2C+i×0x28 and so on.
- `ActiveVehicleObject`: +0xC template, +0x44 created flag, +0x48 the physics engine, +0x602 a byte the
  game uses as player is driving, +0x624 six rider handles, +0x644 the vehicle itself as a spawner
  argument, +0x648 the fire handle.
- `AddressManager`: as in SPEC-116 section 8. The packed address record is three dwords: dword 0 holds
  X in bits 0–18 (bit 18 is the sign) and Y in bits 19–28; dword 1 holds Z in bits 0–18, rotation X in bits
  19–23, rotation Y in bits 24–28; dword 2 holds rotation Z in bits 0–4 and the used flag in bit 5.
- `MetaGameManager` state lives in statics around 0x0082F288–0x0082F4CD; the bit flags the game uses are
  named in each section.

## 1. 0x0061A1B0: start the vehicle vibration (static, one argument, caller cleans)

The argument is a pointer to a vibration sample.

1. Call the is the pad vibrating test (0x0042CBA0). If it says no, set the current-vibe script pointer
   (static at 0x0082D294) to null with the pointer assignment helper 0x004BF5B0 (argument 0).
2. Look up the vehicle vibe template by name ("VibeTemplateVehicle") with 0x0061A100 (caller cleans) and
   store the result in the vehicle-vibe static at 0x0082D284.
3. If the sample pointer is null, or that template is null, return false.
4. Decide whether to vibrate: look up the current vibe's handle. It is allowed when that is null, when it
   equals the vehicle template, or when the current vibe's priority (+0x24, signed) is greater than the
   vehicle template's. Otherwise return false (the compare is greater, so equal priority says no).
5. Assign the vehicle template as the current vibe, then call the pad start 0x0042CB10 with (sample, 0);
   the caller cleans.
6. Keep the camera-shake settings static (0x0082D288) and the camera manager instance (0x008251A8) in
   registers. Shake is turned off when the settings exist and their first byte is set.
7. If the camera manager exists and shake is not turned off:
   - Duration: the sample's two times added (+4 then +0), loaded as an int, times 0.001 (0x0073CB48).
   - Strength: the real max helper 0x004029F0 is called with addresses three times: max of the two
     large-motor values (+0x10, +0x14), max of the two small-motor values (+0x08, +0x0C), then the max of
     those two temporaries.
   - Low end: the settings' second float (+4) when the settings exist, else 0.5. The game keeps three
     float locals: 0.899 (0x3F6624DD), 1.0 and 0.0. The real min helper 0x004029D0 is called with the
     low end and 0.899.
   - Scale: 1.0 (0x00763FFC) divided by (0.9 at 0x0075F8FC minus that min). Fraction: (strength minus
     min) times the scale, then clamped by the real call 0x00402990 with three addresses (value, 0.0, 1.0).
   - If the fraction is not greater than 0.0, skip the shake.
   - First shake: amount = fraction × −0.12 (0x0075F8F8) minus (1 − fraction) × 0.05 (0x0073C524). Call
     0x0055EFE0 on the camera manager (thiscall) with (1, duration, 3.0, amount, 0); the last 0 is a
     default argument that is really pushed.
   - Second shake: amount = fraction × 1.75 (0x0073EEC4) plus (1 − fraction) (the times-one is folded).
     Same call with (3, duration, 2.5, amount, 0).
8. Return true.

## 2. 0x0061A3C0: start a named vibration (static, one argument, caller cleans)

1. Read the vibe group static (pointer at 0x0082D28C, handle at 0x0082D290) through 0x004BF5D0. If it is
   null, or the name is null, return false. The result byte starts false.
2. Run the same vibrating? test and reset as §1 step 1.
3. Find the named template in the group. If found: when there is a current vibe whose priority is not
   greater than the new one, skip. Otherwise assign it as current, fill a 0x18-byte local sample (first
   time from +0x28, second time from +0x34, small values from +0x30 and +0x3C, large values from +0x2C and
   +0x38), push the loop byte (+0x40) and the sample's address and call 0x0042CB10; the result becomes true.
4. Return the result byte.

## 3. 0x0061A6F0: put an impact decal down (thiscall, four arguments, callee cleans 0x10)

Arguments: surface index, triangle, position (by reference), up direction (by reference).

1. Return if the surface is below 0 or above 8 (signed tests).
2. Find the record for the surface. If both handles are set, pick one at random with 0x00401330(1, 2)
   (caller cleans). The last argument of the decal call (1) is pushed before the branch.
3. On 1, or when only handle 1 is set, use handle 1 and size 1; otherwise handle 2 and size 2. The
   branches share one call site: 0x00462830(handle, triangle, position, up, size, 1), caller cleans 0x18.

## 4. 0x0061A7B0: start an impact particle effect (thiscall, callee cleans 0x18)

Arguments: surface index, position (reference), impact direction (a vector by value), normal (reference).
Returns whether an effect should be spawned.

1. Statics: the last position (0x0082D29C, three floats) is made once under guard bit 1 of 0x0082D2A8
   and starts at the largest float in each part. The last time (0x0082D298) is plain. The largest time step
   (300) is read from data at 0x007DFD18.
2. Read the clock (0x006DC040). If the time since the last one, compared unsigned, is greater than the
   largest step, spawn is true.
3. Otherwise the arguments for the random range (0 and 1.0) are pushed first, then the squared distance to
   the last position is formed in place, adding the x, z and y terms in that order. If it is under 0.04
   (0x0075FA20), spawn is random above 0.7 (0x0072FA0C); else random above 0.3 (0x0073050C). The random
   value comes from 0x0042B070, thiscall on the generator at 0x00831660.
4. Store x, y, the time, then z. The spawn flag is kept in the surface argument's slot; the record pointer
   reuses the position argument's slot after it is read.
5. If the record's particle handle is null or spawn is false, return spawn.
6. Normalize the impact direction into a local that is not used later. Set a local transform to identity.
7. Water (surface 5): put the position into the transform's translation and go on.
8. Else, with the near-equal helper 0x00402A40 (value, target, 0.09 at 0x3DB851EC; caller cleans): when the
   normal is about (0, 1, 0), only translate. When it is about (0, −1, 0), rotate about X by pi
   (0x40490FDB) and translate. The x near 0 result is shared by both tests. Otherwise row 0 is the cross
   of the normal with up (0, 1, 0) (0x00401840), row 1 is the normal, row 2 is the cross of rows 0 and 1, and
   the translation is the normal times 0.1 (0x00730C8C) added to the position.
9. Size: low from +0x1C of the record (kept in the normal's slot), high from +0x20 (kept in the position's
   slot); swap them when high is below low; pick a random value between them.
10. Call 0x004623D0(handle, &transform), then 0x004624B0(handle, 0, size); caller cleans 0x14 in all.
    Return spawn.

## 5. 0x0061BB20: per-frame plane drop check (thiscall, two arguments, callee cleans 8)

Arguments: the physics engine (reference) and a was enabled flag (reference).

1. Get the owning object from the engine with 0x004D1690. If null, return without writing the flag.
2. Read the enabled state with 0x004D0C20; it is kept in the engine argument's slot.
3. If enabled now and not before: run the script call 0x00492520(object, 1, the start name read from
   0x007E016C), caller cleans; write the flag and return.
4. If not enabled now but enabled before: run the same call with the end name (0x007E0168). Then read the
   object's attribute named by the string at 0x007E00F0/0x007E00F4 with 0x00444310 (thiscall, with a real
   default 0). If that is null, its number (atoi) is at most 0, or this template is null, skip to the end.
   Otherwise take the engine height (+0x68) but at most +0x44 of this; spawn the prop with 0x00638790 (a
   zero vector by value through a temporary, the name twice, 1.0 and 15000.0 from 0x466A6000), lower the
   count by one, turn it into text with 0x004C0CE0, store it back with 0x004453D0(name, 0, text), and play
   "plane_drop" through 0x004A4500.
5. Write the flag with the current state.

## 6. 0x0061FAD0: helicopter physics field list

28 calls of the field registration 0x00495A00, all float type (6), with the field name, type, two zeros,
the offset and four zeros; the caller cleans 0x48 after each pair. Offsets in call order: 0x78, 0x7C,
0x80, 0x84, 0x88, 0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB4, 0xBC, 0xC4, 0xCC, 0xD4,
0xDC, 0xE4, 0xEC, 0xF4, 0xFC, 0x100, 0x104, 0x108, 0x10C. The name strings run downward from 0x007E2790 to
0x007E2538 and follow the source order; the names are in reports/names.json members.

## 7. 0x006200B0: vehicle shader field list

25 calls in this order (name, offset): BurnDamage 0x34, MaxBurnTexture 0x38, MaxChassisBurnTint 0x40,
MaxWindowBurnTint 0x3C, Damage 0x28, DamageScaler 0x2C, MinBurnDamageScaler 0x30, MinDamageTex 0x84,
ChassisDirt 0x5C, ChassisSpecularity 0x48, its damaged maximum 0x4C, ChassisReflectiveness 0x50, its damaged
maximum 0x54, ChassisMaxDamageTex 0x58, WindowTransparency 0x60, WindowSpecularity 0x68, its damaged maximum
0x6C, WindowReflectiveness 0x70, its damaged maximum 0x74, WindowDirt 0x80, WindowMaxDamageTex 0x78,
WindowBrokenMaxDamageTex 0x7C, PaletteIndex (int type 2) 0x90, SpecularHighlightSize 0x24, EnableSpecularMap
(bool type 4) 0x20. All others are float type 6. Clean-up is 0x48 per pair; the last, odd call is followed by
0x24.

## 8. 0x00631EB0: get the box (const thiscall)

1. A static default box at 0x0082E258 is made once under guard bit 1 of 0x0082E294: its centre is copied
   from the zero vector at 0x00831664 (stores x, z, y), its 3×3 axes are copied as nine dwords from the
   identity matrix at 0x007F1F48 to 0x0082E264, and its extents (0x0082E288–0x0082E290) are set to 1.0 each
   through a stack temporary, after the copy. No exit-time clean-up is registered.
2. If the trigger pointer (+0x74) is not null, tail-jump to 0x004E7D90 with it; else return the static.

## 9. 0x00634E20: script command, set a wheel destroyed (object, argument count, arguments; caller cleans)

1. Get the active vehicle with 0x00636650 (called twice, once for the test and once for use); take its
   motion object at +0x10.
2. Wheel index = atoi of argument 2. Destroyed = 0x004C05C0 of argument 3, kept in the object argument's
   slot; come off = the same of argument 4.
3. A static zero vector (0x0082E368, guard bit 1 of 0x0082E374) is made after both reads.
4. The pointer passed is the vector's address when come off is set, else null (formed without a branch).
5. Call 0x004C36A0 on the motion object (thiscall) with (index, destroyed, that pointer).

## 10. 0x00635580: script command, attach an object (caller cleans)

1. Look the id in argument 2 up with 0x00443A30(atoi, 0) and dynamic-cast it (0x007027CC) from the script
   object type to the game object type. If null, find it by name with 0x00444540(argument 2, 0) and cast
   again. Still null: return false.
2. A static direction (0x0082E428, guard bit 1 of 0x0082E434) is (0, 0, 1).
3. Get the engine with 0x00636740; null: return true.
4. Offset = text-to-vector 0x004C11A0(&out, argument 3), caller cleans. Read the bounds block with
   0x004D0B10. If it exists, parse argument 4 into a second, separate local the same way and add to the
   offset: x gets scale x times +8 of the block; y gets scale y times (+0x10 minus +0xC when scale y is
   above 0, else +0xC); z gets scale z times (+0 when scale z is above 0, else +4). Each product is formed
   and then the old value added.
5. Call 0x004D2330 on the engine with (the object's id at +0x10, 0, &offset, &direction). Return true.

## 11. 0x00637390: call a script on the riders (thiscall, callee cleans 4)

1. If the name is null or empty, return.
2. Copy it byte by byte into a 128-byte local.
3. For each of the six rider handles at +0x624 (count kept in a register, going down from 6): look it up;
   if present, call the script 0x00492520(rider, 2, buffer, the vehicle id as text from 0x004C0CE0), where
   the id is +0x10 of the looked-up handle at +8. The lookup is caller-cleaned (4); the script call is caller-cleaned (0x18).

## 12. 0x00638FF0: reset health

1. If created (+0x44): call 0x004D35C0 on the engine (+0x48) with (100.0, 0); the 0 is a default really
   pushed.
2. Then, if created and the byte at +0x602 is set, read the health with 0x004D0AB0 and post it with the
   data broker (0x00430570, then 0x00431110 with (0x27, health, 0)). The game tests that byte directly;
   the material works the player controlled answer out from the motion object.

## 13. 0x00639120: zero-health script step (has an exception frame, handler 0x00719200)

1. Call the spawner lookup 0x00442E30 twice and use its slot +0xA4 with the vehicle (+0x644).
2. Compare the player's id (player static 0x00825A78, +0x10, not tested for null first) with this +4. If
   equal: when bit 4 of the vehicle byte +0xE9 is set call 0x006404A0(0x19), else 0x006404A0(0x3B).
3. Loop over the six riders (pointer and count both kept in stack locals). For each live rider:
   build a damage local with 0x005745C0(1); set killer (+0x24) from this +4, amount (+0x10) to 100000,
   byte +0x30 to 1; exception state 0.
   - The player rider (player not null and equal): bail out with 0x00583A20 on rider +0x2E8 with
     (0, 1, 0); apply the damage (0x00578DB0); if 0x00571E10 says false, call 0x00401EB0(0xF, 0) on the
     object at rider +0x1AC.
   - Others: if the vehicle's +0xC8 is not 1, apply the damage and delete the rider (0x00444DE0). Else if
     0x00575E40 says true, the same. Else bail out with ("Car_Exit_Thrown_Driver", 1, 0).
   - Destroy the damage local: 0x005E1BB0 on +0x1C (state 1), then on +0x18 (state −1).

## 14. 0x00639610: start the vehicle fire

1. Stop any fire first (0x00637420). Return when the template (+0xC) is null.
2. Damage properties: look up the handle at template +0x9C; the vehicle at +8; effect properties: look
   up the handle at damage +0x58; fire template: look up the handle at effect +0x6C and test its byte
   +0x22.
3. Find a free fire with 0x0059BFC0; its slot at +0x80 of the vehicle side (vehicle +0x34); set its
   template (0x0059C2E0) and vehicle (0x0059BB50); store it at +0x648 with 0x0055F0E0.
4. Three statics share one guard word (0x0082EB78), read once, bits 1, 2 and 4: zero (0x0082EB6C), the
   hood offset (0, 0, 1.5) at 0x0082EB60, and the direction (0, 0, 1) at 0x0082EB54.
5. Joint name from effect +0x64; ask the engine (0x004D1850, with the name and 0) for its index; load as an
   int; if below 0.0, use joint 0 and the hood offset; else when not 0 use the zero offset, else the hood.
6. Attach with 0x004D2330 on the engine (fire id, joint, &offset, &direction). The material calls its own
   attach helper here; the game has that expanded into the engine call.

## 15. 0x0063D140: read back the position (thiscall, hidden result, callee cleans 4)

Unpack X and Z as 19-bit signed values and Y as 10 bits, scale X and Z by the inverse static at
0x0082ED54 and Y by 0x0082ED48 (these are read from memory, not constants), and write x, y, z to the
result; return the result pointer.

## 16. 0x0063D250: direction from an address (callee cleans 8)

Arguments: result (reference), address record (reference). The three rotation fields are pulled out as
ints into temporaries kept in the record argument's slot. Set a local matrix to identity (0x006608C0), then fill it with the XYZ rotation (0x00660A90) using
x × −0.0174533 (0x00737E08), y × the same, z × 0.0174533 (0x0072F3C8), working out z, then y, then x. The
result is row 2 of that matrix.

## 17. 0x0063D3A0: store a position (thiscall, callee cleans 4)

Turn each part into an int in place three times with the control word set to truncate. Y is clamped to
0..255. X and Z are scaled by 8 and Y by 4, plus 0.5, before truncating. Each field is put into its
dword by exclusive-or with the old bits masked.

## 18. 0x0063E5B0: constructor from position and rotation (callee cleans 8)

Clear bit 5 (used), call §17 with the position, then convert the three rotations with 0x0070297C and
sign-extend them as shorts before packing.

## 19. 0x0063E6E0: get an address for a request (thiscall, callee cleans 4)

1. Make the type key from the request name with 0x006DC190(name, 0).
2. A found flag is kept as an int in a register. Mark the request's two outputs invalid from the value at
   0x007EAF70 (+0x30, +0x2C) and clear +0x38.
3. Look the key up in the 36-key table at 0x0082ED58; on a miss, the slow loop sets 0x0082ECB0.
4. Copy request +0x19 to +0x574 and +0x18 to +0x575, then call 0x0063E640(request, 0).

## 20. 0x0063E950: the singleton accessor

Exception frame (0x007193CD). Under guard bit 1 of 0x0082EDF0, make the static handle at
0x0082EDE8/0x0082EDEC from 0x006DC230("AddressManager", 0); no exit-time clean-up. Return 0x004BF5D0 of it.

## 21. 0x0063EAF0: add a position from text (thiscall, callee cleans 4)

Read six floats with sscanf, using a format string of six float conversions separated by spaces; the rotation local is lowest, the position above it,
the record above that. Only when six were read: build the record with §18 (&position, &rotation), push the
record's address and this, then get the manager (§20) and call 0x0063CEC0.

## 22. 0x0063EBE0: split a mission tag (static)

Copy the tag into the shared 256-byte buffer at 0x007FCDC8; find the last underscore (strrchr); the stage
is the low byte of atoi of the text after it; cut the text there; make a key with 0x006DC230(buffer, 0).
Write each output only when its pointer is not null; the stage is sign-extended from a byte.

## 23. 0x0063ECD0 / 0x0063ED20: mission failed / done (static)

Both clear the same flags: bit 0x10 of 0x0082F4CC (mission active), bit 0x01 of 0x0082F4CC (allow cop
spawning), bit 0x10 of 0x0082F4CD (fail on red), bit 0x20 of 0x0082F4C4 (don't escape cops), and set the
mission scale at 0x0082F4B8 to 0. Then set the failed byte (0x0082EE01) or the done byte (0x0082EE00), and
tail-jump to 0x005701E0 on the player's +0xF8.

## 24. 0x0063F810: add a visibility sphere (static)

Arguments: id, centre (vector by value), radius, value. If the count at 0x0082F4B4 is at most 15, store the
id in 0x0082F3C8, the centre and radius as a 16-byte record in 0x0082F288, the value in 0x0082F388, each at
the count, and add one to the count. The result byte starts at 0 before the test; on success the game
loads 1 into the return register and adds that same register to the count, so it returns true. The count
is read again from memory for the record and for the value.

## 25. 0x0063F870: cop radio sound for a trigger (static, two arguments, caller cleans)

Arguments: trigger index, old visibility (int). 12 bytes of locals.

1. The game's is visibility on test is expanded: return when bit 0x10 of 0x0082F4CC is set and the
   float at 0x0082F4B8 is at most 0.0; when the float at 0x0082F4AC is at most 0.0; when bit 1 or bit 2 of
   0x0082F4C4 is clear; when 0x0063F7B0 returns 0; or when bit 1 of 0x0082F4CD (on the islands) is set.
2. Index minus 0x23, compared unsigned against 0x2D, goes through a byte table at 0x0063F994 into a
   jump table at 0x0063F984. Index 0x23: first cop kill. Index 0x40: car jack. Indices 0x4A–0x50: weapon
   fire. All else: nothing.
3. Car jack: call the script 0x00492520(player at 0x00825A78, 1, "SpawnCarjackCopRadioCallouts"), caller
   cleans, and return; no sound.
4. First cop kill: if bit 4 of 0x0082F4CD (byte still in a register from step 1) is clear, set it and
   use "cop_killer_00".
5. Weapon fire: if 0x0063F050 (visibility red) is true and the old visibility, loaded as an int, is
   below 1000.0 (0x00765124), use "weaponout_01".
6. With a sound name: make a name local from "radio_cop" (0x0043FEE0), get the mix for "duck_phonecall"
   (0x0049BE20, caller cleans), make a layer local from the sound name (0x004182B0), and call 0x004A45C0
   with (&name local, layer, mix, 0, 0, 1); caller cleans 0x18. The two locals are separate 4-byte slots.

## 26. Not yet written

0x0063D6B0, 0x0063DC50 and 0x0063E1F0 are the three location searches reached from 0x0063E640 (call sites
0x0063E697, 0x0063E677, 0x0063E687). 0x0063F4E0 is the meta-game data constructor. 0x0063FB80, 0x0063FD00,
0x006400C0 and 0x00640850 are meta-game update helpers. All are in the material; none were read step by
step for this page.

## What to check first when building

1. §1: the three real max calls with addresses, the three float locals and the clamp call with three
   addresses; the defaults really pushed on both shake calls.
2. §4: which argument slots are reused (spawn flag, record pointer, size bounds) and the x, z, y order of
   the distance sum.
3. §3: the last decal argument pushed before the branch and the single shared call site.
4. §13 and §14: the exception states around the damage local, and the shared guard word for three
   statics in §14.
5. §17 and §21: truncation through the control word and the stack order of the three locals.
6. §23 and §25: the game uses bit flags where the material has separate members.
