# SPEC-129: character object helpers — damage types, intention speed and look direction, critical hits, the on-foot controller, inventory sync, mounted weapons, trigger volumes and creating internals — 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer: the game-object layer's sources for the character object, its
intention record, its context, its inventory owner, its speed controller and the timer object. Every step was
then read again in the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled
for this page; nothing here is confirmed by a match.

Of the 34 listed functions, 32 are in the material. One is a compiler-made destructor of a function-local
static (described from the game, its parts are in the material). One is a helper of the engine's fixed-size
text type that the material only calls; it is described from the game alone and marked "not in the material".

## 0. The functions

| Address | Size | Real owner | What | Verdict | Section |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x00570BE0 | 448 | the character's intention record | turn a speed request into ring and scale | S | §2.1 |
| 0x00570DA0 | 404 | the look request held by the intention record | work out the look direction | S | §2.2 |
| 0x00571540 | 40 | the character's area-effect memory record | was the last fire within an interval | S | §3.1 |
| 0x00571A60 | 940 | `Damage` | set the damage type (fills animation names and priority) | S | §4.1 |
| 0x00572040 | 99 | compiler-made, for a function-local static timed vocal request | destructor of that static | S (parts) | §5.2 |
| 0x005728B0 | 187 | `CharacterObject` | is the character in a dangerous vehicle state | S | §6.1 |
| 0x00572A30 | 54 | `CharacterObject` | is the animation set "all-way" | S | §6.2 |
| 0x00572D10 | 194 | `CharacterObject` | react to targeting a civilian | S | §7.1 |
| 0x00573050 | 169 | `CharacterObject` | is the character looking at another object | S | §8.1 |
| 0x00573310 | 151 | `CharacterObject` | is there a surface in a direction | S | §8.2 |
| 0x00573560 | 201 | `CharacterObject` | copy inventory ammunition into a weapon | S | §9.1 |
| 0x00573630 | 204 | `CharacterObject` | copy a weapon's ammunition back into the inventory | S | §9.2 |
| 0x00573700 | 110 | the timed vocal request record | constructor | S | §5.1 |
| 0x005737D0 | 150 | the position-and-facing pair | move a point along the facing line | S | §3.2 |
| 0x00574230 | 190 | `CharacterObject` | head critical hit test | S | §10.1 |
| 0x005742F0 | 288 | `CharacterObject` | torso critical hit test | S | §10.2 |
| 0x00574410 | 288 | `CharacterObject` | groin critical hit test | S | §10.3 |
| 0x00574640 | 171 | `CharacterObject` | request the death scream | S | §7.2 |
| 0x00574A70 | 62 | `CharacterObject` | retire the current AI task | S | §11.1 |
| 0x00574CB0 | 949 | `CharacterObject` | process the on-foot controller | S | §12.1 |
| 0x005754E0 | 178 | `CharacterObject` | was the character hit by a melee attack | S | §6.3 |
| 0x00576480 | 431 | `CharacterObject` | is a candidate an acceptable talk target | S | §13.1 |
| 0x00576950 | 217 | `CharacterObject` | bullet ray against one collision object | S | §10.4 |
| 0x00576A70 | 561 | `CharacterObject` | rewind fight animations after death damage | S | §14.1 |
| 0x00576CB0 | 94 | `CharacterObject` | the shared "talking to Tony" monitor | S | §7.3 |
| 0x005772D0 | 493 | `CharacterObject` | enter a mounted weapon | S | §15.1 |
| 0x00577560 | 139 | `CharacterObject` | set collision against vehicles for all parts | S | §15.2 |
| 0x00577960 | 514 | `CharacterObject` (static) | check trigger volumes for all characters and line-of-sight volumes | S | §16.1 |
| 0x00577CC0 | 250 | `CharacterObject` | spawn a pickup in front of the character | S | §15.3 |
| 0x00577E50 | 105 | the engine's 36-byte fixed text type, not `CharacterObject` | copy with the last N characters removed; not in the material | N | §17.1 |
| 0x00578A10 | 678 | `CharacterObject` | create the internals (engine character and the rest) | S | §18.1 |
| 0x00578CC0 | 233 | `CharacterObject` | bullet ray against the bullet collision hierarchy | S | §10.5 |
| 0x00579F40 | 236 | `CharacterObject` | request the end of a looped conversation animation | S | §7.4 |
| 0x0057A820 | 74 | `CharacterObject` | is the character asking for gun-up with a non-locking weapon | S | §6.4 |

No function on this list is already written on another page (no R).

## 1. Layout used and shared helpers

