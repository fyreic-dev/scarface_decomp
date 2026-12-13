// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/SpriteParticleEmitter.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 14 of 17 functions matched (82.35%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_19 (0x0060D880, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleEmitter::vfunc_19 (0x0025DD00), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_19 (0x0060D880, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class SpriteParticleEmitter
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
    virtual int vfunc_19();
    char m_pad04[0x144];
    int m_Field148; // +0x148
};

int SpriteParticleEmitter::vfunc_19()
{
    return m_Field148;
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_08 (0x00686A90, 288 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Draws this object when enabled, temporarily applying its alpha and blend settings to the renderer and restoring them afterward.
// ============================================================================
// bin: pc
// va: 0x00686A90
// what: Draws this object when enabled, temporarily applying its alpha and blend settings to the renderer and restoring them afterward.
// how: read
// tool: gpt-6.1-sol
struct Object;
struct Hook {
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();
 virtual void v4();virtual void v5();
};
struct Draw {
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();
 virtual void v5(Object*);
};
struct Renderer {
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29();
virtual void v30();
virtual void v31();
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void v39();
virtual void v40();
virtual void v41();
virtual void v42();
virtual void v43();
virtual void v44();
virtual void v45();
virtual void v46();
virtual void v47();
virtual void v48();
virtual void v49();
virtual void v50();
virtual void v51();
virtual void v52();
virtual void v53();
virtual void v54();
virtual void v55();
virtual void v56();
virtual void v57();
virtual void v58();
virtual void v59();
virtual void v60();
virtual void v61();
virtual void v62();
virtual void v63();
virtual void v64();
virtual void v65();
virtual void v66();
virtual void v67();
virtual void v68(int);
virtual int v69();
virtual void v70(bool);
virtual bool v71();
virtual void v72();
virtual void v73();
virtual void v74();
virtual void v75();
virtual void v76();
virtual void v77();
virtual void v78();
virtual void v79();
virtual void v80();
virtual void v81();
virtual void v82();
virtual void v83();
virtual void v84();
virtual void v85();
virtual void v86(bool);
virtual bool v87();
};
extern "C" Renderer* DAT_00831684;
struct Object {
 char p0[120];Hook* hook;char p7c[12];Draw* draw;char p8c[17];bool blend;bool alpha;char p9f[145];char enabled;
 void sub_00686A90();
};
void Object::sub_00686A90(){
 if(enabled!=1 || !draw)return;
 if(hook)hook->v4();
 bool oldalpha=DAT_00831684->v71();
 if(oldalpha!=alpha)DAT_00831684->v70(alpha);
 int oldblend=DAT_00831684->v69();
 if(!blend && oldblend!=1)DAT_00831684->v68(1);
 bool oldflag=DAT_00831684->v87();
 if(oldflag)DAT_00831684->v86(false);
 draw->v5(this);
 if(oldflag)DAT_00831684->v86(true);
 if(!blend && oldblend!=1)DAT_00831684->v68(oldblend);
 if(oldalpha!=alpha)DAT_00831684->v70(oldalpha);
 if(hook)hook->v5();
}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_22 (0x00686BB0, 75 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleEmitter::vfunc_22 (0x0025DD10), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_22 (0x00686BB0, 75 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class SpriteParticleEmitter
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
    char m_pad04[0x7C];
    int m_Field80; // +0x80
    char m_pad84[0xC0];
    int m_Field144; // +0x144
    char m_pad148[0xC];
    int m_Field154; // +0x154
    char m_pad158[0xC];
    int m_Field164; // +0x164
    char m_pad168[0x8];
    int m_Field170; // +0x170
    char m_pad174[0x8];
    int m_Field17C; // +0x17C
    char m_pad180[0x10];
    int m_Field190; // +0x190
    char m_pad194[0x8];
    int m_Field19C; // +0x19C
    char m_pad1A0[0x4];
    int m_Field1A4; // +0x1A4
    char m_pad1A8[0x4];
    int m_Field1AC; // +0x1AC
};

void SpriteParticleEmitter::vfunc_22()
{
    int r_eax, t1;

    r_eax = 0x3F800000;
    m_Field144 = 0x3F800000;
    m_Field154 = 0x3F800000;
    m_Field164 = 0x3F800000;
    m_Field170 = 0x3F800000;
    m_Field17C = 0x3F800000;
    m_Field190 = 0x3F800000;
    m_Field19C = 0x3F800000;
    m_Field1A4 = 0x3F800000;
    m_Field1AC = 0x3F800000;
    t1 = m_Field80;
    if (m_Field80) {
        r_eax = *(int*)t1;
        ((int (__cdecl*)(void))*(int*)(r_eax + 44))();
    }
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_24 (0x00686C00, 196 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a stored value for known indexes, or asks an inner object for others, defaulting when absent.
// ============================================================================
// bin: pc
// va: 0x00686C00
// what: Returns a stored value for known indexes, or asks an inner object for others, defaulting when absent.
// tool: claude-haiku
extern "C" float DAT_0072F994;

class Ext_00686C00 {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual float v10(int idx);
};

class Cls_00686C00 {
public:
    char pad0[0x80];
    Ext_00686C00* f80;
    float sub_00686C00(int idx);
};

float Cls_00686C00::sub_00686C00(int idx)
{
    switch (idx) {
    case 15: return *(float*)((char*)this + 0x144);
    case 0: return *(float*)((char*)this + 0x154);
    case 7: return *(float*)((char*)this + 0x164);
    case 8: return *(float*)((char*)this + 0x170);
    case 9: return *(float*)((char*)this + 0x17c);
    case 10: return *(float*)((char*)this + 0x190);
    case 11: return *(float*)((char*)this + 0x19c);
    case 12: return *(float*)((char*)this + 0x1a4);
    case 13: return *(float*)((char*)this + 0x1ac);
    default:
        if (f80 != 0) {
            return f80->v10(idx);
        }
        return DAT_0072F994;
    }
}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_09 (0x00686CD0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleEmitter::vfunc_09 (0x0025DE30), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_09 (0x00686CD0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class SpriteParticleEmitter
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
    virtual int vfunc_09();
    char m_pad04[0x9C];
    int m_FieldA0; // +0xA0
};

int SpriteParticleEmitter::vfunc_09()
{
    return m_FieldA0;
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_12 (0x00686CE0, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleEmitter::vfunc_12 (0x0025DE40), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00686CE0
// what: Returns bit 2 of the flags byte at +0x16 of the object pointed to at +0xA0, or false when the pointer is null.
// tool: Gemini 4 Neon

namespace pure3d {

struct Shader_00686CE0
{
    char m_pad00[0x16];
    unsigned char m_Bits01 : 2;
    unsigned char m_Bit2 : 1; // +0x16 bit 2
};

class SpriteParticleEmitter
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
    virtual bool vfunc_12();
    char m_pad04[0x9C];
    Shader_00686CE0* m_FieldA0; // +0xA0
};

bool SpriteParticleEmitter::vfunc_12()
{
    if (m_FieldA0)
        return m_FieldA0->m_Bit2;
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_27 (0x00686D00, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleEmitter::vfunc_26 (Proto 0x002583B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_27 (Proto 0x00686D00, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class SpriteParticleEmitter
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
    virtual bool vfunc_27();
    char m_pad04[0x12C];
    bool m_Field130; // +0x130
};

bool SpriteParticleEmitter::vfunc_27()
{
    return m_Field130;
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_28 (0x00686D10, 50 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleEmitter::vfunc_27 (Proto 0x002583C0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00686D10
// what: Writes the sprite particle emitter's transform, combined with its extra matrix, into the given 4x4 matrix.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

#include <string.h>
struct C_006614d0 { void sub_006614D0(unsigned int, unsigned int); };

extern "C" int __fastcall sub_00686D10(char* value, int unused, int obj)
{
    int v_l64[16];
    ((C_006614d0*)(int)&v_l64)->sub_006614D0((unsigned int)((int)value + 56), (unsigned int)((int)value + 232));
    memcpy((void*)obj, (void*)(int)&v_l64, (unsigned int)64);
    return obj;
}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_21 (0x00688080, 89 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably moves nonzero array entries into a target buffer and clears them, then resets a counter and calls a method.
// ============================================================================
// bin: pc
// va: 0x00688080
// what: Probably moves nonzero array entries into a target buffer and clears them, then resets a counter and calls a method.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
// Same machine code as sub_00217490 (Proto 0x00217490), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// sub_00688080 (Proto 0x00688080, 89 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_006608C0();
};

struct Unk_00688080 {
    char pad_00[0x7C]; /* off 0x0 */
    void *unk7C;       /* off 0x7C */
    char pad_80[0xC8]; /* off 0x80 */
    unsigned int unk148; /* off 0x148 */
    char pad_14C[0x78];  /* off 0x14C */
    int *unk1C4;         /* off 0x1C4 */
};

struct Unk_00688080_2 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int *unk0C;       /* off 0xC */
};

class Class_00688080 {
  public:
    void sub_00688080();
};

void Class_00688080::sub_00688080() {
    Unk_00688080 *self = (Unk_00688080 *)this;
    Unk_00688080_2 *obj = (Unk_00688080_2 *)self->unk7C;
    unsigned int i;
    int value;
    int *slot;

    for (i = 0; i < self->unk148; i++) {
        value = self->unk1C4[i];
        slot = &self->unk1C4[i];
        if (value) {
            obj->unk0C[obj->unk08] = value;
            obj->unk08 += 1;
            *slot = 0;
        }
    }
    self->unk148 = 0;
    ((Object *)self + 0xA8)->sub_006608C0();
}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_10 (0x006881F0, 51 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleEmitter::vfunc_10 (Proto 0x002598D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_10 (Proto 0x006881F0, 51 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace pure3d {

class SpriteParticleEmitter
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
    virtual void vfunc_10(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x90];
    int m_FieldA0; // +0xA0
};

void SpriteParticleEmitter::vfunc_10(int a1)
{
    int t2;

    if (a1) {
        ((Object*)a1)->vfunc_00();
    }
    t2 = m_FieldA0;
    if (m_FieldA0) {
        ((Object*)t2)->vfunc_01();
    }
    m_FieldA0 = a1;
    m_Field0C = 1;
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_31 (0x00688230, 53 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00688230
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::SpriteParticleEmitter::vfunc_31 (PC 0x00688230, 53 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace pure3d {

class SpriteParticleEmitter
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
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31(int a1);
    char m_pad04[0x78];
    int m_Field7C; // +0x7C
};

void SpriteParticleEmitter::vfunc_31(int a1)
{
    int t3;

    if (a1 != m_Field7C) {
        vfunc_21();
        if (a1 == m_Field7C) goto L_30;
        if (a1) {
            ((Object*)a1)->vfunc_00();
        }
        t3 = m_Field7C;
        if (m_Field7C) {
            ((Object*)t3)->vfunc_01();
        }
        m_Field7C = a1;
    }
L_30:
    ;
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_05 (0x00688B70, 34 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleEmitter::vfunc_05 (0x0025FCE0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_05 (0x00688B70, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_006888B0(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class SpriteParticleEmitter
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int SpriteParticleEmitter::vfunc_05()
{
    int t1;

    t1 = sub_006E97D0(476);
    if (t1) {
        return ((Object*)t1)->sub_006888B0((int)this);
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_03 (0x00688BA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_03 (0x00688BA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00688A50(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class SpriteParticleEmitter
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SpriteParticleEmitter* vfunc_03(int a1);
};

SpriteParticleEmitter* SpriteParticleEmitter::vfunc_03(int a1)
{
    sub_00688A50();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_17 (0x006A7ED0, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteParticleUpdater::vfunc_04 (Proto 0x002584F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_17 (Proto 0x006A7ED0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class SpriteParticleEmitter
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
    virtual int vfunc_17();
};

int SpriteParticleEmitter::vfunc_17()
{
    return 0x54525053;
}

}

