// bin: pc
// va: 0x00611DC0
// what: Returns the aim position at +0xF4, updating it first (0x00611970) when the flag at +0x145 is set.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_00611DC0_V { float x, y, z; };
class Class_00611DC0 { public: Class_00611DC0_V sub_00611DC0(); void sub_00611970(); char pad[0xF4]; Class_00611DC0_V m_F4; char p2[0x45]; bool m_145; };
Class_00611DC0_V Class_00611DC0::sub_00611DC0() { if (m_145) sub_00611970(); return m_F4; }
