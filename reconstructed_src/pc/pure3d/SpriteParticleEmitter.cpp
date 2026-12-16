// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/SpriteParticleEmitter.cpp (17 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 17 functions are matched.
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
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00686BB0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00686BB0.cpp --va 0x00686BB0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_22@SpriteParticleEmitter@pure3d@@|vfunc_22@SpriteParticleEmitter@pure3d@' --size 75

// Same machine code as pure3d::SpriteParticleEmitter::vfunc_22 (0x0025DD10), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_22 (0x00686BB0, 75 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

struct Unk_00686BB0 {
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
};

class SpriteParticleEmitter {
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

void SpriteParticleEmitter::vfunc_22() {
    Unk_00686BB0 *ptr;

    m_Field144 = 0x3F800000;
    m_Field154 = 0x3F800000;
    m_Field164 = 0x3F800000;
    m_Field170 = 0x3F800000;
    m_Field17C = 0x3F800000;
    m_Field190 = 0x3F800000;
    m_Field19C = 0x3F800000;
    m_Field1A4 = 0x3F800000;
    m_Field1AC = 0x3F800000;
    ptr = (Unk_00686BB0 *)m_Field80;
    if (ptr) {
        ptr->vfunc_11();
    }
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_24 (0x00686C00, 196 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a stored value for known indexes, or asks an inner object for others, defaulting when absent.
// ============================================================================
// bin: pc
// va: 0x00686C00
// what: Returns a stored value for known indexes, or asks an inner object for others, defaulting when absent.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00686C00.cpp --va 0x00686C00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_24@SpriteParticleEmitter@pure3d@@|vfunc_24@SpriteParticleEmitter@pure3d@' --size 196

extern "C" float DAT_0072F994;

struct Unk_00686C00_2 {
    char pad_00[0x28];                                               /* off 0x0 */
    float(__fastcall *vfunc_10)(void *self, void *unused, int arg0); /* off 0x28 */
};

struct Unk_00686C00 {
    Unk_00686C00_2 *vtable; /* off 0x0 */
};

class Class_00686C00 {
  public:
    char pad_00[0x80];   /* off 0x0 */
    Unk_00686C00 *unk80; /* off 0x80 */
    char pad_84[0xc0];   /* off 0x84 */
    float unk144;        /* off 0x144 */
    char pad_148[0xc];   /* off 0x148 */
    float unk154;        /* off 0x154 */
    char pad_158[0xc];   /* off 0x158 */
    float unk164;        /* off 0x164 */
    char pad_168[0x8];   /* off 0x168 */
    float unk170;        /* off 0x170 */
    char pad_174[0x8];   /* off 0x174 */
    float unk17C;        /* off 0x17c */
    char pad_180[0x10];  /* off 0x180 */
    float unk190;        /* off 0x190 */
    char pad_194[0x8];   /* off 0x194 */
    float unk19C;        /* off 0x19c */
    char pad_1A0[0x4];   /* off 0x1a0 */
    float unk1A4;        /* off 0x1a4 */
    char pad_1A8[0x4];   /* off 0x1a8 */
    float unk1AC;        /* off 0x1ac */

    float sub_00686C00(int arg0);
};

float Class_00686C00::sub_00686C00(int arg0) {
    switch (arg0) {
    case 15:
        return unk144;
    case 0:
        return unk154;
    case 7:
        return unk164;
    case 8:
        return unk170;
    case 9:
        return unk17C;
    case 10:
        return unk190;
    case 11:
        return unk19C;
    case 12:
        return unk1A4;
    case 13:
        return unk1AC;
    default:
        if (unk80 != 0) {
            return unk80->vtable->vfunc_10(unk80, unk80->vtable, arg0);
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
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_20 (0x00687E40, 567 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Takes a pooled node, initializes its position, randomized velocity and other properties, appends it to the active list, and returns success.
// ============================================================================
// bin: pc
// va: 0x00687E40
// what: Takes a pooled node, initializes its position, randomized velocity and other properties, appends it to the active list, and returns success.
// tool: gpt-6.2-sol
// how: read

struct Vec3 { float x, y, z; };
struct Node {
    Vec3 position, zero;
    int color;
    float f1c, f20;
    unsigned char b24, b25;
    unsigned short w26;
    float f28;
    Vec3 velocity;
    float f38;
    int i3c, i40, i44;
    unsigned short w48;
    unsigned char b4a;
};

struct Pool {
    unsigned h0, h4, count;
    Node** items;
};

class Class_00859BA0 {
public:
    float sub_0060D800();
    unsigned char sub_00686E00(int, int);
    int sub_004012D0(int, int);
};
extern "C" {
    extern Class_00859BA0 DAT_00859BA0;
    extern const float DAT_0076C368;
    int* sub_006A7EE0(int* out, int value, unsigned char channel);
    int* sub_006A7FA0(int* out, int value, unsigned char channel);
}
union VectorArgument {
    const Vec3* vector;
    float factor;
    int color;
};

struct Obj {
    bool sub_00687E40(VectorArgument direction, VectorArgument position, int flag);
};

#define FLD(T, off) (*(T*)((char*)this + (off)))

bool Obj::sub_00687E40(VectorArgument direction, VectorArgument position, int flag) {
    /* @region R0000 */
    if (FLD(unsigned, 0x148) < (unsigned)(FLD(Node**, 0x1c8) - FLD(Node**, 0x1c4))) {
        Pool* pool = FLD(Pool*, 0x7c);
        if (pool->count > 0) {
            unsigned index = --pool->count;
            Node* node = pool->items[index];
            pool->items[index] = 0;
            if (node != 0) {
                const Vec3* input = position.vector;
                node->position.x = input->x;
                node->position.y = input->y;
                node->position.z = input->z;
                node->zero.x = 0;
                node->zero.y = 0;
                node->zero.z = 0;
                node->i44 = 0;
                position.factor = FLD(float, 0x16c);
                float base = FLD(float, 0x168);
                float v = DAT_00859BA0.sub_0060D800() * position.factor + base;
                node->velocity.x = v * direction.vector->x;
                node->velocity.y = v * direction.vector->y;
                node->velocity.z = v * direction.vector->z;
                /* @endregion */
                /* @region R00D5 */
                position.factor = FLD(float, 0x198);
                direction.factor = FLD(float, 0x194);
                float w = DAT_00859BA0.sub_0060D800() * position.factor + direction.factor;
                node->w48 = (unsigned short)(DAT_0076C368 * w);

                position.factor = FLD(float, 0x178);
                direction.factor = FLD(float, 0x174);
                float x = DAT_00859BA0.sub_0060D800() * position.factor + direction.factor;
                node->f1c = x;
                node->w26 = (unsigned short)(x * 256.0f);

                position.factor = FLD(float, 0x18c);
                direction.factor = FLD(float, 0x188);
                node->f28 = DAT_00859BA0.sub_0060D800() * position.factor + direction.factor;

                position.factor = FLD(float, 0x184);
                node->f20 = DAT_00859BA0.sub_0060D800() * position.factor + FLD(float, 0x180);

                position.factor = FLD(float, 0x160);
                direction.factor = FLD(float, 0x15c);
                float product = DAT_00859BA0.sub_0060D800() * position.factor;
                int mode = flag;
                float size = product + *(const volatile float*)&direction.factor;
                *(volatile int*)&node->i3c = mode;
                *(volatile int*)&node->i40 = 0;
                node->f38 = size;

                node->b4a = DAT_00859BA0.sub_00686E00(0, FLD(signed char, 0x1b4));
                node->b24 = DAT_00859BA0.sub_00686E00(0, FLD(signed char, 0x1b5));
                /* @endregion */
                /* @region R01D1 */
                node->color = *sub_006A7EE0(&position.color, FLD(int, 0x1b0), node->b4a);
                node->color = *sub_006A7FA0(&position.color, node->color, node->b24);
                node->b25 = DAT_00859BA0.sub_004012D0(0, FLD(Pool*, 0x1b8)->count - 1);
                FLD(Node**, 0x1c4)[FLD(unsigned, 0x148)] = node;
                ++FLD(unsigned, 0x148);
                return true;
            }
        }
    }
    /* @endregion */
    /* @region R022E */
    return false;
    /* @endregion */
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
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_23 (0x006880E0, 260 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a float in the field selected by a parameter code, clamps code 7 at zero, and forwards unhandled codes to a linked object.
// ============================================================================
// bin: pc
// va: 0x006880E0
// what: Stores a float in the field selected by a parameter code, clamps code 7 at zero, and forwards unhandled codes to a linked object.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_0072F994;

class M {
public:
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v8();
    virtual void Virt(unsigned a, int b);
};

class C {
public:
    char pad0[0x80];
    M* m;
    char pad1[0x144 - 0x84];
    int f144;
    char pad2[0xC];
    int f154;
    char pad3[0xC];
    float f164;
    char pad4[8];
    int f170;
    char pad174[8];
    int f17c;
    char pad180[0x10];
    int f190;
    char pad194[8];
    int f19c;
    char pad1a0[4];
    int f1a4;
    char pad1a8[4];
    int f1ac;
    void Set(unsigned a, float b);
};

void C::Set(unsigned a, float b)
{
    switch (a) {
    case 15: f144 = *(int*)&b; break;
    case 0: f154 = *(int*)&b; break;
    case 7:
        f164 = (b < DAT_0072F994) ? DAT_0072F994 : b;
        break;
    case 8: f170 = *(int*)&b; break;
    case 9: f17c = *(int*)&b; break;
    case 10: f190 = *(int*)&b; break;
    case 11: f19c = *(int*)&b; break;
    case 12: f1a4 = *(int*)&b; break;
    case 13: f1ac = *(int*)&b; break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 14:
    default:
        if (m) m->Virt(a, *(int*)&b);
        break;
    }
}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_10 (0x006881F0, 51 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006881F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006881F0.cpp --va 0x006881F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@SpriteParticleEmitter@pure3d@@|vfunc_10@SpriteParticleEmitter@pure3d@' --size 51

// Same machine code as pure3d::SpriteParticleEmitter::vfunc_10 (Proto 0x002598D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_10 (Proto 0x006881F0, 51 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace pure3d {

class SpriteParticleEmitter {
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

void SpriteParticleEmitter::vfunc_10(int a1) {
    int value;

    if (a1) {
        ((Object *)a1)->vfunc_00();
    }
    value = m_FieldA0;
    if (m_FieldA0) {
        ((Object *)value)->vfunc_01();
    }
    m_FieldA0 = a1;
    m_Field0C = 1;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_31 (0x00688230, 53 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00688230
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00688230.cpp --va 0x00688230 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@SpriteParticleEmitter@pure3d@@|vfunc_31@SpriteParticleEmitter@pure3d@' --size 53

// unit: byte twin of xb 0x00265F50 (sub_00265F50): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_00688230 {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_00688230 {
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
    void sub_00688230(int arg0);
    char m_pad04[0x78];      /* off 0x04 */
    Unk_00688230 *m_Field7C; /* off 0x7C */
};

void Class_00688230::sub_00688230(int arg0) {
    Unk_00688230 *ptr = (Unk_00688230 *)arg0;

    if (ptr != m_Field7C) {
        vfunc_21();
        if (ptr != m_Field7C) {
            if (ptr) {
                ptr->vfunc_00();
            }
            if (m_Field7C) {
                m_Field7C->vfunc_01();
            }
            m_Field7C = ptr;
        }
    }
}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_18 (0x006885E0, 637 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Advances the transform and blends its rotation and translation changes into the target matrix before updating elapsed state.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006885E0.cpp --va 0x006885E0 --bin pc --match sub_006885E0@Self
// bin: pc
// what: Advances the transform and blends its rotation and translation changes into the target matrix before updating elapsed state.
// va: 0x006885E0
// tool: gpt-6.1-sol
// how: read

struct Vec {float x,y,z; Vec operator-(const Vec&b)const{Vec r;r.x=x-b.x;r.y=y-b.y;r.z=z-b.z;return r;} Vec operator*(float f)const {Vec r;r.x=x*f;r.y=y*f;r.z=z*f;return r;} };
namespace math {
struct Matrix {float f[16];void sub_006608C0();void sub_006618C0();void sub_006614D0(const Matrix&,const Matrix&);Vec pos()const{return *(const Vec*)&f[12];} };
struct Quaternion {float q[4];void sub_006624B0(const Matrix&);void sub_00662AA0(const Quaternion&,const Quaternion&,float);void sub_006626E0(Matrix&);};
}
extern "C" float DAT_007F3088;
extern "C" float sub_00402990(const float&,const float&,const float&);
struct Self {
 char pad[0xa8]; math::Matrix matrix;
 char padE8[0x50]; math::Matrix* target;
 float translationWeight,rotationWeight,weight;unsigned count;float elapsed,speed;
 void sub_00688270(float,int);
 void sub_006883C0(float,unsigned);
 void sub_006882F0(float,float,const math::Matrix&);
 void sub_006885E0(float,int,float);
};
struct Unk_006885E0 { volatile float unk00; /* off 0x0 */ };
struct Unk_006885E0_2 { math::Matrix* volatile unk00; /* off 0x0 */ };
void Self::sub_006885E0(float a,int b,float c) {
 if(c>0.0f) {
 struct Temps {float zero,a,b;union {math::Quaternion qNew;Vec delta;}; math::Quaternion qResult;math::Matrix old;math::Quaternion qOld;math::Matrix rotation;} tmp;
 math::Matrix&old=tmp.old;old=matrix;
 sub_00688270(a,b);
 if(a-c==0.0f)old=matrix;
 if(count>0 && target) {
 target->sub_006608C0();
 if(rotationWeight>0.0f) {
 math::Matrix&rotation=tmp.rotation;rotation.sub_006608C0();
 math::Quaternion&qOld=tmp.qOld;math::Quaternion&qNew=tmp.qNew;math::Quaternion&qResult=tmp.qResult;
 qOld.sub_006624B0(old);
 qNew.sub_006624B0(matrix);
 tmp.b=weight*rotationWeight;tmp.a=1.0f;tmp.zero=0.0f;
 qResult.sub_00662AA0(qOld,qNew,sub_00402990(tmp.b,tmp.zero,tmp.a));
 qResult.sub_006626E0(rotation);
 math::Matrix*t=target;
 *t=old;
 t->sub_006618C0();
 target->sub_006614D0(*target,rotation);
 }
 if(translationWeight>0.0f) {
 Vec&delta=tmp.delta;delta=matrix.pos();
 delta.x-=old.f[12];delta.y-=old.f[13];delta.z-=old.f[14];
 tmp.a=weight*translationWeight;tmp.b=1.0f;tmp.zero=0.0f;
 float scale=sub_00402990(tmp.a,tmp.zero,tmp.b);
 Vec*dest=(Vec*)&((Unk_006885E0_2*)&target)->unk00->f[12];
 dest->x=((Unk_006885E0*)&delta.x)->unk00*scale;dest->y=delta.y*scale;dest->z=delta.z*scale;
 }
 }
 sub_006883C0(c,0);
 unsigned n=count;
 elapsed+=DAT_007F3088*speed;
 sub_006882F0(a,c,old);
 if(n<count)sub_006883C0(0.001f,n);
 }
}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleEmitter::vfunc_05 (0x00688B70, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00688B70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00688B70.cpp --va 0x00688B70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@SpriteParticleEmitter@pure3d@@|vfunc_05@SpriteParticleEmitter@pure3d@' --size 34

// Same machine code as pure3d::SpriteParticleEmitter::vfunc_05 (0x0025FCE0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::SpriteParticleEmitter::vfunc_05 (0x00688B70, 34 bytes)

struct Object {
    int sub_006888B0(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class SpriteParticleEmitter {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int SpriteParticleEmitter::vfunc_05() {
    int value;

    value = sub_006E97D0(476);
    if (value) {
        return ((Object *)value)->sub_006888B0((int)this);
    }
    return 0;
}

} // namespace pure3d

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