**`CharacterObject` layout used** (read from the game): +0x10 the object's id; +0x54 the facing direction
(three floats); +0x64 the position (three floats); +0x90 the spawner pointer; +0xAC the alert status (0 means
dead, 2 means awake); +0xB4 the character template pointer; +0xB8 the stored character type; +0xD8 the AI
behaviour id; +0xE8 the AI behaviour handle; +0xFC the dialogue point-of-interest name; +0x114 a byte "ambient
collision set"; +0x11C the saved collision state (all ones when none); +0x134 the requested fight node name,
+0x138 a second name, +0x13C a value that goes with them; +0x154 the last attacker handle; +0x15C the health
(signed integer); +0x1A8 a flag byte (bit 0x20 used in §14.1); +0x1AC the engine character pointer; +0x1B0 the
intention record (inline); +0x1CE a word, the requested gun stance; +0x269 a flag byte (bit 0x04 used in
§12.1); +0x2A4 a word-sized value used in §12.1; +0x2AC the weapon-state member (inline); +0x2E8 the pilot
state's vehicle (nonzero when piloting); +0x378 the vehicle handle; +0x3B5 a byte "conversation cancel message
due"; +0x3CC the locomotion context number; +0x418 the palette index (signed); +0x423 a flag byte (bit 0x02
"doing a looped conversation animation").

**Engine character layout used:** +0x60 the world matrix; +0x110 a word, the navigation triangle index;
+0x118 a pointer to the bullet collision hierarchy pointer; +0x178 the character animation; +0x17C the master
fight tree; +0xAC the renderable handle; +0xBC the object collidable handle; +0xC8 the mounted-weapon link.

**Intention record layout used** (offsets inside the record, which sits at +0x1B0 of the character): +0x3C a
word, the input type; +0x40, +0x44, +0x48, +0x4C four ring speeds (floats); +0x50 the motion direction; +0x54
the plain look direction; +0x5C a melee direction; +0x68 the desired look direction used while looking; +0xB9
a flag byte (bit 0x08 used in §12.1).

