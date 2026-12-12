// bin: pc
// va: 0x004AEDF0
// what: The level in bits 22-25 of the word at +0x10 of the object given, divided by 15; 1 when it is 0.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004AEDF0_O { char pad[0x10]; unsigned m_lo : 22; unsigned m_Level : 4; };
class Class_004AEDF0 { public: float sub_004AEDF0(Class_004AEDF0_O* o); };
float Class_004AEDF0::sub_004AEDF0(Class_004AEDF0_O* o) { if (o->m_Level == 0) return 1.0f; int k = o->m_Level; return k * 0.06666667f; }
