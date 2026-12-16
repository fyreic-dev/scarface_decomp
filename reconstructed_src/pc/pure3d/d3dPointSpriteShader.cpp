// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dPointSpriteShader.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_16 (0x00705050, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPointSpriteShader::vfunc_16 (0x00705050, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FB9D8[];

namespace pure3d {

class d3dPointSpriteShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_16();
};

void* d3dPointSpriteShader::vfunc_16()
{
    return DAT_007FB9D8;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_17 (0x00705060, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPointSpriteShader::vfunc_17 (0x00705060, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FBA08[];

namespace pure3d {

class d3dPointSpriteShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_17();
};

void* d3dPointSpriteShader::vfunc_17()
{
    return DAT_007FBA08;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_18 (0x00705070, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPointSpriteShader::vfunc_18 (0x00705070, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FB918[];

namespace pure3d {

class d3dPointSpriteShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_18();
};

void* d3dPointSpriteShader::vfunc_18()
{
    return DAT_007FB918;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_04 (0x00705080, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dVehicleShader::vfunc_04 (0x002829C0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00705080
// what: Returns the address of a fixed block in the game's data.
// tool: Claude Fable 5.2 (look-alike of 0x0004A760, names and addresses swapped)
// pure3d::d3dPointSpriteShader::vfunc_04 (0x00705080, 6 bytes)
extern "C" char DAT_007FB8F4[];

namespace pure3d {

class d3dPointSpriteShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04();
};

void* d3dPointSpriteShader::vfunc_04()
{
    return DAT_007FB8F4;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_14 (0x00705090, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sends two fixed settings values to an object through a chain of linked objects.
// ============================================================================
// bin: pc
// va: 0x00705090
// what: Sends two fixed settings values to an object through a chain of linked objects.
// tool: claude-haiku
typedef void (__stdcall *Fn3)(void*, int, int);

struct Obj90 {
    void sub_00705090();
    void sub_005E1BB0();
};

void Obj90::sub_00705090() {
    char* self = (char*)this;
    this->sub_005E1BB0();
    char* a = *(char**)(self + 0x10);
    char* b = *(char**)(a + 0x21c);
    char* c = *(char**)(b + 0x10);
    ((Fn3*)*(void**)c)[57](c, 0x9c, 0);
    ((Fn3*)*(void**)c)[57](c, 0x9d, 0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_03 (0x00705160, 53 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00705160
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00705160.cpp --va 0x00705160 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@d3dPointSpriteShader@pure3d@@|vfunc_03@d3dPointSpriteShader@pure3d@' --size 53

// Same machine code as pure3d::d3dSimpleShader::vfunc_03 (Proto 0x00263DB0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPointSpriteShader::vfunc_03 (Proto 0x00705160, 53 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_00774AAC[];
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dPointSpriteShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual d3dPointSpriteShader* vfunc_03(int a1);
    void sub_006527F0();
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

d3dPointSpriteShader* d3dPointSpriteShader::vfunc_03(int a1)
{
    int ptr;

    ptr = m_Field80;
    *(int*)this = (int)DAT_00774AAC;
    if (m_Field80) {
        ((Object*)ptr)->vfunc_01();
    }
    sub_006527F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_15 (0x007051A0, 446 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Applies stored rendering settings, binds the first texture, clears three texture slots, and resets cached flags and slot settings.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_007051A0.cpp --va 0x007051A0 --bin pc --match sub_007051A0@Self
// bin: pc
// what: Applies stored rendering settings, binds the first texture, clears three texture slots, and resets cached flags and slot settings.
// va: 0x007051A0
// tool: gpt-6.3-astra
// how: read

/* @region-policy size=60 */
struct Device {
virtual int __stdcall slot0();
virtual int __stdcall slot1();
virtual int __stdcall slot2();
virtual int __stdcall slot3();
virtual int __stdcall slot4();
virtual int __stdcall slot5();
virtual int __stdcall slot6();
virtual int __stdcall slot7();
virtual int __stdcall slot8();
virtual int __stdcall slot9();
virtual int __stdcall slot10();
virtual int __stdcall slot11();
virtual int __stdcall slot12();
virtual int __stdcall slot13();
virtual int __stdcall slot14();
virtual int __stdcall slot15();
virtual int __stdcall slot16();
virtual int __stdcall slot17();
virtual int __stdcall slot18();
virtual int __stdcall slot19();
virtual int __stdcall slot20();
virtual int __stdcall slot21();
virtual int __stdcall slot22();
virtual int __stdcall slot23();
virtual int __stdcall slot24();
virtual int __stdcall slot25();
virtual int __stdcall slot26();
virtual int __stdcall slot27();
virtual int __stdcall slot28();
virtual int __stdcall slot29();
virtual int __stdcall slot30();
virtual int __stdcall slot31();
virtual int __stdcall slot32();
virtual int __stdcall slot33();
virtual int __stdcall slot34();
virtual int __stdcall slot35();
virtual int __stdcall slot36();
virtual int __stdcall slot37();
virtual int __stdcall slot38();
virtual int __stdcall slot39();
virtual int __stdcall slot40();
virtual int __stdcall slot41();
virtual int __stdcall slot42();
virtual int __stdcall slot43();
virtual int __stdcall slot44();
virtual int __stdcall slot45();
virtual int __stdcall slot46();
virtual int __stdcall slot47();
virtual int __stdcall slot48();
virtual int __stdcall slot49();
virtual int __stdcall slot50();
virtual int __stdcall slot51();
virtual int __stdcall slot52();
virtual int __stdcall slot53();
virtual int __stdcall slot54();
virtual int __stdcall slot55();
virtual int __stdcall slot56();
virtual int __stdcall slot57();
virtual int __stdcall slot58();
virtual int __stdcall slot59();
virtual int __stdcall slot60();
virtual int __stdcall slot61();
virtual int __stdcall slot62();
virtual int __stdcall slot63();
virtual int __stdcall slot64();
virtual int __stdcall set65(int,int);
virtual int __stdcall slot66();
virtual int __stdcall set67(int,int,int);
};
struct MObj { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(int); };

struct Obj0 { void sub_0064B880(); };
struct Dev21c { char p0[0x10]; void* m10; };
struct Obj10 { char p0[0x21c]; Dev21c* m21c; };
struct B {
    Obj0* m0;
    Device* m4;
    int m8, mc, m10, m14;
    char p0[0x68 - 0x18];
    int m68;
    char p1[0x7c - 0x6c];
    int m7c;
    char p2[0x10c - 0x80];
    unsigned char b10c;
    unsigned char b10d;
    void sub_0065B150(int, int, int, int);
    void sub_0065B220(int, int, int, int);
    __forceinline void texture(int slot, MObj* v) {
 MObj*& old=((MObj**)&m8)[slot];
 if(v!=old){ old=v; if(v)v->s21(0);else m4->set65(slot,0); }
 }
 __forceinline void state(int slot,int v) { int& old=slot==1?m68:m7c; if(old!=v){old=v;m4->set67(1,slot,m68);} }

};

class Self {
public:
    void sub_007051A0(int);
    void sub_0065B4A0();
    void sub_0065B510(int, int);
    char p0[0x10];
    Obj10* m10;
    B* m14;
    char p1[0x80 - 0x18];
    int m80;
    unsigned char m84;
    char p2[0x3];
    int m88, m8c, m90, m94, m98, m9c;
};

void Self::sub_007051A0(int)
{/* @region R0000 */
    register unsigned long one = 1;/* @endregion *//* @region R00C8 */
    int zero = 0;/* @endregion *//* @region R00E6 */
    void* dev = m10->m21c->m10;/* @endregion *//* @region R0141 */
    ((void(__stdcall*)(void*, int, int))(*(void***)dev)[57])(dev, 0x9c, one);/* @endregion *//* @region R018D */
    ((void(__stdcall*)(void*, int, int))(*(void***)dev)[57])(dev, 0x9d, m84);/* @endregion *//* @region R01B0 */
    ((void(__stdcall*)(void*, int, int))(*(void***)dev)[57])(dev, 0x9a, m88);
    ((void(__stdcall*)(void*, int, int))(*(void***)dev)[57])(dev, 0x9b, m8c);
    ((void(__stdcall*)(void*, int, int))(*(void***)dev)[57])(dev, 0xa6, m90);
    ((void(__stdcall*)(void*, int, int))(*(void***)dev)[57])(dev, 0x9e, m94);
    ((void(__stdcall*)(void*, int, int))(*(void***)dev)[57])(dev, 0x9f, m98);
    ((void(__stdcall*)(void*, int, int))(*(void***)dev)[57])(dev, 0xa0, m9c);

    unsigned long v80=m80;
    B* b=m14;
    b->texture(0,(MObj*)v80);
    b->texture(1,0); b->texture(2,0); b->texture(3,0);
    if (b->m68 != one) {
        ((volatile B*)b)->m68 = one;
        ((volatile B*)b)->m4->set67( one, one, one);
    }
    if (b->m7c != one) {
        ((volatile B*)b)->m7c = one;
        ((volatile B*)b)->m4->set67( one, 4, b->m68);
    }
    sub_0065B510(zero, zero);
    b = m14;
    b->sub_0065B150(zero, 4, zero, 2);
    b->sub_0065B220(zero, 4, zero, 2);
    b = m14;
    if (b->b10d != zero || b->b10c != zero) {
        b->b10d = zero;
        b->m0->sub_0064B880();
        if (b->b10c != zero)
            b->b10c = zero;
    }
    sub_0065B4A0();
/* @endregion */}

