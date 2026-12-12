// bin: pc
// va: 0x00541520
// what: Stores the value given at +0x5C4, capped at 127 unless it is -1.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_00541520 { public: void sub_00541520(int v); char pad[0x5C4]; char m_5C4; };
void Class_00541520::sub_00541520(int v) { if (v == -1) { m_5C4 = (char)v; return; } if ((unsigned)v > 127) v = 127; m_5C4 = (char)v; }
