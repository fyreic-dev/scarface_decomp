// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/pddiBaseShader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 3 functions matched (33.33%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::pddiBaseShader::vfunc_03 (0x00652C20, 62 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::pddiBaseShader::vfunc_03 (Proto 0x0025DE60), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::pddiBaseShader::vfunc_03 (Proto 0x00652C20, 62 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00767D0C[];
extern "C" char DAT_00767D3C[];
extern "C" int DAT_00830A5C;
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class pddiBaseShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual pddiBaseShader* vfunc_03(int a1);
    void sub_0065C9D0();
};

pddiBaseShader* pddiBaseShader::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_00767D3C;
    if (DAT_00830A5C == (int)this) {
        DAT_00830A5C = 0;
    }
    *(int*)this = (int)DAT_00767D0C;
    sub_0065C9D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