Shared helpers (all addresses are the game's):

- Handle lookup 0x00443A00 (caller cleans up) gives a pointer or null.
- The main character pointer is the global 0x00825A78.
- Script callbacks: 0x004444E0 (callee cleans up, on the character) takes a callback number and says whether
  the script defines it; 0x00492520 (caller cleans up) runs a script function with (the object, the count of
  text arguments that follow plus one, the function name, then the extra texts).
- Engine-name text: 0x00668440 builds a name from text into a stack temporary; 0x00668370 copies a name;
  0x005E1BB0 destroys a name temporary. 0x006683B0 turns text into a name value in one call.
- Hashed text (the sound side's string type): 0x006EB7A0 builds from (text, 0), 0x006EB9D0 assigns,
  0x006EBBD0 destroys. The vocal request record is built by 0x0041A5A0 and destroyed by 0x0041A6E0; inside
  it, +0x0C is the priority and +0x28 the handling. 0x00571F50 (callee cleans up, on the character) requests
  the vocal by address.
- Animation request on the engine character, expanded in place wherever the material asks for one: if the
  character is alive (alert status nonzero, health above 0) and has an engine, and the current animation is
  cyclic (0x00402640 on the engine), it clears the animation (0x004032C0 with 0 on the engine, again only when
  alive with an engine); then, if the character is dead, the priority becomes the global 0x00825AA8; then
  0x004031F0 on the engine with (the name's address, the priority, 0). If the first alive-and-engine test
  fails, nothing at all is requested.

## 2. The intention record

### 2.1 0x00570BE0 — turn a speed request into ring and scale

Three arguments, the callee removes them (ret 0xC): the request record (by address), the ring (by address, an
integer) and the scale (by address, a float). The type is the first byte of the request read as a signed
value; it is divided by four with the signed rounding toward zero (the usual adjust-and-shift), and that
picks one of four cases from the jump table at 0x00570D90. The low two bits of the same byte are the ring
number.

- Ring request: the ring is the low two bits taken as a signed remainder; the scale is the float at +4 of the
  request.
- NPC stick request: calls 0x00570910 with (the float at +4, the table 0x00747C14) and stores the result as
  the ring; the scale becomes 1.0.
- PC stick request: the same call with the table 0x00747C04; then, if the ring came out as 2 and the input
  type word at +0x3C of the record is 2, the ring becomes 3. The scale becomes 1.0.
- World-speed request: the speed is the float at +4. The smallest gap starts at 100.0 (0x0072FA40) and the
  ring at 0. Only when the speed is above 0 the four ring speeds at +0x40, +0x44, +0x48, +0x4C are tried in
  that order, written out four times: the gap is the speed minus that ring speed, and if that gap is below the
  smallest so far it becomes the smallest and the ring becomes that index. The gap is a plain difference, not
  an absolute value. The scale is the speed divided by the chosen ring's speed.

Only the world-speed case is clamped; the other three return straight after their stores, and a quotient
above 3 (an unsigned test) returns with nothing stored. The scale is first stored, then compared with the
per-ring limits: the table at 0x00747C24 has eight-byte rows picked by the ring, the lowest allowed at +0 of
the row and the highest at +4. If the scale is below the lowest, or above the highest, it is replaced: by the
highest when it is above the highest, otherwise by the lowest. A scale inside the range is left as stored.

### 2.2 0x00570DA0 — work out the look direction

The result comes back through a hidden pointer; the other two arguments are the character's matrix (by
address) and the eye position (by address); the callee removes them (ret 0xC). The request's type is at +4;
the type minus one picks one of four cases from 0x00570F24. Before the switch, the direction starts as
(1, 0, 0).

- Relative direction: the stored vector is turned by the matrix (0x00660720).
- World direction: the stored vector is copied.
- Smart position (the position record at +8): if the value at +0x18 or the one at +8 is nonzero, the record
  is brought up to date (0x004015D0); then its current point (0x00401790) minus the eye is the direction,
  made unit length with the safe normalise.
- Object: the handle at +0x1C is looked up; if it gives nothing the type at +4 is set to 0; otherwise it is
  looked up a second time and the object's virtual slot +0x8C (its default look-at point) fills a point; that
  point minus the eye, safely normalised, is the direction.

After the switch the direction's squared length is formed as z·z, then plus x·x, then plus y·y; 1.0 is taken
off; the sign bit is cleared; if that is above 0.05 (0x0073C524) the type at +4 is set to 0. The direction is
then copied to the result.

## 3. Small helper records

### 3.1 0x00571540 — was the last fire within an interval

One argument (an interval in milliseconds, signed), the callee removes it (ret 4). The memory's timer is asked
if it was ever started (0x00401260); if not the answer is false. Otherwise the time since it was started
(0x00401240) is compared with the argument and the answer is "at most the argument", a signed compare.

### 3.2 0x005737D0 — move a point along the facing line

Result through a hidden pointer, one float argument (the distance); the callee removes both (ret 8). The
facing direction (+0xC of the pair) is copied into a local and made unit length; the result is the position
(+0 of the pair) plus the unit direction times the distance, written x, y, z.

## 4. `Damage`

### 4.1 0x00571A60 — set the damage type

One argument, the type number; the callee removes it (ret 4). The type is stored at +0. Layout used: +0 the
type; +4, +8, +0xC the impulse; +0x14 the vehicle hit strength; +0x18 the hit animation name; +0x1C the death
animation name; +0x20 the animation priority. An exception frame (handler 0x00714350) covers the name
temporaries; each name is built with 0x00668440 into its own stack temporary (none are shared), copied into
the field with 0x00668370 and the temporary destroyed with 0x005E1BB0.

The type minus one picks from the eight-entry table at 0x00571DEC; zero or anything above 8 goes to the
default case.

- 1, explosion: hit "EXPLOSIONDAMAGE", death "EXPLOSIONDEATH"; impulse (0, 1.0, 0); priority from the global
  0x00825AA8.
- 3, melee: hit "MELEEDAMAGE", death "DEATH"; the priority is not touched.
- 4, vehicle: by the strength at +0x14: 1 gives "CarHit_Low" and "CarHit_Mid_Death"; 2 gives "CarHit_Mid" and
  "CarHit_Mid_Death"; 3 gives "CarHit_Hard" and "CarHit_Hard_Death"; any other strength sets nothing. The game
  never stores a priority in this case.
- 7, grenade: "GrenadeDeath" for both names; priority from 0x00825AA8.
- 8, no animation: "NULL" for both names; priority is the word at 0x007CF5B8 (100).
- 2, 5, 6 and the default: hit "DAMAGE", death "DEATH"; the priority is not touched.

## 5. The timed vocal request record

### 5.1 0x00573700 — constructor

No arguments. Exception frame handler 0x00714446. Layout: +0 an expiry timer, +4 a vocal request record,
+0x30 a shared integer, +0x34 a plain integer. In order: the timer is built (0x00409CE0), the vocal record is
built (0x0041A5A0), the shared integer is built with 0 (0x0052C240); then the reset step is written out in
place: the shared integer is assigned 0 (0x0052C390) and +0x34 becomes 0; last, the timer is forced to read
as expired (0x00401230). Returns this.

### 5.2 0x00572040 — destructor of the function-local static record

Reached only through the at-exit stub at 0x0072D4F5 (a tail jump). Exception frame handler 0x00714393. It
destroys, in this order: the shared integer at +0x30 (0x0052C290), then the hashed text at +0x14 and the one
at +4 (0x006EBBD0 each), which are the vocal record's members written out in place. The timer has nothing to
destroy.

## 6. Small state tests

### 6.1 0x005728B0 — is the character in a dangerous vehicle state

No arguments. Exception frame handler 0x007143D9. With no engine character the answer is true. If the pilot
state says the character is getting out (0x00580AC0) or is being moved by a teleport (0x00580AE0, a static)
the answer is true. Otherwise a name is built from the text at the pointer 0x007CF4DC ("GetOut_Boat_Dive");
it is built only on this path, so a flag bit in a register remembers whether to destroy it. The answer is
whether the main character's engine (from 0x00825A78) is in that animation state (0x00401F70). The temporary
is then destroyed.

### 6.2 0x00572A30 — is the animation set "all-way"

No arguments. With no engine the answer is 0 in the low byte. Otherwise the engine's animation set kind
(0x00402040) is read; if it is 4 or 5 the function returns 1 in the whole register, else 0.

### 6.3 0x005754E0 — was the character hit by a melee attack

No arguments. Exception frame handler 0x0071459D. If dead (alert status 0) the answer is false. If the
virtual slot +0x48 (asleep) says yes, false. With no engine, false. A function-local static name at
0x00825C20, guarded by bit 0x01 of 0x00825C24, is made once from "DAMAGE" (0x006683B0 then 0x006ECD80) with
its destructor registered at exit (0x0072D4D0). The answer is whether the engine is in that animation state
(0x00401F70).

### 6.4 0x0057A820 — gun-up request with a non-locking weapon

No arguments. If the word at +0x1CE is not 2, false. If the rage check (0x005865E0) says yes, false. The
dance test is written out in place: the dance state (0x0056E110) is fetched; when this character is the main one
and the dance check (0x0056DEB0) says yes, false. Otherwise the answer is whether 0x00577830 (an unlockable
weapon is equipped) gives nonzero.

## 7. Vocals and conversation

### 7.1 0x00572D10 — react to targeting a civilian

No arguments. Exception frame handler 0x00714420. If the rage check (0x005865E0) says yes, return. A vocal
record is built on the stack; a hashed text is made from "moralcode_00" with 0 as the second argument,
assigned into the record's name and destroyed; the vocal is requested (0x00571F50). The priority and handling
are left as the record's constructor set them. If callback 0x0E is defined, the script function
"MoralCodeTriggered" is run with no extra text. Then the static 0x00825A88 is set to the current game time
(the field +0x2C of the object at the pointer 0x0080AC04). The record is destroyed (0x0041A6E0).

### 7.2 0x00574640 — request the death scream

No arguments. Exception frame handler 0x00714538. Builds a vocal record, sets its name from "death_00" in the
same way as §7.1, sets the priority to 1 and the handling to 2, and requests it. The record's destructor is
written out in place: the hashed text at +0x10 of the record, then the one at +0, are destroyed.

### 7.3 0x00576CB0 — the shared "talking to Tony" monitor

No arguments. A function-local static at 0x00825C50 guarded by bit 0x01 of 0x00825C58: the first time, the id
(+0) is set to 0 and the shared integer at 0x00825C54 is built with 0 (0x0052C240); its destructor is
registered at exit (0x0072D4E0). Exception frame handler 0x0071474D. Returns the static's address.

### 7.4 0x00579F40 — end a looped conversation animation

No arguments. Exception frame handler 0x00714888. If the pilot state's vehicle (+0x2E8) is set, return. If
bit 0x02 of +0x423 is clear, return. The name "talkingEndState" is built; the animation request (§1) is
written out with the priority taken from 0x007CF5B0 (20). Then +0x3B5 becomes 0. The game has no logging
here.

## 8. Looking and surfaces

### 8.1 0x00573050 — is the character looking at another object

One argument, the other object; the callee removes it (ret 4). The eye position is the head joint's position:
0x00572480 with joint 13. The target point is the other object's best guess at where to look (0x00401700).
The difference target minus eye is normalised (0x00660640). The look direction is written out in place: if
the intention record says it is looking (0x00570A90), its +0x68 vector is used, else its +0x54 vector. The
dot product is summed z, then y, then x; the answer is "above 0.9" (0x0075F8FC).

### 8.2 0x00573310 — is there a surface in a direction

Four arguments, the callee removes them (ret 0x10): the position-and-facing pair (by address), the direction
number, the surface type, the distance. A relative vector is made from the pair's facing (+0xC) and the
direction number (0x0051F300, caller cleans up, arguments (facing address, out vector address, direction)).
The navigation mesh comes from the engine (0x00404670); none means false. The node id is looked up from the
engine's triangle index word at +0x110 (0x0044A9A0); a triangle record is built from (mesh, node id)
(0x00449370); a 2D ray test (0x0044AD80) with (the pair, the relative vector address, the distance) gives a
surface type, and the answer is whether it equals the type asked for.

## 9. Inventory and weapon ammunition

### 9.1 0x00573560 — copy inventory ammunition into a weapon

Two arguments, the callee removes them (ret 8): the weapon, and a bool "fill the clip". The weapon's template
is fetched (0x0060D730). For the main ammunition, the template's text at +0xCC is turned into a key
(0x006DC230 with (text, 0)); if the key equals the "none" key at 0x00825AB8 or is 0, the main part is
skipped. Otherwise the inventory count (0x00580470) is the total. If filling the clip: the clip size is the
template's +0x44; the clip gets the smaller of the two (total when the total is below the clip size, else the
clip size) through 0x0060DEE0; the clip is read back (0x0060DEB0) and the total minus it is stored as the
remaining total (0x0060DF20). If not filling, the total is stored as is. The alternate ammunition does the
same from the template's +0xD0 and +0x104 with 0x0060E110 (set clip), 0x0060D870 (get clip) and 0x0060E150
(set total).

### 9.2 0x00573630 — copy a weapon's ammunition back into the inventory

One argument, the weapon; the callee removes it (ret 4). For each kind that has a real key (as in §9.1), the
inventory's count is first removed (0x00580650 with (text, count, 0)) and then the weapon's total added back
(0x005804C0 with (text, sum, 0, 0)). For the main kind the sum is the clip (0x0060DEB0, read first) plus the
total (0x0060F3C0). For the alternate kind the total (0x0060D880) is read first, then the clip (0x0060D870).

## 10. Critical hits and bullet rays

### 10.1 0x00574230 — head

Arguments, removed by the callee (ret 0x1C): the collision volume (by address), the ray direction (three
floats by value), the hit position (three floats by value). The volume's centre comes from 0x006C62D0. The
distance from the centre to the hit position below 0.07 (0x00747E9C) gives 1, else 0.

### 10.2 0x005742F0 — torso

Same arguments. The character's facing (+0x54) dotted with the ray direction (z, then y, then x) must be
below −0.5 (0x0073C388), and the centre's height must be above the hit position's height; otherwise 0. The
left vector is the facing crossed with (0, 1, 0), worked out with real multiplies by 0.0 (0x0072F994). The
hit position minus the centre is formed in the same stack slots the facing copy used. If its dot with the left
vector is above 0 the answer is 5, else 4.

### 10.3 0x00574410 — groin

As §10.2 but the results are 3 and 2.

### 10.4 0x00576950 — bullet ray against one collision object

Six arguments, removed by the callee (ret 0x18): start (by address), unit direction (by address), the raw ray
direction (by address, not used), length (float), the collision object, and the out position (by address).
With no collision object the answer is −1. The end point is the start plus length times the direction. The
ray test 0x006C6FD0 (caller cleans up) takes (the object, the parameter block, the hit record). On a hit the
out position is the start plus the hit distance times the direction, and the answer is the hit volume's
index word from the table at +0x28 of the collision object; otherwise −1.

### 10.5 0x00578CC0 — bullet ray against the hierarchy

Three arguments, removed by the callee (ret 0xC): start, finish, out position. With no engine the answer is
−1. The pose is fetched (0x004021A0); the hierarchy is the pointer held at the engine's +0x118, and
0x0041FE50 gives its collision object; the volumes are brought up to date from the pose and the engine's
world matrix (+0x60) with 0x006C5AF0. The ray direction is finish minus start (0x004012A0); a copy is
normalised; the length is the magnitude of the raw direction (0x00402AA0). Then §10.4 is called with (start,
the unit copy, the raw direction, the length, the collision object, the out position).

## 11. AI tasks

### 11.1 0x00574A70 — retire the current AI task

No arguments. The behaviour is looked up from +0xE8; its decision-tree index word at +0x4D8 is read. If it is
all ones (0xFFFF), the function jumps (tail jump) to the internal retire at 0x00572560. Otherwise it pushes
(this, the index), fetches the decision-tree manager instance (0x00537C90, which returns 0x00824C58) and asks
it to end the current task (0x0053AF60).

## 12. The on-foot controller

### 12.1 0x00574CB0 — process the on-foot controller

One argument (the flow time), removed by the callee (ret 4). Fetched first: the camera manager (0x0055F0D0),
the wall-cover state (0x0056C6E0), the action state (0x0056BDC0) and the intention record at +0x1B0. The
current camera comes from 0x0055EFA0; its matrix comes from virtual slot +0x40 and the row at +0x20 is its
forward axis.

The camera forward vector starts as (0, 0, 1.0); it is then replaced by (forward x, 0, forward z) made unit
length. The camera side vector is (forward z, 0, −forward x). The motion vector starts as the intention's
+0x50; the speed local starts at 0.

If the stick is not idle (0x0057E1E0 on the stick record at 0x00825AD8): the motion is stick y (0x00825ADC)
times the forward vector plus stick x (0x00825AD8) times the side vector (two scale calls 0x00402A70 and an
add 0x004018E0), safely normalised. The speed is the square root of y·y plus x·x, then clamped by the real
call 0x00402990 with the addresses of (the value, 0.0, 1.0). In the game the speed is only worked out when the
stick is not idle; otherwise it stays 0. The 0.0 used for the clamp's lower bound is stored in the slot that
held the side vector's x.

The character's current speed is read (0x004063B0). Then the first branch that applies:

1. Wall cover active (0x0056B9F0): 0x0056CD20 with (the motion address, the speed address).
2. The value at +0x2A4 is nonzero, bit 0x04 of +0x269 is set and the current speed is below 0.01: the motion
   becomes the camera forward vector.
3. Two-way animation set (0x00572A10): if the stick is idle, the motion is the camera forward vector.
   Otherwise the stick angle (0x0057E2F0) is compared with the previous angle kept in the static 0x00825A7C,
   using the pairs of limits 2.7 / −2.7 (0x00747ED8, 0x00747EDC), 2.4 / −2.4 (0x00747ED4, 0x00747ED0) and
   1.7 / −1.7 (0x00747ECC, 0x00747EC8), so the angle is held in one of four bands: between 2.7 and π
   (0x00747C44), between −π (a local) and −2.7, between 0 and 1.4 (0x00747EC4), or between −1.5 (0x00747EC0)
   and 0. The motion becomes the camera forward vector turned about the up axis by minus the angle
   (0x004BEC90, caller cleans up, with (the angle, the motion address)); the static takes the new angle.
4. All-way animation set (§6.2): if the melee check on the weapon state (0x0058BEE0 on +0x2AC) holds, the
   speed is below 0.01 and bit 0x08 of the intention's +0xB9 is set, the motion becomes the intention's +0x5C;
   otherwise, if the stick is idle, the motion is the camera forward vector.

Last: a PC-stick speed request is made from the speed (0x00571490, into a stack temporary), handed to the
intention (0x00571160), and the motion direction is set (0x00570890 with the motion address).

## 13. Talking

### 13.1 0x00576480 — is a candidate an acceptable talk target

Three arguments, removed by the callee (ret 0xC): the candidate, the best score so far (by address), and an
out flag slot. Exception frame handler 0x007146FD. The candidate being this character, dead (alert 0) or with
health at most 0 gives false. The offset is the candidate's position (+0x64) minus this position; the squared
distance is stored into the first argument's stack slot and must be below the best score, else false. The
offset is normalised; its dot with this facing (z, then y, then x) minus 0.5, doubled by adding it to itself,
is kept in the third argument's slot; at most 0 gives false. A function-local static float at 0x00825C40,
guarded by bit 0x01 of 0x00825C44, is read once from the script global "$gMaxDistancePenaltyForFacingAway"
(0x00492110 with (name, 0)). The penalty is 0 if the candidate is in a vehicle (0x0049A7E0); otherwise the
main character's facing dotted with the candidate's facing (z, y, x), plus 1.0, times 0.5, times the static.
The score is the square of (the square root of the squared distance plus the penalty), divided by the kept
facing ratio. If it is below the best score it is stored there and the answer is true.

## 14. Death damage

### 14.1 0x00576A70 — rewind fight animations after death damage

One argument (the damage record), removed by the callee (ret 4). The attacker is looked up from +0x154; the
weapon from the weapon state (0x0058BA40 on +0x2AC); a weapon type (0x0060D710) of 5 returns at once. If bit
0x20 of +0x1A8 is set, return; then that bit is cleared through 0x00576330 with 0x20. The fight tree pointer
held at the engine's +0x17C gives a sequencer (0x00434D80) whose first word is an action count; each action
(0x006450E0) is cast at run time (0x007027CC) to `AnimationAction`; its track comes from virtual slot +0x38,
its node from +0x6C; the node's tracks (count +0x2C, array +0x30) are each cast to `AnimationRewinderTrack`.

Defaults: start 40, stop 40, dead 20, step 10, speed 1.5. The rewinder's own values replace them (0x00673710,
0x006736E0, 0x006736F0, 0x0065DCD0, 0x00692850). If the track end (0x004152B0) minus the dead value is at
most the stop value, both dead and stop are lowered by 10 (0x00763E28). If the current frame (0x0041C180) is
below the start, skip. If the end (read again) minus dead is at most the current frame, the current frame
becomes end minus dead. The new frame is the current minus the step, but not below the stop. It is set
(0x00415160) and the relative speed is set (0x004151B0).

