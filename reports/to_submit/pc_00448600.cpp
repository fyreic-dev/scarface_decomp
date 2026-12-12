// bin: pc
// va: 0x00448600
// what: Finds the entry with the id given (+0x14) in the list at +0x10; leaves the position in the iterator given and says whether it was found.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_00448600_E { char pad[0x14]; int m_14; };
class Class_00448600 { public: bool sub_00448600(int id, Class_00448600_E**& it); char pad[0x10]; Class_00448600_E** m_Begin; Class_00448600_E** m_End; };
bool Class_00448600::sub_00448600(int id, Class_00448600_E**& it) { for (it = m_Begin; it != m_End; ++it) if ((*it)->m_14 == id) return true; return false; }
