// bin: pc
// va: 0x00434D50
// what: Returns a copy of the member at +0x138.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class Class_00668370 { public: Class_00668370(const Class_00668370& o); ~Class_00668370(); int m_00; };
class Class_00434D50 { public: Class_00668370 sub_00434D50(); char pad[0x138]; Class_00668370 m_138; };
Class_00668370 Class_00434D50::sub_00434D50() { return m_138; }
