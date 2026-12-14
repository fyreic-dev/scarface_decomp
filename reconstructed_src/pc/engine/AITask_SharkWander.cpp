// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_SharkWander.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_SharkWander::vfunc_41 (0x00512B80, 166 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Offsets the actor's position along its stored direction, builds a request from that direction, and submits the result.
// ============================================================================
// bin: pc
// va: 0x00512B80
// what: Offsets the actor's position along its stored direction, builds a request from that direction, and submits the result.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_00737760;
extern "C" float *__cdecl sub_005709A0(float *p, int n, float v);

struct Loc_004FA510 {
    void sub_004FA510();
};

struct Obj_00501A30 {
    void sub_00501A30();
};

struct Unk_00512B80_4 {
    volatile float unk00; /* off 0x0 */
    volatile float unk04; /* off 0x4 */
    volatile float unk08; /* off 0x8 */
};

struct Unk_00512B80_5 {
    float unk00; /* off 0x0 */
    float unk04; /* off 0x4 */
    float unk08; /* off 0x8 */
};

struct Unk_00512B80_2 {
    char pad_00[0x54];    /* off 0x0 */
    Unk_00512B80_4 unk54; /* off 0x54 */
    char pad_60[4];       /* off 0x60 */
    Unk_00512B80_5 unk64; /* off 0x64 */
};

struct Unk_00512B80_3 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
};

struct Frame_00512B80 {
    float L[3];
    float V[3];
    int T[11];
};

struct Class_00512B80 {
    Unk_00512B80_2 *sub_0050D6B0();
    Obj_00501A30 *sub_0050D6C0(float *a, void *b);
    void sub_00512B80();
};

void Class_00512B80::sub_00512B80() {
    Unk_00512B80_2 *p = sub_0050D6B0();
    Unk_00512B80_4 *a = &p->unk54;
    Frame_00512B80 f;
    f.L[0] = a->unk00 * DAT_00737760;
    f.L[1] = a->unk04 * DAT_00737760;
    f.L[2] = a->unk08 * DAT_00737760;
    Unk_00512B80_2 *q = sub_0050D6B0();
    Unk_00512B80_5 *qq = &q->unk64;
    float value2 = f.L[2] + qq->unk08;
    float value1 = f.L[1] + qq->unk04;
    float value0 = f.L[0] + qq->unk00;
    f.V[0] = value0;
    f.V[1] = value1;
    f.V[2] = value2;
    ((Loc_004FA510 *)f.T)->sub_004FA510();
    Unk_00512B80_3 *r = (Unk_00512B80_3 *)sub_005709A0(&f.L[0], 1, 1.0f);
    f.T[0] = r->unk00;
    f.T[1] = r->unk04;
    Obj_00501A30 *res = sub_0050D6C0(&f.V[0], f.T);
    res->sub_00501A30();
}

// ============================================================================
// [VERIFIED] AITask_SharkWander::vfunc_00 (0x005134A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_SharkWander::vfunc_00 (0x005134A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824660[];

class AITask_SharkWander
{
public:
    virtual void* vfunc_00();
};

void* AITask_SharkWander::vfunc_00()
{
    return DAT_00824660;
}

