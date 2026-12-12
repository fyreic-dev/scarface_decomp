// bin: pc
// va: 0x004CDBC0
// what: Converts the speed at +0 to m/s at +4, raises the limit at +8 to at least speed + 0.1, and stores it in m/s at +0xC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004CDBC0 { public: void sub_004CDBC0(); float m_00, m_04, m_08, m_0C; };
void Class_004CDBC0::sub_004CDBC0() { m_04 = m_00 * 0.27777779f; float v = m_00 + 0.1f; m_08 = (v > m_08) ? v : m_08; m_0C = m_08 * 0.27777779f; }
