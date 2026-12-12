// bin: pc
// va: 0x004AD8D0
// what: When +0xD8 is set, calls 0x004ACEE0 with whether both flag bits 6 and 7 at +0x150 are set.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004AD8D0 { public: void sub_004AD8D0(); void sub_004ACEE0(bool b); char pad[0xD8]; int m_D8; char pad2[0x74]; unsigned char m_150; };
void Class_004AD8D0::sub_004AD8D0() { if (m_D8) { bool b = (m_150 & 0x40) && (m_150 & 0x80); sub_004ACEE0(b); } }
