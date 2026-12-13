// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TrackableMixes.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TrackableMixes::vfunc_01 (0x005CD670, 33 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies the stored number of bytes (+8) from the source given into the buffer at +0xC.
// ============================================================================
// bin: pc
// va: 0x005CD670
// what: Copies the stored number of bytes (+8) from the source given into the buffer at +0xC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

#include <string.h>
class TrackableMixes { public: virtual void vfunc_00(); virtual void vfunc_01(const void* src); int m_04; unsigned m_08; char m_0C[64]; };
void TrackableMixes::vfunc_01(const void* src) { memcpy(m_0C, src, m_08); }

// ============================================================================
// [VERIFIED] TrackableMixes::vfunc_02 (0x005CD6A0, 33 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies a stored block of bytes into the given destination.
// ============================================================================
// bin: pc
// va: 0x005CD6A0
// what: Copies a stored block of bytes into the given destination.
// tool: claude-haiku
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

class Class_005CD6A0
{
public:
    void sub_005CD6A0(void* dst);
    char m_pad00[0x8];
    unsigned int m_Field08;
    char m_Field0C[1];
};

void Class_005CD6A0::sub_005CD6A0(void* dst)
{
    memcpy(dst, m_Field0C, m_Field08);
}

