// bin: pc
// va: 0x004E6AD0
// what: Raises the float at +0x14 to at least 1.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004E6AD0 { public: void sub_004E6AD0(); char pad[0x14]; float m_v; };
void Class_004E6AD0::sub_004E6AD0() { m_v = (1.0f < m_v) ? m_v : 1.0f; }
