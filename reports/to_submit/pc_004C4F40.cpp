// bin: pc
// va: 0x004C4F40
// what: Converts the four angles at +0x1C, +0x24, +0x28 and +0x30 from degrees to radians into +0x18, +0x20, +0x2C and +0x34.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004C4F40 { public: void sub_004C4F40(); char pad[0x18]; float m_18, m_1C, m_20, m_24, m_28, m_2C, m_30, m_34; };
void Class_004C4F40::sub_004C4F40() { m_18 = m_1C * 0.017453292f; m_20 = m_24 * 0.017453292f; m_2C = m_28 * 0.017453292f; m_34 = m_30 * 0.017453292f; }
