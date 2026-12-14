// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_ActionMap_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<ActionMap>::vfunc_01 (0x0042F710, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0042F710
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0042F710.cpp --va 0x0042F710 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VActionMap@@@@|vfunc_01@?$ConcreteClassRep@VActionMap@@@|vfunc_01@?$ConcreteClassRep@UActionMap@@@' --size 42

// Same machine code as ConcreteClassRep<ActionMap>::vfunc_01 (0x00020A10), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<ActionMap>::vfunc_01 (0x0042F710, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0042C3A0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class ActionMap;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<ActionMap>::vfunc_01() {
    int result;

    result = sub_0043CE20(60, m_Field28);
    if (result) {
        return ((Object *)result)->sub_0042C3A0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<ActionMap>::vfunc_02 (0x0042F740, 91 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Static initialiser for ActionMap's class record: fills in two of its fields (one through sub_00070520) at program start.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0042F740.cpp --va 0x0042F740 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VActionMap@@@@|vfunc_02@?$ConcreteClassRep@VActionMap@@@|vfunc_02@?$ConcreteClassRep@UActionMap@@@'
// bin: pc
// va: 0x0042F740
// what: Static initialiser for ActionMap's class record: fills in two of its fields (one through sub_00070520) at program start.
// how: twin
// unit: byte twin of xb 0x00020A40 (ConcreteClassRep<ActionMap>::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ConcreteClassRep<ActionMap>::vfunc_02 (0x00020A40, 91 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080A2D8;
extern "C" int DAT_0080A2DC;
extern "C" unsigned char DAT_0080A2E0;
extern "C" char DAT_007BD09C[];
extern "C" char DAT_007BD0A8[];
extern "C" char DAT_0080F3E0[];
extern "C" int DAT_0080F400;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class ActionMap;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<ActionMap>::vfunc_02()
{
    sub_00492600(DAT_0080F400, DAT_0080A2D8);
    DAT_0080A2DC = (int)DAT_0080F3E0;
    DAT_0080A2E0 = 2;
    sub_00495A00((int)DAT_007BD0A8, 4, 0, 0, 40, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007BD09C, 4, 0, 0, 41, 0, 0, 0, 0);
}

