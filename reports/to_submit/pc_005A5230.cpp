// bin: pc
// va: 0x005A5230
// what: True when flag bit 7 at +0x59 is set and the object at 0x00822AF8 exists and its 0x004E87C0 says yes.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004E87C0 { public: bool sub_004E87C0(); };
extern "C" Class_004E87C0* DAT_00822AF8;
class Class_005A5230 { public: bool sub_005A5230(); char pad[0x59]; unsigned char m_pad : 7; unsigned char m_On : 1; };
bool Class_005A5230::sub_005A5230() { if (m_On) return DAT_00822AF8 && DAT_00822AF8->sub_004E87C0(); return false; }
