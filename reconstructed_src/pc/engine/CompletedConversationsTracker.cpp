// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CompletedConversationsTracker.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CompletedConversationsTracker::vfunc_00 (0x004A17C0, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears every bit in the completed-conversations bit set at +0x0C.
// ============================================================================
// bin: pc
// va: 0x004A17C0
// what: Clears every bit in the completed-conversations bit set at +0x0C.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

#include <string.h>
struct Class_004A17C0_Bits { unsigned count; unsigned words[1]; };
class CompletedConversationsTracker {
public:
    virtual void vfunc_00();
    char pad[8];
    Class_004A17C0_Bits* m_0C;
};
void CompletedConversationsTracker::vfunc_00()
{
    Class_004A17C0_Bits* b = m_0C;
    unsigned n = (b->count + 31) >> 5;
    for (unsigned i = 0; i < n; i++) b->words[i] = 0;
}

// ============================================================================
// [VERIFIED] CompletedConversationsTracker::vfunc_01 (0x004A17E0, 33 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies the stored number of bytes (+8) from the source given into the buffer at +0xC.
// ============================================================================
// bin: pc
// va: 0x004A17E0
// what: Copies the stored number of bytes (+8) from the source given into the buffer at +0xC.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

#include <string.h>
class CompletedConversationsTracker { public: virtual void vfunc_00(); virtual void vfunc_01(const void* src); int m_04; unsigned m_08; void* m_0C; };
void CompletedConversationsTracker::vfunc_01(const void* src) { memcpy(m_0C, src, m_08); }

// ============================================================================
// [VERIFIED] CompletedConversationsTracker::vfunc_02 (0x004A1810, 33 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies the stored block of bytes to the destination buffer using the stored size.
// ============================================================================
// bin: pc
// va: 0x004A1810
// what: Copies the stored block of bytes to the destination buffer using the stored size.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_004A1810.cpp --va 0x004A1810 --bin pc --match 'sub_004A1810' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x0007F780 (sub_0007F780): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_004A1810 (0x0007F780, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl memcpy(void*, const void*, unsigned int);

class Class_004A1810
{
public:
    void sub_004A1810(int a1);
    char m_pad00[0x8];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

void Class_004A1810::sub_004A1810(int a1)
{
    memcpy((void*)a1, (const void*)m_Field0C, (unsigned int)m_Field08);
}

