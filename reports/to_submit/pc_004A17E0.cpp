// bin: pc
// va: 0x004A17E0
// what: Copies the stored number of bytes (+8) from the source given into the buffer at +0xC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

#include <string.h>
class CompletedConversationsTracker { public: virtual void vfunc_00(); virtual void vfunc_01(const void* src); int m_04; unsigned m_08; void* m_0C; };
void CompletedConversationsTracker::vfunc_01(const void* src) { memcpy(m_0C, src, m_08); }
