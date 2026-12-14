// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_Graph_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<Graph>::vfunc_01 (0x0043C070, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0043C070
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0043C070.cpp --va 0x0043C070 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VGraph@@@@|vfunc_01@?$ConcreteClassRep@VGraph@@@|vfunc_01@?$ConcreteClassRep@UGraph@@@' --size 42

// Same machine code as ConcreteClassRep<Graph>::vfunc_01 (0x00026870), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<Graph>::vfunc_01 (0x0043C070, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0043C070 {
    int sub_0043BE50(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class Graph;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<Graph>::vfunc_01() {
    int value;

    value = sub_0043CE20(64, m_Field28);
    if (value) {
        return ((Unk_0043C070 *)value)->sub_0043BE50(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<Graph>::vfunc_02 (0x0043C0A0, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0043C0A0.cpp --va 0x0043C0A0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VGraph@@@@|vfunc_02@?$ConcreteClassRep@VGraph@@@|vfunc_02@?$ConcreteClassRep@UGraph@@@'
// bin: pc
// va: 0x0043C0A0
// unit: byte twin of xb 0x000268A0 (ConcreteClassRep<Graph>::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ConcreteClassRep<Graph>::vfunc_02 (0x000268A0, 84 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080C7F4;
extern "C" int DAT_0080C7F8;
extern "C" char DAT_007BE1D4[];
extern "C" char DAT_007BE1DC[];
extern "C" char DAT_0080F228[];
extern "C" int DAT_0080F248;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class Graph;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<Graph>::vfunc_02()
{
    sub_00492600(DAT_0080F248, DAT_0080C7F4);
    DAT_0080C7F8 = (int)DAT_0080F228;
    sub_00495A00((int)DAT_007BE1DC, 2, 0, 0, 48, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007BE1D4, 2, 0, 0, 52, 0, 0, 0, 0);
}

