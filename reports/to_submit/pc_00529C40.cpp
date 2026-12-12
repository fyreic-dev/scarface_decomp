// bin: pc
// va: 0x00529C40
// what: Returns a copy of the handle at +0x7D0 of the object at +0x2C of 0x0080AC04.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_0052C240 { public: Class_0052C240(const Class_0052C240& o); ~Class_0052C240(); short m_Id; };
struct Class_00529C40_B { char pad[0x7D0]; Class_0052C240 m_7D0; };
struct Class_00529C40_G { char pad[0x2C]; Class_00529C40_B* m_2C; };
extern "C" Class_00529C40_G* DAT_0080AC04;
Class_0052C240 __cdecl sub_00529C40() { return DAT_0080AC04->m_2C->m_7D0; }
