// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Light.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Light::vfunc_07 (0x00688BD0, 24 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Light::vfunc_07 (Proto 0x00217A90), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Light::vfunc_07 (Proto 0x00688BD0, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Light
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11(int);
    char m_pad04[0x8];
    bool m_Field0C; // +0x0C
    char m_pad0D[0x17];
    int m_Field24; // +0x24
};

void Light::vfunc_07(int a1)
{
    m_Field0C = true;
    m_Field24 = a1;
    a1 = 1;
    vfunc_11(a1);
}

}

// ============================================================================
// [VERIFIED] pure3d::Light::vfunc_10 (0x00688C40, 25 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Light::vfunc_10 (Proto 0x00219F30), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Light::vfunc_10 (Proto 0x00688C40, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Light
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09(int, int, int);
    virtual void vfunc_10(int a1);
};

void Light::vfunc_10(int a1)
{
    vfunc_09(*(int*)a1, *(int*)(a1 + 4), *(int*)(a1 + 8));
}

}

// ============================================================================
// [VERIFIED] pure3d::Light::vfunc_09 (0x00688C60, 24 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Light::vfunc_09 (Proto 0x00217B00), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Light::vfunc_09 (Proto 0x00688C60, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Light
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual int vfunc_09(int a1, int a2, int a3);
    char m_pad04[0x14];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
    int m_Field20; // +0x20
};

int Light::vfunc_09(int a1, int a2, int a3)
{
    m_Field18 = a1;
    m_Field1C = a2;
    m_Field20 = a3;
    return a3;
}

}

// ============================================================================
// [VERIFIED] pure3d::Light::vfunc_03 (0x00688D40, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LOSManager::LOSManagerFlowClient::vfunc_00 (0x000179C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Light::vfunc_03 (0x00688D40, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0076A15C[];
extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_0043D6E0(void);

namespace pure3d {

class Light
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Light* vfunc_03(int a1);
};

Light* Light::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076A15C;
    sub_0043D6E0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

