// verify: python portal/verify.py reports/to_submit/pc_004DB640.cpp --va 0x004DB640 --bin pc --match '??0Class_004DB640@@'
// bin: pc
// va: 0x004DB640
// what: Constructor: runs the base constructor 0x004D0350, sets the vtable and clears +4 to +0x10.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_004D0350 { public: Class_004D0350(); virtual void vfunc_00(); };
struct Class_004DB640_Q { int a, b, c, d; Class_004DB640_Q() : a(0), b(0), c(0), d(0) {} };
class Class_004DB640 : public Class_004D0350 { public: Class_004DB640(); virtual void vfunc_00(); Class_004DB640_Q m_04; };
Class_004DB640::Class_004DB640() {}
