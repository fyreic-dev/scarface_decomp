// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/ContentStream.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::ContentStream::vfunc_00 (0x006EDE70, 45 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: om::ContentStream's deleting destructor: destroys the object, frees its memory when asked (flag bit 0), and returns it.
// ============================================================================
// bin: pc
// va: 0x006EDE70
// what: om::ContentStream's deleting destructor: destroys the object, frees its memory when asked (flag bit 0), and returns it.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006EDE70.cpp --va 0x006EDE70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@ContentStream@om@@|vfunc_00@ContentStream@om@' --size 45

// Same machine code as om::ContentStream::vfunc_00 (Proto 0x00293E50), which was matched first;
// its addresses and names were swapped for this function's.
// om::ContentStream::vfunc_00 (Proto 0x006EDE70, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_0073C2A8[];
extern "C" char DAT_00772678[];
extern "C" void __cdecl sub_0043CE70(int);

namespace om {

class ContentStream
{
public:
    virtual ContentStream* vfunc_00(int a1);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

ContentStream* ContentStream::vfunc_00(int a1)
{
    int value;

    value = m_Field20;
    *(int*)this = (int)DAT_00772678;
    ((Object*)value)->vfunc_01();
    *(int*)this = (int)DAT_0073C2A8;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

