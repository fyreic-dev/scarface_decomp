// bin: pc
// va: 0x004DDAB0
// what: Copies the 24-byte block given to +0x7C and runs 0x006C7B30.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004DDAB0_B { int v[6]; };
class Class_004DDAB0 { public: void sub_004DDAB0(const Class_004DDAB0_B& b); void sub_006C7B30(); char pad[0x7C]; Class_004DDAB0_B m_7C; };
void Class_004DDAB0::sub_004DDAB0(const Class_004DDAB0_B& b) { m_7C = b; sub_006C7B30(); }
