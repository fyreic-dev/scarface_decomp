// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StrConstNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StrConstNode::vfunc_03 (0x0048FB20, 118 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles a mode argument by storing computed and looked-up values in fields, returning zero for mode zero and three otherwise.
// ============================================================================
// bin: pc
// va: 0x0048FB20
// what: Handles a mode argument by storing computed and looked-up values in fields, returning zero for mode zero and three otherwise.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" int DAT_00815170;
extern "C" int DAT_00815060;
extern "C" float __cdecl sub_0048A340(int, int, int, int);

class Glob_0048FB20
{
public:
    int sub_0048F890(int a, int b, unsigned char c);
    int sub_0048D180(float a);
};

class Class_0048FB20
{
public:
    int sub_0048FB20(int a1);
    char m_pad00[0x8];
    int m_Field08;
    int m_Field0C;
    int m_Field10;
    float m_Field14;
    int m_Field18;
    unsigned char m_Field1C;
};

int Class_0048FB20::sub_0048FB20(int a1)
{
    if (a1 == 3) {
        m_Field18 = ((Glob_0048FB20*)DAT_00815170)->sub_0048F890(m_Field10, 1, m_Field1C);
        return a1;
    }
    if (a1 == 0) {
        return 0;
    }
    m_Field14 = sub_0048A340(m_Field10, m_Field08, m_Field0C, 1);
    if (a1 == 2) {
        m_Field18 = ((Glob_0048FB20*)DAT_00815060)->sub_0048D180(m_Field14);
    }
    return 3;
}

