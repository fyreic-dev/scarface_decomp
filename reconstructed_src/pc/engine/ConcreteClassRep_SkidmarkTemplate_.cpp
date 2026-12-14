// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_SkidmarkTemplate_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<SkidmarkTemplate>::vfunc_01 (0x00618490, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00618490
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00618490.cpp --va 0x00618490 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VSkidmarkTemplate@@@@|vfunc_01@?$ConcreteClassRep@VSkidmarkTemplate@@@|vfunc_01@?$ConcreteClassRep@USkidmarkTemplate@@@' --size 42

// Same machine code as ConcreteClassRep<PositionObject>::vfunc_01 (0x0002DAB0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<SkidmarkTemplate>::vfunc_01 (0x00618490, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00616820(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class SkidmarkTemplate;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<SkidmarkTemplate>::vfunc_01() {
    int value;

    value = sub_0043CE20(44, m_Field28);
    if (value) {
        return ((Object *)value)->sub_00616820(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<SkidmarkTemplate>::vfunc_02 (0x006184C0, 58 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006184C0.cpp --va 0x006184C0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VSkidmarkTemplate@@@@'
// bin: pc
// va: 0x006184C0
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// how: twin
// unit: byte twin of xb 0x001FD7B0 (xb_001FD7B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082D0A4;
extern "C" int DAT_0080F63C;
extern "C" int DAT_0082D0A8;
extern "C" char DAT_0080F61C[];
extern "C" char DAT_007DED44[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class SkidmarkTemplate;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<SkidmarkTemplate>::vfunc_02()
{
    sub_00492600(DAT_0080F63C, DAT_0082D0A4);
    DAT_0082D0A8 = (int)DAT_0080F61C;
    sub_00495A00((int)DAT_007DED44, 8, 0, 0, 36, 0, 0, 0, 0);
}

