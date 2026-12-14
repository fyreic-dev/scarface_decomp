// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_InventoryOwner_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<InventoryOwner>::vfunc_01 (0x0058A9F0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0058A9F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0058A9F0.cpp --va 0x0058A9F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VInventoryOwner@@@@|vfunc_01@?$ConcreteClassRep@VInventoryOwner@@@|vfunc_01@?$ConcreteClassRep@UInventoryOwner@@@' --size 45

// ConcreteClassRep<InventoryOwner>::vfunc_01 (0x0058A9F0, 45 bytes)

struct Object {
    int sub_005803E0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class InventoryOwner;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<InventoryOwner>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(172, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_005803E0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<InventoryOwner>::vfunc_02 (0x0058AA20, 61 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0058AA20.cpp --va 0x0058AA20 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VInventoryOwner@@@@'
// bin: pc
// va: 0x0058AA20
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// how: twin
// unit: byte twin of xb 0x0017AA80 (xb_0017AA80): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_008270E4;
extern "C" int DAT_0080F274;
extern "C" int DAT_008270E8;
extern "C" char DAT_0080F254[];
extern "C" char DAT_007D13A8[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class InventoryOwner;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<InventoryOwner>::vfunc_02()
{
    sub_00492600(DAT_0080F274, DAT_008270E4);
    DAT_008270E8 = (int)DAT_0080F254;
    sub_00495A00((int)DAT_007D13A8, 2, 0, 0, 168, 0, 0, 0, 0);
}

