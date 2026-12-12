// verify: python portal/verify.py reports/to_submit/pc_004E6DF0.cpp --va 0x004E6DF0 --bin pc --match '??0Class_004E6DF0@@'
// bin: pc
// va: 0x004E6DF0
// what: Constructor: clears +0 to +8 and sets the two records at +0xC and +0x1C to 0, -1, 0, false.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004E6DF0_R { int a; float b; int c; bool d; Class_004E6DF0_R() : a(0), b(-1.0f), c(0), d(false) {} };
class Class_004E6DF0 { public: Class_004E6DF0(); int m_00, m_04, m_08; Class_004E6DF0_R m_0C, m_1C; };
Class_004E6DF0::Class_004E6DF0() : m_00(0), m_04(0), m_08(0) {}