## 15. Mounted weapons, collision and pickups

### 15.1 0x005772D0 — enter a mounted weapon

One argument, the weapon's id; removed by the callee (ret 4). Exception frame handler 0x007147A8. An id of at
most 0 calls the exit (0x00575160) instead. The weapon is found (0x00443A30 with (id, 0)) and cast to
`MountedWeaponStateProp`. If the engine's +0xC8 is null, 0x0060C5E0 with 1; then 0x00609DA0 with 1. If the
owner check (0x00575460) gives nonzero, return. The locomotion context change is written out: if +0x3CC is not
2, the script callback for leaving the old context is run (callback numbers from 0x00747D30 and names from
0x00747D2C, eight-byte rows, for example "EndWalkingOnLandContext" with 9, "EndAttachedToVehicleContext" with
11, "EndUsingMountedWeaponContext" with 12); +0x3CC becomes 2. The animation is cleared as in §1; the
animation "FIRING_MOUNTED_GUN" is requested with priority 0 (the §1 shape). The weapon state enters the
weapon (0x0058E6B0); the weapon attaches this character (0x0060F5A0). If callback 0x0D is defined,
"EnterMountedWeaponScriptCallback" is run with one extra text, the id turned into text (0x004C0CE0). Last,
the behaviour from +0xE8 is told about the weapon (0x00501320).

