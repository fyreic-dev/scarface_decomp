// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISSequencePlayAction.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISSequencePlayAction::vfunc_04 (0x0041F610, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041F610.cpp --va 0x0041F610 --bin pc --match 'vfunc_04@NISSequencePlayAction@@|vfunc_04@NISSequencePlayAction@'
// bin: pc
// va: 0x0041F610
// unit: byte twin of xb 0x0019D3D0 (NISSequencePlayAction::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as NISSequencePlayAction::vfunc_04 (Proto 0x0015E330), which was matched first;
// its addresses and names were swapped for this function's.
// NISSequencePlayAction::vfunc_04 (Proto 0x0019D3D0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class NISSequencePlayAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04();
    char m_pad04[0x10];
    bool m_Field14; // +0x14
};

bool NISSequencePlayAction::vfunc_04()
{
    return m_Field14;
}

// ============================================================================
// [VERIFIED] NISSequencePlayAction::vfunc_08 (0x00590030, 38 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00590030
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00590030.cpp --va 0x00590030 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@NISSequencePlayAction@@|vfunc_08@NISSequencePlayAction@' --size 38

// unit: same source as xb 0x0017EDF0 (NISSequencePlayAction::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// NISSequencePlayAction::vfunc_08 (0x0017EDF0, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00655AA0();
};

struct Unk_00590030_2 {
    char pad_00[0x1FC]; /* off 0x0 */
    int unk1FC;         /* off 0x1FC */
};

struct Unk_00590030_3 {
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
};

extern "C" int DAT_008251A8;

class NISSequencePlayAction {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08();
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

int NISSequencePlayAction::vfunc_08() {
    int result;
    Unk_00590030_2 *obj;
    Unk_00590030_3 *ptr;

    obj = (Unk_00590030_2 *)((Object *)DAT_008251A8)->sub_00655AA0();
    obj->unk1FC = 0;
    result = m_Field10;
    if (result) {
        ptr = (Unk_00590030_3 *)result;
        ptr->unk24 -= 1;
        m_Field10 = 0;
    }
    return result;
}

// ============================================================================
// [VERIFIED] NISSequencePlayAction::vfunc_03 (0x00591970, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISSequencePlayAction::vfunc_03 (0x00591970, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0058FFC0(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISSequencePlayAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISSequencePlayAction* vfunc_03(int a1);
};

NISSequencePlayAction* NISSequencePlayAction::vfunc_03(int a1)
{
    sub_0058FFC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NISSequencePlayAction::vfunc_00 (0x00591DF0, 81 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores the given object as the current target and sends it a value derived from global state and this object's field.
// ============================================================================
// bin: pc
// va: 0x00591DF0
// what: Stores the given object as the current target and sends it a value derived from global state and this object's field.
// how: read
// tool: gemini-4 (high effort)
// verify: python portal/verify.py x --match ?sub_00591DF0@Class_00591DF0@@QAEXPAUObject@@@Z

struct Object
{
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
    virtual void vfunc_14(float);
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
    virtual int vfunc_27();
};

struct GlobalMgr
{
    char m_pad00[0xA8];
    char m_FieldA8;
};

extern "C" GlobalMgr* DAT_0080ECF4;
extern "C" Object* DAT_008272F0;
extern "C" float __fastcall sub_00440FA0(void*);
extern "C" float __cdecl sub_00591A50(float, int, int);

class Class_00591DF0
{
public:
    void sub_00591DF0(Object* a1);
    char m_pad00[0x8];
    int m_Field08; // +0x08
};

void Class_00591DF0::sub_00591DF0(Object* a1)
{
    DAT_008272F0 = a1;
    float f = sub_00440FA0(&DAT_0080ECF4->m_FieldA8);
    f = sub_00591A50(f, m_Field08, a1->vfunc_27());
    a1->vfunc_14(f);
}

// ============================================================================
// [VERIFIED] NISSequencePlayAction::vfunc_07 (0x00592AB0, 90 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as NISSequencePlayAction::vfunc_07 (0x00182050), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00592AB0
// what: Cutscene sequence play action: registers with the camera manager and, when the sequence starts, switches the camera if needed; returns whether it started.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int DAT_008251A8;
struct C_0055f0b0 { int sub_0055F0B0(); };
struct C_005609c0 { int sub_005609C0(unsigned int, unsigned int, unsigned int, unsigned int); };
extern "C" int __cdecl sub_00592930(...);
struct C_00655aa0 { int sub_00655AA0(); };

extern "C" bool __fastcall sub_00592AB0(char* value, int unused, int unused2)
{
    int value2;
    int value4;
    int ptr = DAT_008251A8;
    int ptr2 = (int)((C_00655aa0*)ptr)->sub_00655AA0();
    if ((int)value != 0) {
        value2 = (int)value + 8;
    } else {
        value2 = 0;
    }
    int value3 = (int)value + 16;
    *(int*)((char*)ptr2 + 0x1fc) = value2;
    if ((unsigned char)(int)sub_00592930((unsigned int)value3) != 0) {
        value4 = (int)((C_0055f0b0*)ptr)->sub_0055F0B0();
        if ((unsigned char)value4 == 0) {
            value4 = (int)((C_005609c0*)ptr)->sub_005609C0((unsigned int)1, (unsigned int)0, (unsigned int)1, (unsigned int)0);
        }
        return (bool)true;
    }
    return (bool)false;
}

// ============================================================================
// [VERIFIED] NISSequencePlayAction::vfunc_12 (0x00592B10, 106 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Waits for a time limit or pending work and marks completion when both checks finish.
// ============================================================================
// bin: pc
// va: 0x00592B10
// what: Waits for a time limit or pending work and marks completion when both checks finish.
// how: read
// tool: claude-haiku
struct B_00592B10 {
    char pad0[0x14];
    int m14;
};

struct A_00592B10 {
    char pad0[0x1c];
    B_00592B10* m1c;
};

class Sub_00592B10 {
public:
    float sub_00440FA0();
};

struct X_00592B10 {
    char pad0[0xc8];
    int mc8;
    int mcc;
};

struct G_00592B10 {
    char pad0[0xa8];
    Sub_00592B10 sub;
    char pad1[0xac - 0xa9];
    X_00592B10* mac;
};

extern "C" bool sub_00592930(void* p);
extern "C" G_00592B10* DAT_0080ecf4;

class Obj_00592B10 {
public:
    bool sub_00592B10(int a);
    char pad0[0x10];
    A_00592B10* m10;
    unsigned char m14;
};

bool Obj_00592B10::sub_00592B10(int a) {
    if (m10 != 0) {
        float r = DAT_0080ecf4->sub.sub_00440FA0();
        if (r < (float)m10->m1c->m14) {
            return true;
        }
    }
    if (sub_00592930(&m10)) {
        return true;
    }
    X_00592B10* x = DAT_0080ecf4->mac;
    if ((unsigned int)x->mcc < (unsigned int)x->mc8) {
        return true;
    }
    m14 = 1;
    return false;
}

