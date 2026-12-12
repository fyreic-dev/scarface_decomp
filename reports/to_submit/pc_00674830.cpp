// verify: python portal/verify.py reports/to_submit/pc_00674830.cpp --va 0x00674830 --bin pc --match '?sub_00674830@'
// bin: pc
// va: 0x00674830
// what: Stores the whole-number point given as floats in slot i of the point table at +0x34.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_00674830_P { float x, y; Class_00674830_P() {} Class_00674830_P(float a, float b) : x(a), y(b) {} };
class Class_00674830 { public: void sub_00674830(int i, int x, int y); char pad[0x34]; Class_00674830_P m_34[8]; };
void Class_00674830::sub_00674830(int i, int x, int y) { m_34[i] = Class_00674830_P((float)x, (float)y); }