### 15.2 0x00577560 — set collision against vehicles for all parts

One argument, the setting; removed by the callee (ret 4). The bool used is "setting equals 0". Three times,
for three collision group names: the engine's handle at +0xBC, the group index from the name (0x004205D0) and
0x00422030 with (handle, index, bool). Then 0x00401E40 on the engine with the bool.

### 15.3 0x00577CC0 — spawn a pickup

Five arguments, removed by the callee (ret 0x14): key, class, template, "spawn even in a vehicle", value. The
vehicle id is written out in place: the vehicle from +0x378, or else a mounted weapon's vehicle (weapon state,
virtual slot +0x138, then 0x0060E630); its id at +0x10. If the id is above 0 (unsigned) and the flag is
false, return 0. The direction is the facing with y set to 0, made unit length; the point is the position plus
that direction, with 0.3 (0x0073050C) added to y. `PickupSpawnObject` spawns it (0x005FD0F0, caller cleans
up) with (key, the point address, the direction address, template, class, 0, value).

## 16. Trigger volumes

### 16.1 0x00577960 — check trigger volumes (static)

No arguments. Exception frame handler 0x007147CD. The character set is the field +0x40 of the object at the
pointer 0x00822AF8; its count is the signed word at +0x38 and its array at +0x30.

For each character: no engine, skip. The handle is the engine's +0xBC. If it is null or not enabled
(0x004207F0, caller cleans up), the vehicle is looked for: the vehicle handle at +0x378 is looked up, or if
that gives nothing, the weapon state's weapon (0x0058BA40) is asked if it is mounted (virtual slot +0x138) and
then for its vehicle (0x0060E630); none at any step means skip. The vehicle engine (0x00636740) must exist,
its handle at +0x20 must be nonzero and enabled; then the character engine's +0xBC is read again and used
(skip if null). The id at +0x10 is read. The player test is written out: if the byte at 0x00825AB4 is set,
"player" means "the main character pointer equals this one"; otherwise the player manager (0x00564F80) must exist and its
player id (0x005632A0) must equal the character's id. The trigger check 0x004BDEC0 (caller cleans up) takes
(handle, 1 for the player or 0, the id).

