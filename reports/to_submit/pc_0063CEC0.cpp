// bin: pc
// va: 0x0063CEC0
// what: Adds one to the count at +0x10 of the object at +0x44 and appends the 12-byte value given at the write pointer +0x28.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_0063CEC0_V { int a, b, c; };
struct Class_0063CEC0_C { char pad[0x10]; short m_10; };
class Class_0063CEC0 { public: void sub_0063CEC0(int a1, const Class_0063CEC0_V& v); char pad[0x28]; Class_0063CEC0_V* m_28; char pad2[0x18]; Class_0063CEC0_C* m_44; };
void Class_0063CEC0::sub_0063CEC0(int a1, const Class_0063CEC0_V& v) { m_44->m_10++; *m_28++ = v; }
