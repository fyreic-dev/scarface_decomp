// bin: pc
// va: 0x004B4410
// what: Returns the byte at 0x007C68A4 plus 15, added as 5 then 10.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

extern char DAT_007C68A4;
char sub_004B4410() { return (char)(DAT_007C68A4 + 5) + 10; }
