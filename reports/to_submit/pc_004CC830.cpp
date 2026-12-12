// verify: python portal/verify.py reports/to_submit/pc_004CC830.cpp --va 0x004CC830 --bin pc --match '??0Class_004CC830@@'
// bin: pc
// va: 0x004CC830
// what: Constructor: sets the up vector (0, 1, 0) at +0 and the identity rotation (0, 0, 0, 1) at +0xC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004CC830_V { float x, y, z; Class_004CC830_V(float a, float b, float c) : x(a), y(b), z(c) {} };
struct Class_004CC830_Q { float x, y, z, w; Class_004CC830_Q() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {} };
class Class_004CC830 { public: Class_004CC830(); Class_004CC830_V m_Up; Class_004CC830_Q m_Rot; };
Class_004CC830::Class_004CC830() : m_Up(0.0f, 1.0f, 0.0f) {}
