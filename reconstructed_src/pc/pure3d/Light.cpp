// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Light.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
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
// [VERIFIED] pure3d::Light::vfunc_08 (0x00688BF0, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Frees the light's hardware slot.
// ============================================================================
// bin: pc
// va: 0x00688BF0
// what: Frees the light's hardware slot.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00688BF0.cpp --va 0x00688BF0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match '?Deactivate@' --size 41

// origin-what: Frees the light's hardware slot.
// origin-tool: the portal's starter code, named by claude-fable-5-2

// pure3d::Light::Deactivate (PC 0x00688BF0, 41 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void Deactivate()`). The argument and member types below are stand-ins read from
// this function's own instructions, not that declaration's.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void Deactivate();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual int vfunc_46(int, int);
};

extern "C" int DAT_00831684;

namespace pure3d {

class Light {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int Deactivate();
    char m_pad04[0x8];
    bool m_Field0C; // +0x0C
    char m_pad0D[0x17];
    int m_Field24; // +0x24
};

int Light::Deactivate() {
    int value;

    value = m_Field24;
    if (value != -1) {
        value = ((Object *)DAT_00831684)->vfunc_46(value, 0);
        m_Field0C = false;
        m_Field24 = -1;
    }
    return value;
}

} // namespace pure3d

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

