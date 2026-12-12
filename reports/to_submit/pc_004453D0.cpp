// bin: pc
// va: 0x004453D0
// what: Adds the entry for the name given (interned with 0x00498B10) with a2 and the text (or an empty string) through 0x00444EA0.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

namespace _StringTable { int __cdecl insert(const char* str, int flag); };
class Class_004453D0 { public: bool sub_004453D0(const char* name, int a2, const char* text); void sub_00444EA0(int id, int a2, const char* text); };
bool Class_004453D0::sub_004453D0(const char* name, int a2, const char* text) { if (!text) text = ""; sub_00444EA0(_StringTable::insert(name, 0), a2, text); return true; }