Then the line-of-sight part: a function-local static of two words at 0x00825CA4, guarded by bit 0x01 of
0x00825CAC, is set up the first time with both words 0 and then the second word set to the key made from
"LOSTriggerVolumeSet" (0x006DC230 with (text, 0)); no destructor is registered. 0x004BF5D0 on the static with
the key gives the set. The camera comes from the camera manager at the pointer 0x008251A8 (null means none)
through 0x006024A0. With both a set and a camera: the camera matrix is fetched twice through virtual slot
+0x40; row +0x30 is the view centre and row +0x20 the view direction. Each object of the set (count word +0x38,
array +0x30) that is not null gets 0x00631CA0 with (centre address, direction address).

## 17. Not in the material

### 17.1 0x00577E50 — copy with the last N characters removed

Not in the material, from the game alone. A method of the engine's fixed text type (36 bytes, copied as nine
words). It takes a hidden result pointer and a count, removed by the callee (ret 8). The kept length is the
text length minus the count, held to the range 0 to the full length; the whole 36 bytes are copied into a
local, a zero byte is written at the kept length, and the local is copied to the result.

## 18. Creating the internals

### 18.1 0x00578A10 — create the internals

Two arguments, removed by the callee (ret 8): the cut-scene character info (may be null) and a bool "was
suspended". Exception frame handler 0x00714810. In order:

