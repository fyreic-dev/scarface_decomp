// verify: python portal/verify.py reports/to_submit/pc_005C2420.cpp --va 0x005C2420 --bin pc --match '??0Class_005C2420@@'
// bin: pc
// va: 0x005C2420
// what: Constructor: runs the base constructor 0x005A37D0, sets the vtable, clears +8 to +0x10 and sets +0x14 to 1.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_005A37D0 { public: Class_005A37D0(); virtual void vfunc_00(); int m_04; };
struct Class_005C2420_V { int a, b, c; Class_005C2420_V() : a(0), b(0), c(0) {} };
class Class_005C2420 : public Class_005A37D0 { public: Class_005C2420(); virtual void vfunc_00(); Class_005C2420_V m_08; float m_14; };
Class_005C2420::Class_005C2420() : m_14(1.0f) {}
