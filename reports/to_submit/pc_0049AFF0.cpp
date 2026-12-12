// bin: pc
// va: 0x0049AFF0
// what: True when the object at +0x4C of the part at +4 exists and its kind at +0x24 is 3 or 4.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_0049AFF0_C { char pad[0x24]; int m_24; };
struct Class_0049AFF0_B { char pad[0x4C]; Class_0049AFF0_C* m_4C; };
struct Class_0049AFF0_A { int m_00; Class_0049AFF0_B* m_04; };
bool __cdecl sub_0049AFF0(Class_0049AFF0_A* a) { Class_0049AFF0_B* b = a->m_04; if (b->m_4C && (b->m_4C->m_24 == 3 || b->m_4C->m_24 == 4)) return true; return false; }