1. The character type: the template's (+0xB4) value at +0x58 goes through 0x006683B0 and the result is stored
   at +0xB8.
2. The engine character is made by 0x00407430 (caller cleans up) with (this, template, info) and stored at
   +0x1AC.
3. If the template's load object (+0x30) is set, its use count goes up (0x005F7500).
4. The retargeting targets are written out in place on the engine's character animation (+0x178): position
   (+0x64..+0x6C) into +0x1CC..+0x1D4, facing (+0x54..+0x5C) into +0x1C0..+0x1C8.
5. If the requested fight node name (+0x134) is set: the master fight tree (engine +0x17C) gets 0x00435770
   with (the name at +0x134 by value, the name at +0x138 by value, the value at +0x13C). Then, if "was
   suspended" and the byte at +0x114 is set, ambient collision is turned off (0x005734F0 with 0).
6. The dialogue name: template +0x8C into +0xFC.
7. The intention is reset (0x00571000) and its motion direction set from the facing (0x00570890).
8. The bullet collision hierarchy is made sure of (0x00571710).
9. If the alert status is 0 (dead) and health is above 0, the alert status is set to 2 (0x00577040 with
   (2, 0)); otherwise it is set again to its own value (with (status, 0)). The second argument, 0, is a
   default the game pushes.
