// bin: pc
// va: 0x004AC050
// what: Keeps the value at +0x1C above the one at +0x18: when it is not, sets it to +0x18 plus 0.1.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004AC050 { public: void sub_004AC050(); char pad[0x18]; float m_18; float m_1C; };
void Class_004AC050::sub_004AC050() { if (m_1C <= m_18) m_1C = m_18 + 0.1f; }
