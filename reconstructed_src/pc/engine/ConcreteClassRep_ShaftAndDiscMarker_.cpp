// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_ShaftAndDiscMarker_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<ShaftAndDiscMarker>::vfunc_01 (0x005E7E70, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E7E70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E7E70.cpp --va 0x005E7E70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VShaftAndDiscMarker@@@@|vfunc_01@?$ConcreteClassRep@VShaftAndDiscMarker@@@|vfunc_01@?$ConcreteClassRep@UShaftAndDiscMarker@@@' --size 45

// Same machine code as ConcreteClassRep<ShaftAndDiscMarker>::vfunc_01 (0x001CF090), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<ShaftAndDiscMarker>::vfunc_01 (0x005E7E70, 45 bytes)

struct Object {
    int sub_005E7B80(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class ShaftAndDiscMarker;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<ShaftAndDiscMarker>::vfunc_01() {
    int value;

    value = sub_0043CE20(224, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005E7B80(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<ShaftAndDiscMarker>::vfunc_02 (0x005E7EA0, 90 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E7EA0.cpp --va 0x005E7EA0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VShaftAndDiscMarker@@@@'
// bin: pc
// va: 0x005E7EA0
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// how: twin
// unit: byte twin of xb 0x001CF0C0 (xb_001CF0C0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082AD6C;
extern "C" int DAT_0082AD14;
extern "C" int DAT_0082AD70;
extern "C" char DAT_0082ACF4[];
extern "C" char DAT_007D9AF0[];
extern "C" char DAT_007D9AFC[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class ShaftAndDiscMarker;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<ShaftAndDiscMarker>::vfunc_02()
{
    sub_00492600(DAT_0082AD14, DAT_0082AD6C);
    DAT_0082AD70 = (int)DAT_0082ACF4;
    sub_00495A00((int)DAT_007D9AFC, 2, 0, 0, 216, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007D9AF0, 4, 0, 0, 221, 0, 0, 0, 0);
}

