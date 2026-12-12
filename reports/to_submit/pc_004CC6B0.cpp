// bin: pc
// va: 0x004CC6B0
// what: Converts the speeds at +4 and +0xC from km/h to m/s into +0 and +8, and the angle at +0x20 from degrees to radians into +0x1C.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004CC6B0 { public: void sub_004CC6B0(); float m_00, m_04, m_08, m_0C; char pad[0xC]; float m_1C, m_20; };
void Class_004CC6B0::sub_004CC6B0() { m_00 = m_04 * 0.27777779f; m_08 = m_0C * 0.27777779f; m_1C = m_20 * 0.017453292f; }
