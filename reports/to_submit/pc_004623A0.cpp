// bin: pc
// va: 0x004623A0
// what: The scale at +0x78 of the matching model given, divided by 1000, or 0 when it does not match.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004623A0_M { char pad[0x64]; int m_64; char pad2[0x10]; float m_78; };
struct Class_004623A0_A { int m_00; Class_004623A0_M* m_04; int m_08; };
float __cdecl sub_004623A0(Class_004623A0_A* a) { Class_004623A0_M* m = (a && a->m_04 && a->m_04->m_64 == a->m_08) ? a->m_04 : 0; if (!m) return 0.0f; return m->m_78 * 0.001f; }
