// verify: python portal/verify.py reports/to_submit/pc_004B4140.cpp --va 0x004B4140 --bin pc --match '??0Class_004B4140@@'
// bin: pc
// va: 0x004B4140
// what: Constructor: runs the base constructor 0x004AC9F0, stores the argument at +4, sets the vtable and clears +8 and +0xC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004AC9F0 { public: Class_004AC9F0(); virtual void vfunc_00(); };
struct Class_004B4140_P { int a, b; Class_004B4140_P() : a(0), b(0) {} };
class Class_004B4140 : public Class_004AC9F0 { public: Class_004B4140(int a1); virtual void vfunc_00(); int m_04; Class_004B4140_P m_08; };
Class_004B4140::Class_004B4140(int a1) : m_04(a1) {}
