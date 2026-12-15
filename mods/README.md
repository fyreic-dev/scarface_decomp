# Mods

The project's job is the decompilation, and that comes first. Since 10 December 2026 the project may
remake what an existing mod already does when it can do it better, with credit to that mod; until then
the mods below are the ones to use.

## Use these for the common fixes

* [GangstaPatch](https://github.com/GangstaTeam/GangstaPatch) (GangstaTeam): controller support, widescreen
  HUD, field of view, frame limit and many fixes.
* [SilentPatch for Scarface](https://silentsblog.com/mods/scarface/) (CookiePLMonster): start-up and
  rendering fixes.

Others are listed on [the site's game page](https://github.com/scarface-decomp/scarface_decomp/blob/main/docs/game.html).

## What is kept here

A mod belongs in this folder when the decompilation is what makes it possible, and it either does
something no existing mod does or does it better.

| Folder | What it is | State |
| :--- | :--- | :--- |
| [rumble](rumble) | Makes the game's own rumble reach Xbox pads (XInput) and DualShock 4 and DualSense pads (USB). The game only offers it to DirectInput force feedback. | Built and tested without the game (10 December 2026). Not yet tried in the game or on a pad. |
| [draw_distance](draw_distance) | Draws objects beyond the game's own "Far" setting, and (second part) lets cars and pedestrians appear and stay farther out. | Parked. Not yet seen working in the game. |
| [MOD_LEADS.md](MOD_LEADS.md) | What the PC game's own code and scripts offer a mod: the developers' debug menu, a PS2 look, field of view by camera mode, the three draw-distance tables, shadows, and the catalogue of every script field. | A list of leads (10 December 2026). Nothing built or run yet. |
| [MORE_MAP_SPEC.md](MORE_MAP_SPEC.md) | What the game's code allows for keeping more of the map loaded, and what a mod would have to change. | A specification only. Parked until the world streamer is decompiled. |

A test plug-in with field-of-view, fog and ambient-light switches was removed on 4 December 2026: the
field of view is in GangstaPatch, and the rest was for testing only. Its source is in the repository's
history.

## What the test plug-in found (kept, because the decompilation needs it)

Read from the PC game's code (1.00.2). The functions named here are not matched yet.

* **Why more of the map cannot simply be kept loaded.** The world streamer loads a map package only when
  its slot group has a free slot (`0x004B7F70` answers "none" when the group is full; `0x004B7020` then
  leaves the package waiting). The groups are the stream graph's slots (`Global_S`, `Global_D`,
  `Region_S`, `Region_D`, `Shell`, `Detail`, `ZoneAnimation`: [FORMATS.md](../docs/FORMATS.md#the-stream-graph)).
  A group's slot count is the byte at +0x52, set by `0x004B7FB0`; the functions that mark, load and unload
  (`0x004B8850`, `0x004B8680`) step three packages per group. No trigger in the game's stream graph asks
  for more than three shells or two detail packages. Skipping the unload fills the slots and the next area
  never loads (tried in the game on 2 December 2026). Seeing more of the city in full detail needs more
  slots per group, then a wider culling test, then fixes for objects whose bounds are wrong.
* **A crash with many different models on screen.** The function that hands out a slot for an instanced
  model (`0x004B0250`) never checks its free list (103 entries, set up by `0x004B1220`).

Function names used in the removed plug-in's notes followed the 2003 Hit & Run reference pack
(`hnr-src-2003`), which the project withdrew on 15 December 2026 ([PROVENANCE.md](../docs/PROVENANCE.md)).