10. If not "was suspended": a scoped heap for allocator 9 is made on the stack; if callback 2 is defined,
    "OnStateCreated" is run with no extra text, else virtual slot +0x104; the scoped heap is undone.
11. The weapon from the weapon state (0x0058BA40 on +0x2AC): if mounted (virtual slot +0x138), §15.1 with its
    id (+0x10); else the weapon state's attach (0x0058E550 on +0x2AC).
12. If this is not the main character (or there is none), health is above 0 and the behaviour id (+0xD8) is
    nonzero: the time-slice manager (0x00514FC0) adds this NPC (0x005150F0).
13. If the info is null, not "was suspended" and there is a spawner (+0x90): its attribute
    "OnSpawnScriptCallback" (0x00444310 with (name, 0)) is read; if it is non-null and not empty, that script
    function is run with no extra text.
14. If the saved collision state (+0x11C) is not all ones, the engine restores it (0x00401D60 with (state, 1),
    the 1 being a default the game pushes) and +0x11C becomes all ones.
15. If the palette index (+0x418) is at least 0 and the engine's renderable handle (+0xAC) is set, 0x004632D0
    (caller cleans up) gets (handle, index).

There is no debug viewer call in the game.

## 19. What to check first when building

- §4.1: the vehicle case never stores a priority, and melee and default keep the old one.
- §2.1: the world-speed search uses a plain difference, not an absolute one, and runs only for speeds above 0.
- §12.1: the speed is only computed when the stick is not idle; the four angle bands and the static 0x00825A7C.
- §2.2, §8.1, §10.2, §13.1: the order of the sum terms in each dot product and squared length.
- §16.1 and §18.1: the many pieces written out in place (vehicle lookup, player test, retargeting, alert
  status default argument, restore-collision default argument).
- §5.2 and §7.2: destructors written out member by member rather than called.
