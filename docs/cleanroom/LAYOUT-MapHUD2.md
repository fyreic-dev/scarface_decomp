# LAYOUT: `MapHUD2`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source in the copy kept on the contributor's own
computer; this page used the header and source of the map HUD element. Every offset, value and slot below
was read from the game, not from the copy.
**Checked against:** the PC 1.00.2 game's own code.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration only. Five open functions are described in
[SPEC-090](SPEC-090-map-hud-relink-update-camera-icons-and-maxi-map.md); slot 31 is in SPEC-050.

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **What it is:** the HUD element that owns the mini map in the corner and the full-screen "maxi" map: it
  aims the map camera, turns the player and north icons, runs the open and close transitions, and shows the
  name of the place under the cross-hairs.
* **Bases**, from the game's type information: `HUDElement2` at +0x00 (it in turn: `ScriptObject`,
  `ConsoleObject`, at 0). One table, 0x0074F01C.
* **Size:** 0x178 (376) bytes. `reports/pc_class_sizes.json` agrees (one allocation site).
* **Constructor** 0x005A98B0: a name and an allocator, `ret 8`, no exception frame. It runs
  `HUDElement2::HUDElement2`, stores the starting values of §3 in rising order of offset (with the table
  stored after +0xB8, and +0x150 stored after +0x174), then stores `this` in the class's instance pointer
  at 0x00827514, then +0x16C = 0 and +0x168 = −1.
* **Class record:** `MapHUD2::GetClassRep` (0x005A9A40). Scalar deleting destructor 0x005AB7E0.

## 2. Members used from the base

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x4C | pointer | the restore-data record (SPEC-050) |
| +0x60 | flag byte | bit 0x01: the element updates. In other elements bit 0x08 is "active" (read on the teleport HUD element in SPEC-090 §4) |

## 3. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x64 | 4 | `pure3d::VectorCamera` pointer | the map camera | null |
| +0x68 | 4 | front-end sprite pointer | the player's direction icon ("TonyDirection") | null |
| +0x6C | 4 | front-end sprite pointer | the north icon ("DL_NorthIcon") | null |
| +0x70 | 4 | front-end box pointer | the map backing ("HUDMapBacking") | null |
| +0x74 | 4 | front-end 3D-object pointer | the map geometry holder ("MP_TB") | null |
| +0x78 | 4 | front-end text pointer | the place-name text ("MapDescriptorTxt") | null |
| +0x7C | 4 | front-end rounded-rectangle pointer | the place-name backing ("DL_MapDescriptorBack") | null |
| +0x80 | 4 | front-end sprite pointer | the map circle ("DL_map circle") | null |
| +0x84 | 4 | `BehaviourAnimPulse` pointer | the pulse on the map circle | null |
| +0x88 | 2 | short | map rectangle: x | 0 |
| +0x8A | 2 | short | map rectangle: y | 0 |
| +0x8C | 2 | short | map rectangle: width | 0 |
| +0x8E | 2 | short | map rectangle: height | 0 |
| +0x90 | 2 | short | focal centre x | 0 |
| +0x92 | 2 | short | focal centre y | 0 |
| +0x94 | 4 | pointer | the maxi map's action map (the object named "MaxiMapActionMap") | null |
| +0x98 | 4 | `int` | transition: 0 none, 1 opening, 2 closing | 0 |
| +0x9C | 4 | `int` | mode: 0 mini map, 1 maxi map | 0 |
| +0xA0 | 4 | `int` | cross-hair alignment: 0 centre, 1 right, 2 top right | 1 |
| +0xA4 | 4 | `int` | the alignment before | 1 |
| +0xA8 | 4 | pointer | the fade behaviour of the place name | null |
| +0xAC | 4 | pointer | the scale behaviour of the transition | null |
| +0xB0 | 4 | pointer | the translate behaviour of the transition | null |
| +0xB4 | 4 | pointer | the group of front-end objects that scales | null |
| +0xB8 | 4 | pointer | the group that fades | null |
| +0xBC | 12 | three floats | the player's position | (0, 0, 0) |
| +0xC8 | 12 | three floats | the player's direction | (1, 0, 0) |
| +0xD4 | 12 | three floats | the camera's position | (0, 0, 0) |
| +0xE0 | 12 | three floats | the camera's direction | (1, 0, 0) |
| +0xEC | 36 | three vectors | the maxi map's constraint centres | not written |
| +0x110 | 12 | three floats | where the camera is blending to | (0, 0, 0) |
| +0x11C | 12 | three floats | the constraint radii | not written |
| +0x128 | 4 | float | least zoom height | 0 |
| +0x12C | 4 | float | greatest zoom height | 0 |
| +0x130 | 4 | float | least camera height indoors | not written |
| +0x134 | 4 | float | greatest camera height indoors | not written |
| +0x138 | 4 | float | least camera height on foot or in a car | not written |
| +0x13C | 4 | float | greatest camera height on foot or in a car | not written |
| +0x140 | 4 | float | least camera height in a boat | not written |
| +0x144 | 4 | float | greatest camera height in a boat | not written |
| +0x148 | 4 | float | panning scale | 0 |
| +0x14C | 1 | bool | north is up | false |
| +0x150 | 4 | float | the camera's current height | 200.0 |
| +0x154 | 4 | float | blend progress | not written |
| +0x158 | 4 | float | blend step added per update | 0 |
| +0x15C | 4 | float | blend factor | 0 |
| +0x160 | 1 | bool | a camera blend is running | false |
| +0x161 | 1 | bool | input is allowed | false |
| +0x162 | 1 | bool | the mini map is shown in a modal screen | false |
| +0x163 | 1 | bool | the legend is shown | false |
| +0x164 | 1 | bool | the legend may be shown | false |
| +0x165 | 1 | bool | focus on the player (toggles) | false |
| +0x168 | 4 | `int` | event to post when the map has opened; −1 none | −1 |
| +0x16C | 4 | `int` | that event's parameter | 0 |
| +0x170 | 4 | character pointer | script text to run when the map has closed (owned) | null |
| +0x174 | 4 | character pointer | the place name shown last | null |

## 4. Virtual table (0x0074F01C)

Slots this class fills itself:

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 0 | 0x005A9A40 | `GetClassRep` | matched |
| 1 | 0x005AB7E0 | scalar deleting destructor | matched |
| 4 | 0x005D9D90 | | matched |
| 29 | 0x005A9B20 | relink the front-end resources | open, SPEC-090 §1 |
| 30 | 0x005A9080 | | matched |
| 31 | 0x005A9090 | make the restore data (SPEC-050) | matched |
| 37 | 0x005A8C70 | | matched |
| 54 | 0x005ABE60 | update the element | open, SPEC-090 §5 |

Slots of the base this class calls on itself: +0x84 (slot 33) pauses the game, with a reason text and a
float; +0x88 (slot 34) unpauses it.
