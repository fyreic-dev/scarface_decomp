// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_PauseMenuPage_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<PauseMenuPage>::vfunc_01 (0x005E64C0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E64C0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E64C0.cpp --va 0x005E64C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VPauseMenuPage@@@@|vfunc_01@?$ConcreteClassRep@VPauseMenuPage@@@|vfunc_01@?$ConcreteClassRep@UPauseMenuPage@@@' --size 42

// Same machine code as ConcreteClassRep<AITask_NearlyHitByCar>::vfunc_01 (0x0011B520), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<PauseMenuPage>::vfunc_01 (0x005E64C0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005E1B50(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class PauseMenuPage;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<PauseMenuPage>::vfunc_01() {
    int value;

    value = sub_0043CE20(124, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005E1B50(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<PauseMenuPage>::vfunc_02 (0x005E64F0, 91 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces, stores a table address and a kind byte, then registers its fields.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E64F0.cpp --va 0x005E64F0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VPauseMenuPage@@'
// bin: pc
// va: 0x005E64F0
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces, stores a table address and a kind byte, then registers its fields.
// how: twin
// unit: byte twin of xb 0x001CE120 (xb_001CE120): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082A9B4;
extern "C" int DAT_00827FD0;
extern "C" int DAT_0082A9B8;
extern "C" char DAT_00827FB0[];
extern "C" char DAT_007D96CC[];
extern "C" char DAT_007D96D8[];
extern "C" char DAT_0082A9BC;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class PauseMenuPage;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<PauseMenuPage>::vfunc_02()
{
    sub_00492600(DAT_00827FD0, DAT_0082A9B4);
    DAT_0082A9B8 = (int)DAT_00827FB0;
    DAT_0082A9BC = 7;
    sub_00495A00((int)DAT_007D96D8, 2, 0, 0, 116, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007D96CC, 4, 0, 0, 120, 0, 0, 0, 0);
}

