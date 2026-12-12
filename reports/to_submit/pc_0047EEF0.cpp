// bin: pc
// va: 0x0047EEF0
// what: Copies the text given into the buffer at +0x14 when it is not empty.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

#include <string.h>
class Class_0047EEF0 { public: void sub_0047EEF0(const char* s); char pad[0x14]; char m_14[32]; };
void Class_0047EEF0::sub_0047EEF0(const char* s) { if (s && *s) strcpy(m_14, s); }
