// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LightingObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LightingObject::vfunc_00 (0x005EAAC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// LightingObject::vfunc_00 (0x005EAAC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AFE8[];

class LightingObject
{
public:
    virtual void* vfunc_00();
};

void* LightingObject::vfunc_00()
{
    return DAT_0082AFE8;
}

// ============================================================================
// [VERIFIED] LightingObject::vfunc_01 (0x005EAAE0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LightingObject::vfunc_01 (0x005EAAE0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005EAAD0(void);
extern "C" void __cdecl sub_0043CE70(int);

class LightingObject
{
public:
    virtual void vfunc_00();
    virtual LightingObject* vfunc_01(int a1);
};

LightingObject* LightingObject::vfunc_01(int a1)
{
    sub_005EAAD0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] LightingObject::vfunc_04 (0x005EAB00, 180 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves a named resource and caches the result before updating a member.
// ============================================================================
// bin: pc
// va: 0x005EAB00
// what: Resolves a named resource and caches the result before updating a member.
// how: read
// tool: gpt-6.1-sol
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007D9CD8[];
extern "C" void* __cdecl sub_00444540(int, int);
extern "C" void* __cdecl sub_007027CC(void*, int, int, int, int);
extern "C" int __cdecl sub_0042BF10(int);
extern "C" void __cdecl sub_00462340(int*);
extern "C" int __cdecl sub_00466CE0(char*, int, int);

struct Unk_005EAB00_2 {
    char pad_00[0x24];  /* off 0x0 */
    int field_24;       /* off 0x24 */
    char pad_28[0x4];   /* off 0x28 */
    int field_2C;       /* off 0x2C */
};

class Class_005EAB00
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
    virtual void vfunc_29(char*);
    void sub_004430D0(int);
    void sub_005EAB00(int a1);
    char m_pad04[0x60];
    char m_Field64; // +0x64
    char m_pad65[0x40];
    unsigned char m_FieldA5; // +0xA5
    char m_padA6[0x2];
    int m_FieldA8; // +0xA8
    char m_padAC[0x4];
    int m_FieldB0; // +0xB0
};

void Class_005EAB00::sub_005EAB00(int a1)
{
    int value;
    int ptr;
    int result;

    value = a1;
    sub_004430D0(a1);
    value = 0;
    if (m_FieldB0) {
        value = (int)sub_007027CC(sub_00444540(m_FieldB0,0),0,(int)DAT_007B8C70,(int)DAT_007D9CD8,0);
    }
    ptr = 0;
    result = 0;
    if (value) {
        ptr = ((Unk_005EAB00_2*)value)->field_2C;
        result = sub_0042BF10(((Unk_005EAB00_2*)value)->field_24);
    }
    if (m_FieldA8 && (m_FieldA5 & 1)) {
        sub_00462340(&m_FieldA8);
        m_FieldA8 = 0;
    }
    if (ptr && *(unsigned char*)ptr && result && !m_FieldA8) {
        value = sub_00466CE0((char*)ptr, result, 0);
        m_FieldA5 |= 2;
        m_FieldA8 = value;
    }
    vfunc_29(&m_Field64);
}

