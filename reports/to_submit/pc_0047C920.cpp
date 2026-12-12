// bin: pc
// va: 0x0047C920
// what: Returns the index of the value given in the 256-entry table at 0x008118D8, or -1.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

extern "C" int DAT_008118D8[256];
short __cdecl sub_0047C920(int v) { short i = 0; for (int* p = DAT_008118D8; p < DAT_008118D8 + 256; p++, i++) if (v == *p) return i; return -1; }
