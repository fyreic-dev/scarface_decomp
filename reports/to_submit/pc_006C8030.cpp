// verify: python portal/verify.py reports/to_submit/pc_006C8030.cpp --va 0x006C8030 --bin pc --match '?sub_006C8030@'
// bin: pc
// va: 0x006C8030
// what: Clears the four vectors at +0x4C, +0x58, +0x64 and +0x70 and flag bit 1 at +0.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_006C8030_V { float x, y, z; void Zero() { x = y = z = 0.0f; } };
class Class_006C8030 { public: void sub_006C8030(); unsigned char m_b0 : 1; unsigned char m_b1 : 1; char pad[0x4B]; Class_006C8030_V m_4C, m_58, m_64, m_70; };
void Class_006C8030::sub_006C8030() { m_64.Zero(); m_70.Zero(); m_b1 = 0; m_4C.Zero(); m_58.Zero(); }
