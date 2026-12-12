// verify: python portal/verify.py reports/to_submit/pc_004DB710.cpp --va 0x004DB710 --bin pc --match '?sub_004DB710@'
// bin: pc
// va: 0x004DB710
// what: Clears the three vectors at +0x10, +0x1C and +0x28, sets the flag at +4, then calls 0x004DAA50 with 0.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004DB710_V { float x, y, z; void Zero() { x = y = z = 0.0f; } };
class Class_004DB710 { public: void sub_004DB710(); void sub_004DAA50(int a); int m_00; bool m_04; char pad[0xB]; Class_004DB710_V m_10, m_1C, m_28; };
void Class_004DB710::sub_004DB710() { m_10.Zero(); m_1C.Zero(); m_28.x = 0.0f; m_28.y = 0.0f; m_28.z = 0.0f; m_04 = true; sub_004DAA50(0); }
