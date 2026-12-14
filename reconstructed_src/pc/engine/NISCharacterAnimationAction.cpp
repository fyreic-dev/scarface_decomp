// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISCharacterAnimationAction.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 7 functions matched (71.43%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISCharacterAnimationAction::vfunc_08 (0x0058FC70, 76 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0058FC70
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0058FC70.cpp --va 0x0058FC70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@NISCharacterAnimationAction@@|vfunc_08@NISCharacterAnimationAction@' --size 76

// Same machine code as NISCharacterAnimationAction::vfunc_08 (0x0017EC30), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

struct Unk_0058FC70_5 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int);

    char pad_04[0x20]; /* off 0x04 */
    bool unk24;        /* off 0x24 */
};

struct Unk_0058FC70_4 {
    char pad_00[0x0C];     /* off 0x00 */
    Unk_0058FC70_5 *unk0C; /* off 0x0C */
};

struct Unk_0058FC70_3 {
    char pad_00[0x0C];     /* off 0x00 */
    Unk_0058FC70_4 *unk0C; /* off 0x0C */
    char pad_10[0x130];    /* off 0x10 */
    int unk140;            /* off 0x140 */

    void sub_0040AA60();
};

struct Unk_0058FC70_2 {
    char pad_00[0x178];     /* off 0x00 */
    Unk_0058FC70_3 *unk178; /* off 0x178 */
};

struct Unk_0058FC70 {
    char pad_00[0x1AC];     /* off 0x00 */
    Unk_0058FC70_2 *unk1AC; /* off 0x1AC */
};

class NISCharacterAnimationAction {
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
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

void NISCharacterAnimationAction::vfunc_08() {
    Unk_0058FC70 *ptr;
    Unk_0058FC70_2 *obj2;
    Unk_0058FC70_3 *obj3;
    Unk_0058FC70_4 *obj4;
    Unk_0058FC70_5 *obj5;

    if (!m_Field10) {
        return;
    }

    ptr = (Unk_0058FC70 *)m_Field10;
    obj2 = ptr->unk1AC;
    if (!obj2) {
        return;
    }

    obj3 = obj2->unk178;
    if (obj3) {
        obj3->unk140 = 0;
        obj3->sub_0040AA60();
        obj4 = obj3->unk0C;
        if (obj4) {
            obj5 = obj4->unk0C;
            if (obj5) {
                obj5->vfunc_08(0, 0);
                obj5->unk24 = false;
            }
        }
    }
}

// ============================================================================
// [VERIFIED] NISCharacterAnimationAction::vfunc_03 (0x005912B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISCharacterAnimationAction::vfunc_03 (0x005912B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0058FBF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISCharacterAnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISCharacterAnimationAction* vfunc_03(int a1);
};

NISCharacterAnimationAction* NISCharacterAnimationAction::vfunc_03(int a1)
{
    sub_0058FBF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NISCharacterAnimationAction::vfunc_00 (0x00591CF0, 122 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When a sink and source value exist, performs linked queries and forwards a computed scalar using global and stored parameters.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00591CF0.cpp --va 0x00591CF0 --bin pc --match sub_00591CF0@Self
// bin: pc
// what: When a sink and source value exist, performs linked queries and forwards a computed scalar using global and stored parameters.
// va: 0x00591CF0
// tool: gpt-6.1-sol
// how: read

extern "C" void _ReadWriteBarrier();
extern "C" void* DAT_0080ECF4;
extern "C" float __cdecl sub_00591A50(float,int,int);
struct V {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual V* v12();virtual void v13();virtual void v14();virtual float v15();};
struct D {char pad[12];V* v;};
struct C {char pad[12];D* d;};
struct B {char pad[0x178];C* c;V* get(){C*tmp=c;_ReadWriteBarrier();D*d=tmp->d;V*r=0;if(d)r=d->v;return r;}};
struct A {char pad[0x1ac];B* b;};
struct Gl {float sub_00440FA0();};
struct Sink {void sub_0066C1B0(float);};
struct Self {char pad[8];A*a;int c,b;void sub_00591CF0(Sink*);};
void Self::sub_00591CF0(Sink* arg) {
 if(!arg)return;
 if(!b)return;
 V*e=a->b->get();
 V*f=e->v12();
 f->v15();
 float g=((Gl*)((char*)DAT_0080ECF4+0xa8))->sub_00440FA0();
 float h=sub_00591A50(g,b,c);
 arg->sub_0066C1B0(h);
}

// ============================================================================
// [VERIFIED] NISCharacterAnimationAction::vfunc_12 (0x00593060, 121 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks timing and remaining entries and latches completion to avoid repeated processing.
// ============================================================================
// bin: pc
// va: 0x00593060
// what: Checks timing and remaining entries and latches completion to avoid repeated processing.
// how: read
// tool: claude-haiku
// sub_00593060 v1.00 - bool thiscall: float-result vs (float)(unsigned)int compare, chained returns
extern "C" {
extern int DAT_0080ECF4;
extern float DAT_007310A0;
}

class Class_00440FA0 {
public:
    float sub_00440FA0();
};

struct Unk_00593060_4 {
    char pad_00[0xC8]; /* off 0x0 */
    unsigned unkC8; /* off 0xC8 */
    unsigned unkCC; /* off 0xCC */
};

struct Unk_00593060 {
    char pad_00[0xA8]; /* off 0x0 */
    Class_00440FA0 unkA8; /* off 0xA8 */
    char pad_A9[3]; /* off 0xA9 */
    Unk_00593060_4* unkAC; /* off 0xAC */
};

struct Unk_00593060_3 {
    char pad_00[0x14]; /* off 0x0 */
    unsigned unk14; /* off 0x14 */
};

struct Unk_00593060_2 {
    char pad_00[0x1C]; /* off 0x0 */
    Unk_00593060_3* unk1C; /* off 0x1C */
};

class T {
public:
    char pad[0x18];
    void* f18;        // 0x18
    char pad1c[5];    // 0x1c..0x20
    char b21;         // 0x21
    bool sub_00592710();
    bool sub_00593060(int a1);
};

bool T::sub_00593060(int arg0) {
    if (b21) return false;
    Unk_00593060* ptr = (Unk_00593060*)DAT_0080ECF4;
    Class_00440FA0* ptr1 = &ptr->unkA8;
    float value = ptr1->sub_00440FA0();
    if (f18) {
        Unk_00593060_2* ptr2 = (Unk_00593060_2*)f18;
        unsigned value1 = ptr2->unk1C->unk14;
        float value2 = (float)value1;
        if (!(value >= value2)) return true;
    }
    if (sub_00592710()) return true;
    Unk_00593060_4* ptr3 = ((Unk_00593060*)DAT_0080ECF4)->unkAC;
    if (ptr3->unkCC < ptr3->unkC8) return true;
    b21 = 1;
    return false;
}

// ============================================================================
// [VERIFIED] NISCharacterAnimationAction::vfunc_04 (0x0068E0F0, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as NISCharacterAnimationAction::vfunc_04 (Proto 0x0015E1C0), which was matched first;
// its addresses and names were swapped for this function's.
// NISCharacterAnimationAction::vfunc_04 (Proto 0x0068E0F0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class NISCharacterAnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04();
    char m_pad04[0x1D];
    bool m_Field21; // +0x21
};

bool NISCharacterAnimationAction::vfunc_04()
{
    return m_Field21;
}

