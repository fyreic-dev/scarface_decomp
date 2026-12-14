// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_MonitorCustomLoopState.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_MonitorCustomLoopState::vfunc_37 (0x00534060, 25 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes the address of an internal field to a routine, or zero when the object is null.
// ============================================================================
// bin: pc
// va: 0x00534060
// what: Passes the address of an internal field to a routine, or zero when the object is null.
// tool: claude-haiku
extern "C" void __cdecl sub_00511EC0(int);

class Class_00534060
{
public:
    void sub_00534060();
    char m_pad00[0x54];
    int m_Field54; // +0x54
};

void Class_00534060::sub_00534060()
{
    int a;

    if (this) {
        a = (int)((char*)this + 0x54);
    } else {
        a = 0;
    }
    sub_00511EC0(a);
}

// ============================================================================
// [VERIFIED] AITask_MonitorCustomLoopState::vfunc_39 (0x00534080, 39 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs the base step, then passes its danger-reaction part on.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00534080.cpp --va 0x00534080 --bin pc --match '?sub_00534080@'
// bin: pc
// va: 0x00534080
// what: Runs the base step, then passes its danger-reaction part on.
// how: clean room, written from docs/cleanroom/SPEC-047-ai-tasks-idle-chat-danger-reactions-carjacking-and-loop-monitor.md section 5
// tool: claude-opus-5-5

class Class_004F7C00
{
public:
    void sub_004F7C00();
    char m_pad00[0x54];
};

class AITask_DangerReactionTask
{
public:
    char m_pad00[0x04];
};

void __cdecl sub_00511EE0(AITask_DangerReactionTask* task);

class AITask_MonitorCustomLoopState : public Class_004F7C00, public AITask_DangerReactionTask
{
public:
    void sub_00534080();
};

void AITask_MonitorCustomLoopState::sub_00534080()
{
    sub_004F7C00();
    sub_00511EE0(this);
}

// ============================================================================
// [VERIFIED] AITask_MonitorCustomLoopState::vfunc_46 (0x005340B0, 33 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_MonitorCustomLoopState::vfunc_46 (0x001270B0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005340B0
// what: Returns a copy of the three-number vector at +0x170.
// tool: Claude Opus 5.5 (generated from the shape 'return a vector field', checked on decomp.me preset 266 by example)
struct Vector_005340B0 { float x, y, z; };

class Class_005340B0
{
public:
    Vector_005340B0 sub_005340B0();
    char m_pad00[0x170];
    Vector_005340B0 m_Field170; // +0x170
};

Vector_005340B0 Class_005340B0::sub_005340B0()
{
    return m_Field170;
}

// ============================================================================
// [VERIFIED] AITask_MonitorCustomLoopState::vfunc_47 (0x005340E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: AITask_MonitorCustomLoopState: Always returns 10000.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005340E0.cpp --va 0x005340E0 --bin pc --match 'vfunc_47@AITask_MonitorCustomLoopState@@|vfunc_47@AITask_MonitorCustomLoopState@'
// bin: pc
// va: 0x005340E0
// what: AITask_MonitorCustomLoopState: Always returns 10000.
// how: twin
// unit: byte twin of xb 0x001270E0 (AITask_MonitorCustomLoopState::vfunc_47): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AITask_MonitorCustomLoopState::vfunc_44 (Proto 0x0010B600), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_MonitorCustomLoopState::vfunc_47 (Proto 0x001270E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_MonitorCustomLoopState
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
    virtual void vfunc_46();
    virtual int vfunc_47();
};

int AITask_MonitorCustomLoopState::vfunc_47()
{
    return 10000;
}

// ============================================================================
// [VERIFIED] AITask_MonitorCustomLoopState::vfunc_38 (0x005340F0, 77 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005340F0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005340F0.cpp --va 0x005340F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_38@AITask_MonitorCustomLoopState@@|vfunc_38@AITask_MonitorCustomLoopState@' --size 77

// Same machine code as AITask_MonitorCustomLoopState::vfunc_38 (0x001270F0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Monitor-custom-loop task: saves the character's current position and another three-number vector of it.
// origin-how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct Unk_005340F0_3 {
    int unk00; /* off 0x00 */
    int unk04; /* off 0x04 */
    int unk08; /* off 0x08 */
};

struct Unk_005340F0_2 {
    char pad_00[0x54];    /* off 0x00 */
    Unk_005340F0_3 unk54; /* off 0x54 */
    char pad_60[0x04];    /* off 0x60 */
    Unk_005340F0_3 unk64; /* off 0x64 */
};

struct Unk_005340F0 {
    Unk_005340F0_2 *sub_0050D6B0();

    char pad_00[0x164]; /* off 0x00 */
    int unk164;         /* off 0x164 */
    int unk168;         /* off 0x168 */
    int unk16C;         /* off 0x16C */
    int unk170;         /* off 0x170 */
    int unk174;         /* off 0x174 */
    int unk178;         /* off 0x178 */
};

