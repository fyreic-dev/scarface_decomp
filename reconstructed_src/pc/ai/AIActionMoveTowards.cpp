// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionMoveTowards.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionMoveTowards::vfunc_06 (0x0052C5B0, 97 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds a temporary configuration from stored fields and sends a request to a linked object.
// ============================================================================
// bin: pc
// va: 0x0052C5B0
// what: Builds a temporary configuration from stored fields and sends a request to a linked object.
// how: read
// tool: claude-haiku
struct Temp {
    int a;
    int b;
    int c;
    unsigned char pad[9];
    unsigned char flag;
    unsigned char tail[0x16];
    void sub_004FA510();
};

struct Obj {
    void sub_004015D0();
};

struct F {
    void* sub_00574010(void* a, Temp* b);
};

struct Mem {
    void sub_00501A30();
};

struct Unk_0052C5B0_2 {
    int unk0;  /* off 0xc */
    int unk4;  /* off 0x10 */
};

struct Unk_0052C5B0 {
    char pad_00[0x8];    /* off 0x0 */
    void* unk08;         /* off 0x8 */
    char pad_0C[0x10];   /* off 0xc */
    int unk1C;           /* off 0x1c */
    int unk20;           /* off 0x20 */
    int unk24;           /* off 0x24 */
    int unk28;           /* off 0x28 */
    unsigned char unk2C; /* off 0x2c */
};

struct Self {
    int sub_0052C5B0();
};

int Self::sub_0052C5B0()
{
    Unk_0052C5B0* self = (Unk_0052C5B0*)this;
    Temp t;
    t.sub_004FA510();
    int value24 = self->unk24;
    int value28 = self->unk28;
    int value20 = self->unk20;
    unsigned char value2C = self->unk2C;
    Unk_0052C5B0_2* edi = (Unk_0052C5B0_2*)&self->pad_0C;
    t.a = value24;
    t.b = value28;
    t.c = value20;
    t.flag = value2C;
    if (self->unk1C != 0 || edi->unk0 != 0) {
        ((Obj*)(void*)edi)->sub_004015D0();
    }
    void* o = ((F*)(void*)self->unk08)->sub_00574010((void*)&edi->unk4, &t);
    ((Mem*)o)->sub_00501A30();
    return 0;
}

// ============================================================================
// [VERIFIED] AIActionMoveTowards::vfunc_07 (0x0052C620, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls sub_001655C0 on m_Field08 and calls sub_000F2770(1, 0) on the returned object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0052C620.cpp --va 0x0052C620 --bin pc --match 'vfunc_07@AIActionMoveTowards@@|vfunc_07@AIActionMoveTowards@'
// bin: pc
// va: 0x0052C620
// what: Calls sub_001655C0 on m_Field08 and calls sub_000F2770(1, 0) on the returned object.
// how: twin
// unit: byte twin of xb 0x00120A00 (AIActionMoveTowards::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Gemini 4 Neon (the xb match), carried over by port_twins.py

struct ResultObj_0052C620
{
    void sub_004FB480(int a1, int a2);
};

struct Field08_0052C620
{
    ResultObj_0052C620* sub_00574010();
};

class AIActionMoveTowards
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
    char m_pad04[0x4];
    Field08_0052C620* m_Field08; // +0x08
};

void AIActionMoveTowards::vfunc_07()
{
    m_Field08->sub_00574010()->sub_004FB480(1, 0);
}

// ============================================================================
// [VERIFIED] AIActionMoveTowards::vfunc_05 (0x0052CE00, 100 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes cached coordinates when needed and returns whether the linked object's position is within the stored radius.
// ============================================================================
// bin: pc
// va: 0x0052CE00
// what: Refreshes cached coordinates when needed and returns whether the linked object's position is within the stored radius.
// tool: gpt-6.1-sol
// how: read

struct Vec_0052CE00 {
    int i;
    float x;
    float y;
    float z;
    void sub_004015D0();
};

struct Obj_0052CE00 {
    char pad[0x64];
    float x, y, z;
};

struct Pt_0052CE00 {
    float x, y, z;
};

class Class_0052CE00 {
public:
    int sub_0052CE00();
    char pad0[8];
    Obj_0052CE00* m_08;
    Vec_0052CE00 m_0c;
    int m_1c;
    float m_20;
};

int Class_0052CE00::sub_0052CE00()
{
    Class_0052CE00* self = this;
    Vec_0052CE00* v = &self->m_0c;
    if (self->m_1c != 0 || v->i != 0) {
        v->sub_004015D0();
    }
    Obj_0052CE00* o = self->m_08;
    Pt_0052CE00* p = (Pt_0052CE00*)((char*)o + 0x64);
    float d0 = p->x - v->x;
    float d1 = p->y - v->y;
    float d2 = p->z - v->z;
    float s = self->m_20;
    float s2 = d0 * d0 + (d1 * d1 + d2 * d2);
    if (s2 <= s * s) return 1;
    return 0;
}

