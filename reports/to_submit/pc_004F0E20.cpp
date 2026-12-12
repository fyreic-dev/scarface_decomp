// bin: pc
// va: 0x004F0E20
// what: Reads the save state: 2 sets the flag at +0xC, 4 clears the flags at +0xC and +0x34.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_005DACC0 { public: int sub_005DACC0(); };
extern "C" Class_005DACC0* __stdcall sub_005D9BA0(int a);
class Class_004F0E20 { public: void sub_004F0E20(); char pad[0xC]; bool m_0C; char pad2[0x27]; bool m_34; };
void Class_004F0E20::sub_004F0E20() { switch (sub_005D9BA0(0)->sub_005DACC0()) { case 2: m_0C = true; break; case 4: m_0C = false; m_34 = false; break; } }
