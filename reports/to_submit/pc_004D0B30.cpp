// bin: pc
// va: 0x004D0B30
// what: Passes the value to 0x004CD370 of the cover entry behind +0xC, when there is one.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004CD370 { public: void sub_004CD370(int v); };
struct Class_004D0B30_D { char pad[0x38]; };
struct Class_004D0B30_E : public Class_004D0B30_D, public Class_004CD370 {};
class Class_004D0B30 { public: bool sub_004D0B30(int v); char pad[0xC]; Class_004D0B30_E*** m_0C; };
bool Class_004D0B30::sub_004D0B30(int v) { Class_004CD370* c = (m_0C && *m_0C) ? **m_0C : 0; if (!c) return false; c->sub_004CD370(v); return true; }
