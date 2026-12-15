// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WatchRunningPed.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WatchRunningPed::vfunc_09 (0x004F89E0, 171 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: AI check: true when the given pedestrian passes its first test and a query built from this watcher's setting also succeeds against the shared table looked up on
// ============================================================================
// bin: pc
// va: 0x004F89E0
// what: AI check: true when the given pedestrian passes its first test and a query built from this watcher's setting also succeeds against the shared table looked up once.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_004F89E0.cpp --va 0x004F89E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@WatchRunningPed@'

// WatchRunningPed::vfunc_09 (PC 0x004F89E0, 171 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Ped_004F89E0
{
    bool sub_00575C00();
};

struct Query_004F89E0
{
    char m_Data[24];
    void sub_004014A0(int);
};

int* __cdecl sub_004F8860(void);
bool __cdecl sub_0050EE50(Query_004F89E0*, int, int, int);

class WatchRunningPed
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
    virtual int vfunc_09(Ped_004F89E0* a1, int a2);
    int m_Field04; // +0x04
};

int WatchRunningPed::vfunc_09(Ped_004F89E0* a1, int a2)
{
    static int* s_00823678 = sub_004F8860();
    if (a1->sub_00575C00()) {
        Query_004F89E0 query;
        query.sub_004014A0(m_Field04);
        if (sub_0050EE50(&query, a2, *s_00823678, 0))
            return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] WatchRunningPed::vfunc_07 (0x004F8FE0, 66 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F8FE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F8FE0.cpp --va 0x004F8FE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@WatchRunningPed@@|vfunc_07@WatchRunningPed@' --size 66

// unit: same source as xb 0x000F05C0 (WatchRunningPed::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// WatchRunningPed::vfunc_07 (0x000F05C0, 64 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field14 {
    bool sub_00401220();
    void sub_00401460(int, int);
};

extern "C" int __cdecl sub_00443A00(int);

class WatchRunningPed {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    bool sub_004F89E0(int, int);
    char m_pad04[0xC];
    int m_Field10;     // +0x10
    Field14 m_Field14; // +0x14
};

int WatchRunningPed::vfunc_07() {
    int value;

    value = sub_00443A00(m_Field10);
    if (sub_004F89E0(value, value + 100)) {
        m_Field14.sub_00401460(700, 1500);
    }
    return !m_Field14.sub_00401220();
}

