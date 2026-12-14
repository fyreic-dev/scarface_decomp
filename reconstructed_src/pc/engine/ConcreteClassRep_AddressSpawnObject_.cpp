// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_AddressSpawnObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<AddressSpawnObject>::vfunc_01 (0x00600F80, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00600F80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00600F80.cpp --va 0x00600F80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VAddressSpawnObject@@@@|vfunc_01@?$ConcreteClassRep@VAddressSpawnObject@@@|vfunc_01@?$ConcreteClassRep@UAddressSpawnObject@@@' --size 45

// Same machine code as ConcreteClassRep<AddressSpawnObject>::vfunc_01 (0x001E75C0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<AddressSpawnObject>::vfunc_01 (0x00600F80, 45 bytes)

struct Object {
    int sub_005F1C50(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class AddressSpawnObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<AddressSpawnObject>::vfunc_01() {
    int value;

    value = sub_0043CE20(544, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005F1C50(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<AddressSpawnObject>::vfunc_02 (0x00600FB0, 90 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00600FB0.cpp --va 0x00600FB0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VAddressSpawnObject@@@@'
// bin: pc
// va: 0x00600FB0
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// how: twin
// unit: byte twin of xb 0x001E75F0 (xb_001E75F0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082BDAC;
extern "C" int DAT_0082BCD0;
extern "C" int DAT_0082BDB0;
extern "C" char DAT_0082BCB0[];
extern "C" char DAT_007DBF44[];
extern "C" char DAT_007DBF5C[];
extern "C" char sub_005F2060[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class AddressSpawnObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<AddressSpawnObject>::vfunc_02()
{
    sub_00492600(DAT_0082BCD0, DAT_0082BDAC);
    DAT_0082BDB0 = (int)DAT_0082BCB0;
    sub_00495A00((int)DAT_007DBF5C, 8, 0, 0, 0, 0, 0, (int)sub_005F2060, 0);
    sub_00495A00((int)DAT_007DBF44, 6, 0, 0, 520, 0, 0, 0, 0);
}

