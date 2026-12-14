// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_CarDangerTask.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_CarDangerTask::vfunc_00 (0x0052EC60, 57 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052EC60
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052EC60.cpp --va 0x0052EC60 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@AITask_CarDangerTask@@|vfunc_00@AITask_CarDangerTask@' --size 57

// Same machine code as AITask_CarDangerTask::vfunc_00 (0x001226A0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CarDangerTask::vfunc_00 (0x0052EC60, 57 bytes)
// Calls and globals already use their real addresses.

struct Field04 {
    void sub_00401490();
};

struct FieldM54 {
    bool sub_0050D660();
};

struct Object {
    int sub_0050D6C0();
    int sub_006E7EA0();
};

struct Unk_0052EC60_2 {
    char pad_00[0x572]; /* off 0x0 */
    bool unk572;        /* off 0x572 */
};

class AITask_CarDangerTask {
  public:
    virtual void vfunc_00(int a1);
    Field04 m_Field04; // +0x04
    char m_pad05[0x7];
    int m_Field0C; // +0x0C
};

void AITask_CarDangerTask::vfunc_00(int a1) {
    FieldM54 *ptr;

    ptr = (FieldM54 *)((char *)this - 0x54);
    if (!ptr->sub_0050D660()) {
        m_Field0C = ((Object *)a1)->sub_006E7EA0();
    }
    ((Unk_0052EC60_2 *)((Object *)ptr)->sub_0050D6C0())->unk572 = true;
    m_Field04.sub_00401490();
}

// ============================================================================
// [VERIFIED] AITask_CarDangerTask::vfunc_01 (0x0052FA20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CarDangerTask::vfunc_01 (0x0052FA20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052F960(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_CarDangerTask
{
public:
    virtual void vfunc_00();
    virtual AITask_CarDangerTask* vfunc_01(int a1);
};

AITask_CarDangerTask* AITask_CarDangerTask::vfunc_01(int a1)
{
    sub_0052F960();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

