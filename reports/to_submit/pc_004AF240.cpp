// verify: python portal/verify.py reports/to_submit/pc_004AF240.cpp --va 0x004AF240 --bin pc --match '??0Class_004AF240@@'
// bin: pc
// va: 0x004AF240
// what: Constructor: stores the value given at +0 and sets the two ranges at +4 and +0xA to -1, 0, 0x3FF.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004AF240_R { short a, b, c; Class_004AF240_R() : a(-1), b(0), c(0x3FF) {} };
class Class_004AF240 { public: Class_004AF240(int v); int m_00; Class_004AF240_R m_04[2]; };
Class_004AF240::Class_004AF240(int v) : m_00(v) {}
