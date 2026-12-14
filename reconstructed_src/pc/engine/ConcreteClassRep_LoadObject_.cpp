// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_LoadObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<LoadObject>::vfunc_01 (0x005DE190, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005DE190
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005DE190.cpp --va 0x005DE190 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VLoadObject@@@@|vfunc_01@?$ConcreteClassRep@VLoadObject@@@|vfunc_01@?$ConcreteClassRep@ULoadObject@@@' --size 42

// ConcreteClassRep<LoadObject>::vfunc_01 (0x005DE190, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005DC6D0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class LoadObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<LoadObject>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(44, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_005DC6D0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<LoadObject>::vfunc_02 (0x005DE1C0, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005DE1C0.cpp --va 0x005DE1C0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VLoadObject@@@@'
// bin: pc
// va: 0x005DE1C0
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// how: twin
// unit: byte twin of xb 0x001C7110 (xb_001C7110): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082A2F4;
extern "C" int DAT_0080F400;
extern "C" int DAT_0082A2F8;
extern "C" char DAT_0080F3E0[];
extern "C" char DAT_007D79B0[];
extern "C" char DAT_007D79C0[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class LoadObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<LoadObject>::vfunc_02()
{
    sub_00492600(DAT_0080F400, DAT_0082A2F4);
    DAT_0082A2F8 = (int)DAT_0080F3E0;
    sub_00495A00((int)DAT_007D79C0, 15, 0, 0, 40, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007D79B0, 8, 0, 0, 32, 0, 0, 0, 0);
}

