// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_WakeTemplate_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<WakeTemplate>::vfunc_01 (0x00618E50, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00618E50
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00618E50.cpp --va 0x00618E50 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VWakeTemplate@@@@|vfunc_01@?$ConcreteClassRep@VWakeTemplate@@@|vfunc_01@?$ConcreteClassRep@UWakeTemplate@@@' --size 42

// Same machine code as ConcreteClassRep<PositionObject>::vfunc_01 (0x0002DAB0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<WakeTemplate>::vfunc_01 (0x00618E50, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0061A4D0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class WakeTemplate;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<WakeTemplate>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(44, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_0061A4D0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<WakeTemplate>::vfunc_02 (0x00618E80, 58 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00618E80.cpp --va 0x00618E80 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VWakeTemplate@@@@'
// bin: pc
// va: 0x00618E80
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// how: twin
// unit: byte twin of xb 0x001FDDF0 (xb_001FDDF0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082D1D8;
extern "C" int DAT_0080F63C;
extern "C" int DAT_0082D1DC;
extern "C" char DAT_0080F61C[];
extern "C" char DAT_007DF128[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class WakeTemplate;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<WakeTemplate>::vfunc_02()
{
    sub_00492600(DAT_0080F63C, DAT_0082D1D8);
    DAT_0082D1DC = (int)DAT_0080F61C;
    sub_00495A00((int)DAT_007DF128, 8, 0, 0, 36, 0, 0, 0, 0);
}

