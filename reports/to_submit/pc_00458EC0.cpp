// bin: pc
// va: 0x00458EC0
// what: Sets flag bit 0 at +0x1C; when 0x008108A0 exists and bit 1 is set but bit 0 is not, hands itself to it (0x00458A20) and clears bit 1.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_00458EC0;
class Class_00458A20 { public: void sub_00458A20(Class_00458EC0* o); };
extern "C" Class_00458A20* DAT_008108A0;
class Class_00458EC0 { public: void sub_00458EC0(bool on); char pad[0x1C]; unsigned char m_b0 : 1; unsigned char m_b1 : 1; };
void Class_00458EC0::sub_00458EC0(bool on) { m_b0 = on; if (DAT_008108A0 && m_b1 && !m_b0) { DAT_008108A0->sub_00458A20(this); m_b1 = 0; } }
