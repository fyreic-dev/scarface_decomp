// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/InvSelectionHUD.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_00 (0x005D0330, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// InvSelectionHUD::vfunc_00 (0x005D0330, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829848[];

class InvSelectionHUD
{
public:
    virtual void* vfunc_00();
};

void* InvSelectionHUD::vfunc_00()
{
    return DAT_00829848;
}

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_29 (0x005D03D0, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up three stored game values at startup.
// ============================================================================
// bin: pc
// va: 0x005D03D0
// what: Looks up three stored game values at startup.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001C0440 (0x001C0440), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005D03D0 (0x005D03D0, 61 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A3870(void);
extern "C" int __cdecl sub_00438F20(int);
extern "C" char DAT_007559B8[];
extern "C" char DAT_007559CC[];
extern "C" char DAT_007559E0[];

class Class_005D03D0
{
public:
    void sub_005D03D0();
    char m_pad00[0x1A8];
    int m_Field1A8; // +0x1A8
    int m_Field1AC; // +0x1AC
    int m_Field1B0; // +0x1B0
};

void Class_005D03D0::sub_005D03D0()
{
    sub_005A3870();
    m_Field1A8 = sub_00438F20((int)DAT_007559E0);
    m_Field1AC = sub_00438F20((int)DAT_007559CC);
    m_Field1B0 = sub_00438F20((int)DAT_007559B8);
}

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_54 (0x005D0410, 106 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates child elements and sets a flag once the delay has elapsed.
// ============================================================================
// bin: pc
// va: 0x005D0410
// what: Updates child elements and sets a flag once the delay has elapsed.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" float DAT_007558A8;

struct VBase_005D0410
{
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
};

struct VBase2_005D0410
{
    virtual void vfunc_00();
    virtual void vfunc_01(int a1, bool a2);
};

struct Arg_005D0410
{
    char m_pad00[8];
    float m_Field08; // +0x08
};

class Class_005D0410
{
public:
    void sub_005D0410(int a1);
    char m_pad00[0x60];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x153];
    bool m_Field1B4; // +0x1B4
    char m_pad1B5[3];
    float m_Field1B8; // +0x1B8
    char m_pad1BC[0x8];
    VBase_005D0410* m_Field1C4; // +0x1C4
    VBase2_005D0410* m_Field1C8; // +0x1C8
};

void Class_005D0410::sub_005D0410(int a1)
{
    if (m_Field60 & 8) {
        Arg_005D0410* arg = (Arg_005D0410*)a1;
        VBase_005D0410* p = m_Field1C4;
        if (p) {
            p->vfunc_01(a1);
        }
        VBase2_005D0410* q = m_Field1C8;
        if (q) {
            q->vfunc_01(a1, !m_Field1B4);
        }
        if (!m_Field1B4) {
            m_Field1B8 = arg->m_Field08 + m_Field1B8;
            if (m_Field1B8 > DAT_007558A8) {
                m_Field1B4 = true;
            }
        }
    }
}

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_42 (0x005D04B0, 201 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Tests whether a control is enabled after checking console and game state.
// ============================================================================
// bin: pc
// va: 0x005D04B0
// what: Tests whether a control is enabled after checking console and game state.
// how: read
// tool: claude-haiku
struct Object
{
    bool sub_0055F0B0();
    bool sub_0055F0C0();
};
struct Unk_005D04B0
{
    char pad_00[0x58]; /* off 0x0 */
    unsigned char field_58; /* off 0x58 */
    bool sub_005A5190();
};
struct Unk_005D04B0_2
{
    char pad_00[0x1AC]; /* off 0x0 */
    int field_1AC; /* off 0x1AC */
    bool sub_005728B0();
};
struct Con { static int evaluate(char*, int, int, int, int); };
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int);
extern "C" char DAT_0073E34C[];
extern "C" bool DAT_00822BFC;
extern "C" int DAT_00822C18;
extern "C" int DAT_008251A8;
extern "C" int DAT_00825A78;
extern "C" int DAT_00827508;
extern "C" bool __cdecl sub_005865E0(void);
extern "C" bool __cdecl sub_005AC0D0(void);
extern "C" int __cdecl sub_005A41E0(void);
class Class_005D04B0
{
public:
    bool sub_005D04B0();
    char m_pad00[0x60];
    unsigned char m_Field60;
};
bool Class_005D04B0::sub_005D04B0()
{
    if ((unsigned char)sub_005A41E0()) {
        if (IsNonEmptyNonExcludedName(Con::evaluate(DAT_0073E34C, 0, 0, 0, -1))) return false;
        if (!(((Unk_005D04B0*)DAT_00827508)->field_58 & 1)) return false;
        Unk_005D04B0_2* ptr = (Unk_005D04B0_2*)DAT_00825A78;
        if (ptr && ptr->field_1AC && ptr->sub_005728B0()) return false;
        if (sub_005AC0D0()) return false;
        if (DAT_00822C18 && DAT_00822BFC) return false;
        Unk_005D04B0* ptr2 = (Unk_005D04B0*)DAT_00827508;
        if (ptr2 && ptr2->sub_005A5190()) return false;
        int ptr3 = DAT_008251A8;
        if (ptr3 && (((Object*)ptr3)->sub_0055F0B0() || ((Object*)ptr3)->sub_0055F0C0())) return false;
        if (sub_005865E0()) return false;
        unsigned char v = (m_Field60 >> 2) & 1;
        return v;
    }
    return false;
}

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_01 (0x005D0970, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// InvSelectionHUD::vfunc_01 (0x005D0970, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D0340(void);
extern "C" void __cdecl sub_0043CE70(int);

class InvSelectionHUD
{
public:
    virtual void vfunc_00();
    virtual InvSelectionHUD* vfunc_01(int a1);
};

InvSelectionHUD* InvSelectionHUD::vfunc_01(int a1)
{
    sub_005D0340();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_00 (0x005D0990, 39 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Plays a frontend sound and calls the linked object's second handler, if present.
// ============================================================================
// bin: pc
// va: 0x005D0990
// what: Plays a frontend sound and calls the linked object's second handler, if present.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001A2540 (0x001A2540), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005D0990 (0x005D0990, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field160
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int, int);
};

extern "C" char DAT_007558A0[];
extern "C" char DAT_007559F4[];
extern "C" void __cdecl FrontendPlaySound(int);

class Class_005D0990
{
public:
    void sub_005D0990();
    char m_pad00[0x160];
    Field160* m_Field160; // +0x160
};

void Class_005D0990::sub_005D0990()
{
    if (m_Field160) {
        m_Field160->vfunc_03(0, (int)DAT_007558A0);
        FrontendPlaySound((int)DAT_007559F4);
    }
}

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_01 (0x005D09C0, 39 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Plays a frontend sound and calls the handler on a linked object, if it exists.
// ============================================================================
// bin: pc
// va: 0x005D09C0
// what: Plays a frontend sound and calls the handler on a linked object, if it exists.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001BF700 (0x001BF700), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005D09C0 (0x005D09C0, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field160
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int, int);
};

extern "C" char DAT_007558A0[];
extern "C" char DAT_007559F4[];
extern "C" void __cdecl FrontendPlaySound(int);

class Class_005D09C0
{
public:
    void sub_005D09C0();
    char m_pad00[0x160];
    Field160* m_Field160; // +0x160
};

void Class_005D09C0::sub_005D09C0()
{
    if (m_Field160) {
        m_Field160->vfunc_02(0, (int)DAT_007558A0);
        FrontendPlaySound((int)DAT_007559F4);
    }
}

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_44 (0x005D0B30, 314 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Activates a selection HUD, creates its menu and controller, runs setup commands and a resource request, and initializes display state.
// ============================================================================
// bin: pc
// va: 0x005D0B30
// what: Activates a selection HUD, creates its menu and controller, runs setup commands and a resource request, and initializes display state.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00755a68;
extern "C" char DAT_00755a54;
extern "C" char DAT_00753094;
extern "C" void* DAT_00827508;

extern "C" void* sub_0049BE20(int);
extern "C" void sub_0049BF00(void*,int,int,int,int);
extern "C" void* sub_0043CE20(int,int);
namespace Con{int __cdecl evaluate(const char*,int,int,int,int);}
extern "C" int sub_00431600(const char*,const char*);
extern "C" int sub_00437A40(int);
extern "C" char DAT_0072FC64[],DAT_0074C928[];

struct Obj2 { bool sub_005A5190(); };
struct Sub14 { void sub_005C5ED0(); };
struct Node { char p0[0x14]; Sub14 s14; void sub_005C5320(); };
struct Comp { Comp* sub_005C45F0(); void sub_005C4670(int a,int b,int c); void sub_005C4700(void* p); void sub_00517CC0(float f); };

struct IR{virtual void v0();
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
virtual void v39(int,int,int);};
struct HUDElement2 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(const char* s, float f);
    char p0[0x64 - 4];
    char p64[0x1b0 - 0x64];
    IR* f1b0;
    unsigned char f1b4;
    char p1b5[3];
    int f1b8;
    unsigned char f1bc;
    char p1bd[7];
    Node* f1c4;
    Comp* f1c8;

    bool ActivateElement(int a);
    void sub_005D09F0(int a);
    void sub_005D07B0(int a);
    bool sub_005D0B30(int a);
};

bool HUDElement2::sub_005D0B30(int a)
{
    if (this->ActivateElement(a)) return true;
    if (((Obj2*)DAT_00827508)->sub_005A5190()) return true;
    this->sub_005D09F0(1);
    this->v33(&DAT_00755a68, -1.0f);
    Con::evaluate(&DAT_00755a54, 0, 0, 0, -1);
    if (this->f1c4) {
        this->f1c4->s14.sub_005C5ED0();
        this->f1c4->sub_005C5320();
    }
    sub_0049BF00(sub_0049BE20((int)&DAT_00753094),500,0,3,0);
    Comp* c = (Comp*)sub_0043CE20(0x4c,0x16);
    if (c) {
        c=c->sub_005C45F0();
    } else {
        c = 0;
    }
    this->f1c8 = c;
    this->f1c8->sub_005C4670(1,1,0);
    this->f1c8->sub_00517CC0(150.0f);
    this->f1c8->sub_005C4700(&this->p64);
    this->sub_005D07B0(0);
    f1b0->v39(sub_00437A40(sub_00431600(DAT_0074C928,DAT_0072FC64)),0,1);
    f1bc=1;f1b4=0;f1b8=0;
    return false;
}

// ============================================================================
// [VERIFIED] InvSelectionHUD::vfunc_45 (0x005D0C70, 234 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D0C70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D0C70.cpp --va 0x005D0C70 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@InvSelectionHUD@@|vfunc_45@InvSelectionHUD@' --size 234

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005D0C70 (PC 0x005D0C70, 234 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
    void sub_004310C0(int, int, int);
};

extern "C" char DAT_007503C8[];
extern "C" char DAT_00753094[];
extern "C" char DAT_00755A8C[];
extern "C" int __cdecl sub_00430570(void);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_0049B6A0(int, int, int, int);
extern "C" int __cdecl sub_0049BE20(int);
extern "C" void __cdecl sub_004A44D0(int);
extern "C" bool __stdcall sub_005A44F0(int);

class Class_005D0C70 {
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
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    bool sub_005D0C70(int a1);
    void sub_005D07B0(int);
    char m_pad04[0x1B8];
    unsigned char m_Field1BC; // +0x1BC
    char m_pad1BD[0x7];
    int m_Field1C4; // +0x1C4
    int m_Field1C8; // +0x1C8
};

struct Unk_005D0C70_2 {
    char pad_00[0x28]; /* off 0x0 */
    int unk28;         /* off 0x28 */
    char pad_2c[0xc];  /* off 0x2c */
    int unk38;         /* off 0x38 */
};

bool Class_005D0C70::sub_005D0C70(int a1) {
    int ptr;
    Unk_005D0C70_2 *obj;
    int ptr2;

    if (sub_005A44F0(a1)) {
        return true;
    }
    ptr = m_Field1C8;
    if (m_Field1C8) {
        ((Object *)ptr)->vfunc_00(1);
        m_Field1C8 = 0;
    }
    sub_004922D0((int)DAT_00755A8C, 0, 0, 0, -1);
    sub_005D07B0(1);
    if (m_Field1BC) {
        vfunc_34();
    } else {
        obj = (Unk_005D0C70_2 *)m_Field1C4;
        if (m_Field1C4) {
            sub_004922D0(((obj->unk38 + obj->unk28) << 6) + (int)this + 104, 0, 0, 0, -1);
            sub_004A44D0((int)DAT_007503C8);
            ((Object *)sub_00430570())->sub_004310C0(154, 1, 0);
        }
    }
    sub_0049B6A0(sub_0049BE20((int)DAT_00753094), 500, 0, 0);
    ptr2 = m_Field1C4;
    if (m_Field1C4) {
        ((Object *)ptr2)->vfunc_00(1);
        m_Field1C4 = 0;
    }
    return false;
}

