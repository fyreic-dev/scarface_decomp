// bin: pc
// va: 0x005CD670
// what: Copies the stored number of bytes (+8) from the source given into the buffer at +0xC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

#include <string.h>
class TrackableMixes { public: virtual void vfunc_00(); virtual void vfunc_01(const void* src); int m_04; unsigned m_08; char m_0C[64]; };
void TrackableMixes::vfunc_01(const void* src) { memcpy(m_0C, src, m_08); }
