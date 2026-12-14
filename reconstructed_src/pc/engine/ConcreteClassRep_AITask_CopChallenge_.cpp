// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_AITask_CopChallenge_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<AITask_CopChallenge>::vfunc_01 (0x00525A20, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00525A20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00525A20.cpp --va 0x00525A20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VAITask_CopChallenge@@@@|vfunc_01@?$ConcreteClassRep@VAITask_CopChallenge@@@|vfunc_01@?$ConcreteClassRep@UAITask_CopChallenge@@@' --size 45

// Same machine code as ConcreteClassRep<AITask_CopChallenge>::vfunc_01 (0x0011B5C0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<AITask_CopChallenge>::vfunc_01 (0x00525A20, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005308F0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class AITask_CopChallenge;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<AITask_CopChallenge>::vfunc_01() {
    int result;

    result = sub_0043CE20(212, m_Field28);
    if (result) {
        return ((Object *)result)->sub_005308F0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<AITask_CopChallenge>::vfunc_02 (0x00525A50, 61 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00525A50.cpp --va 0x00525A50 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VAITask_CopChallenge@@@@'
// bin: pc
// va: 0x00525A50
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// how: twin
// unit: byte twin of xb 0x0011B5F0 (xb_0011B5F0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_00824310;
extern "C" int DAT_00823DBC;
extern "C" int DAT_00824314;
extern "C" char DAT_00823D9C[];
extern "C" char DAT_007C9CE4[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class AITask_CopChallenge;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<AITask_CopChallenge>::vfunc_02()
{
    sub_00492600(DAT_00823DBC, DAT_00824310);
    DAT_00824314 = (int)DAT_00823D9C;
    sub_00495A00((int)DAT_007C9CE4, 4, 0, 0, 206, 0, 0, 0, 0);
}

