// bin: pc
// va: 0x0066BEE0
// what: Stores the two values at +0x100 and +0x101 and copies the second into flag bit 1 at +0xFC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_0066BEE0 { public: void sub_0066BEE0(char a, bool b); char pad[0xFC]; unsigned char m_b0 : 1; unsigned char m_b1 : 1; char pad2[3]; char m_100; bool m_101; };
void Class_0066BEE0::sub_0066BEE0(char a, bool b) { m_100 = a; m_101 = b; m_b1 = b; }
