// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_DistanceBubble_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<DistanceBubble>::vfunc_01 (0x005C1150, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C1150
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C1150.cpp --va 0x005C1150 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VDistanceBubble@@@@|vfunc_01@?$ConcreteClassRep@VDistanceBubble@@@|vfunc_01@?$ConcreteClassRep@UDistanceBubble@@@' --size 42

// Same machine code as ConcreteClassRep<AITask_NearlyHitByCar>::vfunc_01 (0x0011B520), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<DistanceBubble>::vfunc_01 (0x005C1150, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005C2470(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class DistanceBubble;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<DistanceBubble>::vfunc_01() {
    int value;

    value = sub_0043CE20(124, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005C2470(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<DistanceBubble>::vfunc_02 (0x005C1180, 70 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Registers the script class DistanceBubble: links it to its parent class, sets its group and type codes and adds its fields (0x73780).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C1180.cpp --va 0x005C1180 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VDistanceBubble@'
// bin: pc
// va: 0x005C1180
// what: Registers the script class DistanceBubble: links it to its parent class, sets its group and type codes and adds its fields (0x73780).
// how: twin
// unit: byte twin of xb 0x001BFD20 (xb_001BFD20): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" char DAT_00827FB0[];
extern "C" char DAT_007D53E0[];
extern "C" int DAT_00827FD0;
extern "C" int DAT_00828810;
extern "C" int DAT_00828814;
extern "C" unsigned char DAT_00827FD8;
extern "C" unsigned char DAT_00828818;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class DistanceBubble;

template <class T0> class ConcreteClassRep
{
public:
    void vfunc_02();
};

template <> void ConcreteClassRep<DistanceBubble>::vfunc_02()
{
    sub_00492600(DAT_00827FD0, DAT_00828810);
    DAT_00828814 = (int)DAT_00827FB0;
    DAT_00828818 = 0x16;
    DAT_00827FD8 = 0x16;
    sub_00495A00((int)DAT_007D53E0, 8, 0, 0, 0x68, 0, 0, 0, 0);
}

