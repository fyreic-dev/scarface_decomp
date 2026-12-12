// bin: pc
// va: 0x0048D230
// what: Appends the node given at the end of the list that starts at +4.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_0048D230_N { int m_00; Class_0048D230_N* m_Next; };
class Class_0048D230 { public: void sub_0048D230(Class_0048D230_N* n); int m_00; Class_0048D230_N* m_Next; };
void Class_0048D230::sub_0048D230(Class_0048D230_N* n) { Class_0048D230_N* p = (Class_0048D230_N*)this; while (p->m_Next) p = p->m_Next; p->m_Next = n; }
