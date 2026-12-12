// bin: pc
// va: 0x0054C020
// what: Stores a1 times 41 plus 14 at +0xFC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_0054C020 { public: void sub_0054C020(float a1); char pad[0xFC]; float m_FC; };
void Class_0054C020::sub_0054C020(float a1) { m_FC = a1 * 41.0f + 14.0f; }
