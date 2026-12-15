// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/COceanDecalDrawable.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::DecalPrimitive::COceanDecalDrawable::vfunc_02 (0x0046CE20, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Recomputes a table of twenty-five float entries by querying a manager for each one and adding a fixed offset.
// ============================================================================
// bin: pc
// va: 0x0046CE20
// what: Recomputes a table of twenty-five float entries by querying a manager for each one and adding a fixed offset.
// how: read
// tool: claude-haiku
// sub_0046CE20 (0x0046CE20, 54 bytes)

extern "C" float DAT_00730C8C;

class Mgr_0046CE20
{
public:
    float sub_00689710(int a1, int a2, int a3);
};

class Class_0046CE20
{
public:
    void sub_0046CE20();
    char m_pad00[0x8];
    Mgr_0046CE20* m_Field08; // +0x08
};

void Class_0046CE20::sub_0046CE20()
{
    char* esi = (char*)this + 0xc;
    int ebx = 25;
    do {
        *(float*)(esi + 4) = m_Field08->sub_00689710(*(int*)esi, *(int*)(esi + 8), 16) + DAT_00730C8C;
        esi += 12;
        ebx--;
    } while (ebx != 0);
}

// ============================================================================
// [VERIFIED] renderer::DecalPrimitive::COceanDecalDrawable::vfunc_00 (0x0046DDD0, 30 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::frontend::Text::vfunc_03 (Proto 0x00206FC0), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::DecalPrimitive::COceanDecalDrawable::vfunc_00 (Proto 0x0046DDD0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_0046D3A0(void);

namespace renderer { namespace DecalPrimitive {

class COceanDecalDrawable
{
public:
    virtual COceanDecalDrawable* vfunc_00(int a1);
};

COceanDecalDrawable* COceanDecalDrawable::vfunc_00(int a1)
{
    sub_0046D3A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

} }