extern "C" int __fastcall sub_005340F0(char *arg0, int unused) {
    Unk_005340F0 *self = (Unk_005340F0 *)arg0;
    Unk_005340F0_3 *ptr = &self->sub_0050D6B0()->unk64;
    self->unk164 = ptr->unk00;
    self->unk168 = ptr->unk04;
    self->unk16C = ptr->unk08;
    Unk_005340F0_3 *ptr2 = &self->sub_0050D6B0()->unk54;
    self->unk170 = ptr2->unk00;
    self->unk174 = ptr2->unk04;
    int result = ptr2->unk08;
    self->unk178 = result;
    return result;
}

// ============================================================================
// [VERIFIED] AITask_MonitorCustomLoopState::vfunc_41 (0x00534260, 278 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably updates a tracked target each frame, issuing a follow-up action when far and a timed signal when near.
// ============================================================================
// bin: pc
// va: 0x00534260
// what: Probably updates a tracked target each frame, issuing a follow-up action when far and a timed signal when near.
// how: read
// tool: claude-haiku
struct Unk_00534260_3 {
    float unk00; /* off 0x0 */
    float unk04; /* off 0x4 */
    float unk08; /* off 0x8 */
};
struct Unk_00534260_2 {
    int unk00;         /* off 0x0 */
    int unk04;         /* off 0x4 */
    float unk08;       /* off 0x8 */
    char pad_0C[9];    /* off 0xC */
    char unk15;        /* off 0x15 */
    char pad_16[0x14]; /* off 0x16 */
};
struct Unk_00534260_4 {
    void sub_00401200(unsigned v);
};
struct Unk_00534260;
struct Unk_00534260 {
    char pad_00[0x58];           /* off 0x0 */
    int unk58;                   /* off 0x58 */
    char pad_5C[0x164 - 0x5c];   /* off 0x5C */
    Unk_00534260_3 unk164;       /* off 0x164 */
    char pad_170[0x180 - 0x170]; /* off 0x170 */
    int unk180;                  /* off 0x180 */
    char pad_184[4];             /* off 0x184 */
    char unk188;                 /* off 0x188 */
    void *sub_0050D6C0(Unk_00534260_3 *e, Unk_00534260_2 *l);
    void sub_004F8070(int arg);
};

extern "C" char sub_0050F040(void);
extern "C" float DAT_00763FFC;
extern "C" void *__fastcall sub_0050D6B0(Unk_00534260 *self);
extern "C" void __fastcall sub_004F7C00(Unk_00534260 *self);
extern "C" char __fastcall sub_0050EDE0(Unk_00534260 *self);
extern "C" void __fastcall sub_004FA510(Unk_00534260_2 *self);
extern "C" int *sub_005709A0(void *p, int n, float s);
extern "C" void __fastcall sub_00501A30(void *self);
extern "C" int __fastcall sub_004F7C40(Unk_00534260 *self);

extern "C" void __fastcall sub_00534260(Unk_00534260 *s) {
    Unk_00534260_2 loc;
    int values[2];
    if (!s->unk188) {
        if (sub_0050F040())
            s->unk188 = 1;
    }
    Unk_00534260_3 *e = &s->unk164;
    Unk_00534260_3 *q = (Unk_00534260_3 *)((char *)sub_0050D6B0(s) + 0x64);
    float dx = q->unk00 - e->unk00;
    float dy = q->unk04 - e->unk04;
    float dz = q->unk08 - e->unk08;
    float sx = dx * dx;
    float S = sx + dz * dz + dy * dy;
    if (S > DAT_00763FFC) {
        sub_004F7C00(s);
        if (sub_0050EDE0(s)) {
            sub_004FA510(&loc);
            int *r = sub_005709A0(values, 1, 1.0f);
            loc.unk00 = r[0];
            loc.unk04 = r[1];
            loc.unk08 = 0.75f;
            loc.unk15 = 1;
            void *x = s->sub_0050D6C0(e, &loc);
            sub_00501A30(x);
        }
    } else {
        if (s->unk58 == 0)
            s->sub_004F8070(s->unk180 + 0x38);
        if (sub_004F7C40(s) != 1) {
            unsigned v = s->unk188 ? 0xF423Fu : 0x7D0u;
            ((Unk_00534260_4 *)&s->pad_184)->sub_00401200(v);
        }
    }
}

// ============================================================================
// [VERIFIED] AITask_MonitorCustomLoopState::vfunc_00 (0x00534420, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_MonitorCustomLoopState::vfunc_00 (0x00534420, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082452C[];

class AITask_MonitorCustomLoopState
{
public:
    virtual void* vfunc_00();
};

void* AITask_MonitorCustomLoopState::vfunc_00()
{
    return DAT_0082452C;
}

// ============================================================================
// [VERIFIED] AITask_MonitorCustomLoopState::vfunc_01 (0x00534430, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_MonitorCustomLoopState::vfunc_01 (0x00534430, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00534450(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_MonitorCustomLoopState
{
public:
    virtual void vfunc_00();
    virtual AITask_MonitorCustomLoopState* vfunc_01(int a1);
};

AITask_MonitorCustomLoopState* AITask_MonitorCustomLoopState::vfunc_01(int a1)
{
    sub_00534450();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

