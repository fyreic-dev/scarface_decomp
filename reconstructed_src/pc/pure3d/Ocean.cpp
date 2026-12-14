// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Ocean.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Ocean::vfunc_03 (0x00689BC0, 81 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Releases two buffers and a held object, clears a global, and frees the object itself when the low flag bit is set.
// ============================================================================
// bin: pc
// va: 0x00689BC0
// what: Releases two buffers and a held object, clears a global, and frees the object itself when the low flag bit is set.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00689BC0.cpp --va 0x00689BC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@Ocean@pure3d@@|vfunc_03@Ocean@pure3d@' --size 81

// Same machine code as sub_00218050 (Proto 0x00218050), which was matched first;
// its addresses and names were swapped for this function's.
// sub_00689BC0 (Proto 0x00689BC0, 81 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00(int);
};

extern "C" char DAT_0073523C[];
extern "C" char DAT_0076A2DC[];
extern "C" int DAT_00859BA8;
extern "C" void __cdecl OperatorDelete(int);

class Class_00689BC0
{
public:
    Class_00689BC0* sub_00689BC0(int a1);
    int m_Field00; // +0x00
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

Class_00689BC0* Class_00689BC0::sub_00689BC0(int a1)
{
    int value;

    m_Field00 = (int)DAT_0076A2DC;
    OperatorDelete(m_Field08);
    OperatorDelete(m_Field0C);
    value = m_Field10;
    if (m_Field10) {
        ((Object*)value)->vfunc_00(1);
    }
    DAT_00859BA8 = 0;
    m_Field00 = (int)DAT_0073523C;
    if (a1 & 1) {
        OperatorDelete((int)this);
    }
    return this;
}

