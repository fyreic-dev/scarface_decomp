// bin: pc
// va: 0x00521720
// what: Calls 0x005212A0 with a strength of 1 (mode 1) or 0.5 and a time of 2500 ms (when +0x60 is set) or 1500 ms.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_00521720 { public: void sub_00521720(); void sub_005212A0(float s, int ms); char pad[0x50]; int m_50; char p[0xC]; int m_60; };
void Class_00521720::sub_00521720() { float s = 1.0f; if (m_50 != 1) s = 0.5f; sub_005212A0(s, m_60 ? 2500 : 1500); }
