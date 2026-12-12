// bin: pc
// va: 0x004F1C10
// what: Total of the seven pause counters at 0x007BE330 to 0x007BE348.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

extern "C" int DAT_007BE330, DAT_007BE334, DAT_007BE338, DAT_007BE33C, DAT_007BE340, DAT_007BE344, DAT_007BE348;
int __cdecl sub_004F1C10() { return DAT_007BE330 + DAT_007BE334 + DAT_007BE33C + DAT_007BE340 + DAT_007BE338 + DAT_007BE344 + DAT_007BE348; }
