// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtInstancing.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtInstancing::vfunc_07 (0x00436610, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00436610.cpp --va 0x00436610 --bin pc --match 'sub_00436610'
// bin: pc
// va: 0x00436610
// unit: byte twin of xb 0x0010EC60 (sub_0010EC60): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as sub_00296440 (Proto 0x00296440), which was matched first;
// its addresses and names were swapped for this function's.
// sub_00436610 (Proto 0x0010EC60, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_00436610
{
public:
    int sub_00436610(int a1);
    char m_pad00[0x48];
    int m_Field48; // +0x48
};

int Class_00436610::sub_00436610(int a1)
{
    m_Field48 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtInstancing::vfunc_01 (0x00649AD0, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtInstancing::vfunc_01 (0x00264000), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtInstancing::vfunc_01 (0x00649AD0, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00830998;
extern "C" bool DAT_00830A18;
extern "C" void __cdecl sub_00652BC0(void);

namespace pure3d {

class d3dExtInstancing
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void d3dExtInstancing::vfunc_01()
{
    sub_00652BC0();
    DAT_00830A18 = true;
    DAT_00830998 = 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtInstancing::vfunc_02 (0x00649AF0, 13 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtInstancing::vfunc_02 (Proto 0x00232C50), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtInstancing::vfunc_02 (Proto 0x00649AF0, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_00830A18;
extern "C" void __cdecl sub_00652BC0(void);

namespace pure3d {

class d3dExtInstancing
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

void d3dExtInstancing::vfunc_02()
{
    sub_00652BC0();
    DAT_00830A18 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtInstancing::vfunc_03 (0x0064C0E0, 237 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Replaces three counted references, stores associated parameters, derives a byte-based float, and queries a linked property into a member.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064C0E0.cpp --va 0x0064C0E0 --bin pc --match sub_0064C0E0@Class_0064C0E0
// bin: pc
// what: Replaces three counted references, stores associated parameters, derives a byte-based float, and queries a linked property into a member.
// va: 0x0064C0E0
// tool: gpt-6.1-sol
// how: read

struct Ref
{
    virtual void AddRef();
    virtual void Release();
};

inline void setref(Ref*& d,Ref* s) {if(s)s->AddRef();if(d)d->Release();d=s;}

struct Holder
{
    virtual void s1();
    virtual void s0();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s7();
    virtual void s6();
    virtual void s9();
    virtual void s8();
    virtual void s10();
    virtual void s11();
    virtual void s13();
    virtual void s12();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s23();
    virtual void s22();
    virtual void s21();
    virtual void s24(int);
};

struct Owner
{
    char pad_00[0x18];
    Holder* m_18;
};

struct Global
{
    Owner* sub_004979A0();
};

extern "C" Global* DAT_00831690;

class Class_0064C0E0
{
public:
    char pad_00[8]; /* off 0x0 */
    Ref* unk08; /* off 0x8 */
    void sub_0064C0E0(Ref* a1, int a2, int a3, int a4, int a5, Ref* a6, int a7, int a8, int a9, int a10, Ref* a11, int a12, int a13, int a14, int a15, unsigned char a16);
    Ref* unk0C; /* off 0xC */
    Ref* unk10; /* off 0x10 */
    int unk14; /* off 0x14 */
    int unk18; /* off 0x18 */
    unsigned unk1C; /* off 0x1C */
    unsigned int unk20; /* off 0x20 */
    int unk24; /* off 0x24 */
    unsigned unk28; /* off 0x28 */
    int unk2C; /* off 0x2C */
    int unk30; /* off 0x30 */
    float unk34; /* off 0x34 */
    int unk38; /* off 0x38 */
};

void Class_0064C0E0::sub_0064C0E0(Ref* a1, int a2, int a3, int a4, int a5, Ref* a6, int a7, int a8, int a9, int a10, Ref* a11, int a12, int a13, int a14, int a15, unsigned char a16)
{
    setref(unk08,a1);
    setref(unk0C,a6);
    setref(unk10,a11);
    unk14=a2;
    unk1C=a3;
    unk24=a5;
    unk2C=a4;
    unk18=a7;
    unk20=a8;
    unk28=a10;
    unk30=a9;
    if (unk10) {
        unk20 = a13;
        unk28 = a15;
    }
    if (unk08 && !unk0C && !unk10) {
        unk34 = (float)a16;
    } else {
        unk34 = 0.0f;
    }
    Owner* ow = DAT_00831690->sub_004979A0();
    ow->m_18->s24((int)&unk38);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtInstancing::vfunc_05 (0x0064C1D0, 62 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0064C1D0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0064C1D0.cpp --va 0x0064C1D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@d3dExtInstancing@pure3d@@|vfunc_05@d3dExtInstancing@pure3d@' --size 62

// Same machine code as pure3d::d3dExtInstancing::vfunc_05 (0x002667B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtInstancing::vfunc_05 (0x0064C1D0, 62 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace pure3d {

class d3dExtInstancing {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

void d3dExtInstancing::vfunc_05() {
    if (m_Field08) {
        ((Object *)m_Field08)->vfunc_01();
        m_Field08 = 0;
    }
    if (m_Field0C) {
        ((Object *)m_Field0C)->vfunc_01();
        m_Field0C = 0;
    }
    if (m_Field10) {
        ((Object *)m_Field10)->vfunc_01();
        m_Field10 = 0;
    }
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dExtInstancing::vfunc_04 (0x00650810, 863 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Draws one or two stored regions with the handler selected by device support and shared rendering flags, restoring temporary state.
// ============================================================================
// bin: pc
// va: 0x00650810
// what: Draws one or two stored regions with the handler selected by device support and shared rendering flags, restoring temporary state.
// tool: gpt-6.1-sol
// how: read

struct Obj {virtual void s0();virtual void s1();virtual void s2();virtual void s3();virtual void s4();virtual void s5();virtual void s6();virtual void s7();virtual void s8();virtual void s9();virtual void s10();virtual void s11();virtual void s12();virtual void s13();virtual void s14();virtual void s15();virtual void s16();virtual void s17();virtual void s18();virtual void s19();virtual void s20();virtual void s21();virtual void s22();virtual void s23();virtual void s24();virtual void s25();virtual void s26();virtual void s27();virtual void s28();virtual void s29();virtual void s30();virtual void s31();virtual void s32();virtual void s33();virtual void s34();virtual void s35();virtual void s36();virtual void s37();virtual void s38();virtual void s39();virtual void s40();virtual void s41();virtual void s42();virtual void s43();virtual void s44();virtual void s45();virtual void s46();virtual void s47();virtual void s48();virtual void s49();virtual void s50();virtual void s51();virtual void s52();virtual void s53();virtual void s54();virtual void s55();virtual void s56();virtual void s57();virtual void s58();virtual void s59();virtual void s60();virtual void s61();virtual void s62();virtual void s63();virtual void s64(int,int,int,int);virtual void s65();virtual void s66();virtual void s67();virtual void s68();virtual void s69();virtual void s70(int);virtual void s71();virtual void s72();virtual void s73();virtual void s74();virtual void s75();virtual void s76();virtual void s77();virtual void s78();virtual void s79();virtual void s80();virtual void s81();virtual void s82();virtual void s83();virtual void s84();virtual void s85();virtual void s86();virtual void s87();virtual void s88();virtual void s89();virtual void s90();virtual void s91();virtual void s92();virtual void s93();virtual void s94();virtual void s95();virtual void s96();virtual void s97();virtual void s98();virtual void s99();virtual void s100();virtual void s101();virtual void s102();virtual void s103();virtual void s104();virtual void s105();virtual void s106();virtual unsigned char s107();};
typedef unsigned char (Obj::*MB)();
typedef void (Obj::*M1)(int);
typedef void (Obj::*M4)(int, int, int, int);

#define VB(o, i) ((((Obj*)(o))->*(*(MB*)&(*(void***)(o))[i]))())
#define V1(o, i, a) ((((Obj*)(o))->*(*(M1*)&(*(void***)(o))[i]))(a))
#define V4(o, i, a, b, c, d) ((((Obj*)(o))->*(*(M4*)&(*(void***)(o))[i]))(a, b, c, d))

extern "C" unsigned char DAT_007EC4B8;
extern "C" unsigned char DAT_00830A30;
extern "C" unsigned char DAT_00830A31;
extern "C" unsigned char DAT_00830A41;

struct Self {
    int f0;
    Obj* p4;
    int i8;
    int ic;
    int f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;

    void sub_0064C8C0(int, int, float, float, float, float);
    void sub_0064C210(int, int, float, float, float, float);
    void sub_0064CDA0(int, int, float, float, float, float);
    void sub_0064D3F0(int, int, float, float, float, float);
    void sub_00650810(int a1);
};

#define FIRST_ARGS ic, a1, f18, f30 + f18, f20 - f28, f20
#define SECOND_ARGS i8, a1, f14, f2c + f14, f1c - f24, f1c

void Self::sub_00650810(int a1)
{
    if (i8 && ic) {
        if (DAT_007EC4B8) {
            if (p4->s107()) {
                sub_0064C8C0(FIRST_ARGS);
                return;
            }
            sub_0064C210(FIRST_ARGS);
            sub_0064C210(SECOND_ARGS);
            return;
        }
        if (DAT_00830A30) {
            for (int edi = 1; edi >= 0; --edi) {
                if (edi == 0) {
                    DAT_00830A31 = 1;
                    p4->s64(0,0,0,1);
                } else {
                    p4->s70(0);
                    p4->s64(1,1,1,0);
                }
                sub_0064D3F0(i8, a1, f14, f14+f2c, f1c-f24, f1c);
                sub_0064D3F0(ic, a1, f18, f18+f30, f20-f28, f20);
                if (edi == 0) {DAT_00830A31=0;p4->s64(1,1,1,1);} else {p4->s70(1);p4->s64(1,1,1,1);}
            }
            return;
        }
        DAT_00830A41 = 1;
        sub_0064CDA0(FIRST_ARGS);
        sub_0064CDA0(SECOND_ARGS);
        DAT_00830A41 = 0;
        return;
    }
    if (DAT_007EC4B8) {
        if (p4->s107()) {
            sub_0064C8C0(SECOND_ARGS);
            return;
        }
        sub_0064C210(SECOND_ARGS);
        return;
    }
    if (DAT_00830A30) {
        for (int edi = 1; edi >= 0; --edi) {
            if (edi == 0) {
                DAT_00830A31 = 1;
                p4->s64(0,0,0,1);
            } else {
                p4->s70(0);
                p4->s64(1,1,1,0);
            }
            sub_0064D3F0(i8, a1, f14, f14+f2c, f1c-f24, f1c);
            if (edi == 0) {DAT_00830A31=0;p4->s64(1,1,1,1);} else {p4->s70(1);p4->s64(1,1,1,1);}
        }
        return;
    }
    sub_0064CDA0(SECOND_ARGS);
}

