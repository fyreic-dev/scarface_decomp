// bin: pc
// va: 0x004CD230
// what: Raises the float at +0xC to at least the one at +8 plus 0.01.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004CD230 { public: void sub_004CD230(); char pad[8]; float m_08; float m_0C; };
void Class_004CD230::sub_004CD230() { m_0C = (m_08 + 0.01f > m_0C) ? m_08 + 0.01f : m_0C; }
