// bin: pc
// va: 0x004F76A0
// what: Sets 0.5 at +0x28 and the word at +8 of the argument at +0x24 of the object at 0x00823508.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004F76A0_Arg { char pad[8]; int m_08; };
struct Class_004F76A0_G { char pad[0x24]; int m_24; float m_28; };
extern "C" Class_004F76A0_G* DAT_00823508;
int __cdecl sub_004F76A0(Class_004F76A0_Arg* a1) { int v = a1->m_08; Class_004F76A0_G* g = DAT_00823508; g->m_28 = 0.5f; g->m_24 = v; return v; }
