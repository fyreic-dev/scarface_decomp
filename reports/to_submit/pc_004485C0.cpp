// bin: pc
// va: 0x004485C0
// what: Finds the entry with the id given (+0x14) in the list at +0x00; leaves the position in the iterator given and says whether it was found.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004485C0_E { char pad[0x14]; int m_14; };
class Class_004485C0 { public: bool sub_004485C0(int id, Class_004485C0_E**& it); Class_004485C0_E** m_Begin; Class_004485C0_E** m_End; };
bool Class_004485C0::sub_004485C0(int id, Class_004485C0_E**& it) { for (it = m_Begin; it != m_End; ++it) if ((*it)->m_14 == id) return true; return false; }
