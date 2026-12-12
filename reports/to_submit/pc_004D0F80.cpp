// bin: pc
// va: 0x004D0F80
// what: When there is a target at +0x14, passes it, a1 and 1 - t/100 to 0x00462BD0.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

extern "C" void __cdecl sub_00462BD0(void* o, int a, float f);
class Class_004D0F80 { public: void sub_004D0F80(int a1, float t); char pad[0x14]; void* m_14; };
void Class_004D0F80::sub_004D0F80(int a1, float t) { if (m_14) sub_00462BD0(m_14, a1, 1.0f - t * 0.01f); }
