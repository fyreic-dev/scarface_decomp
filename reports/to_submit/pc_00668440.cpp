// bin: pc
// va: 0x00668440
// what: Constructor from text: the key 0x006DC230 gives for the text, or 0.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

extern "C" int __cdecl sub_006DC230(const char* s, int x);
class Class_00668440 { public: Class_00668440(const char* s); int m_00; };
Class_00668440::Class_00668440(const char* s) { m_00 = 0; m_00 = s ? sub_006DC230(s, 0) : 0; }
