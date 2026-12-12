// bin: pc
// va: 0x00440FB0
// what: Marks the manager started, stores the game clock at +0x30 of 0x0080AC04 as a float at +0x14, and runs 0x0043FF70 on the object at +4.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_0043FF70 { public: void sub_0043FF70(); };
struct Class_00440FB0_G { char pad[0x30]; unsigned m_30; };
extern "C" Class_00440FB0_G* DAT_0080AC04;
class Class_00440FB0 { public: void sub_00440FB0(); int m_00; Class_0043FF70* m_04; char pad[0xC]; float m_14; char p2[0x10]; bool m_28; };
void Class_00440FB0::sub_00440FB0() { m_28 = true; m_14 = (float)DAT_0080AC04->m_30; if (m_04) m_04->sub_0043FF70(); }
