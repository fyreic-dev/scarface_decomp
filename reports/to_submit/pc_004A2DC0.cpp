// verify: python portal/verify.py reports/to_submit/pc_004A2DC0.cpp --va 0x004A2DC0 --bin pc --match '?sub_004A2DC0@'
// bin: pc
// va: 0x004A2DC0
// what: Sets or clears bit i in the bit set at +0xC of the object 0x004A2C20 returns.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

struct Class_004A2DC0_B { unsigned m_Count; unsigned m_Words[1]; void Set(unsigned i, bool on) { if (on) m_Words[i >> 5] |= 1 << (i & 31); else m_Words[i >> 5] &= ~(1 << (i & 31)); } };
struct Class_004A2DC0_O { char pad[0xC]; Class_004A2DC0_B* m_0C; };
extern "C" Class_004A2DC0_O* __cdecl sub_004A2C20();
void __cdecl sub_004A2DC0(unsigned i, bool on) { sub_004A2C20()->m_0C->Set(i, on); }
