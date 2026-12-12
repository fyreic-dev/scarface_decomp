// bin: pc
// va: 0x00541C00
// what: True when the flag at +0x5C6 is set and the entry 0x0053FA50 finds has the id given at +4.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_00541C00_E { int m_00; int m_04; };
class Class_00541C00 { public: bool sub_00541C00(int id); Class_00541C00_E* sub_0053FA50(); char pad[0x5C6]; bool m_5C6; };
bool Class_00541C00::sub_00541C00(int id) { if (!m_5C6) return false; Class_00541C00_E* e = sub_0053FA50(); return e && e->m_04 == id; }
