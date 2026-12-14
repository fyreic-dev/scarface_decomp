// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_InventoryBox_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<InventoryBox>::vfunc_01 (0x0058A7B0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0058A7B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0058A7B0.cpp --va 0x0058A7B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VInventoryBox@@@@|vfunc_01@?$ConcreteClassRep@VInventoryBox@@@|vfunc_01@?$ConcreteClassRep@UInventoryBox@@@' --size 42

// Same machine code as ConcreteClassRep<AIStimulusTable>::vfunc_01 (0x00119B80), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<InventoryBox>::vfunc_01 (0x0058A7B0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0058A7B0 {
    int sub_0057FF00(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class InventoryBox;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<InventoryBox>::vfunc_01() {
    int value;

    value = sub_0043CE20(72, m_Field28);
    if (value) {
        return ((Unk_0058A7B0 *)value)->sub_0057FF00(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<InventoryBox>::vfunc_02 (0x0058A7E0, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0058A7E0.cpp --va 0x0058A7E0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VInventoryBox@@@@'
// bin: pc
// va: 0x0058A7E0
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// how: twin
// unit: byte twin of xb 0x0017A8B0 (xb_0017A8B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_00826FB0;
extern "C" int DAT_0080EFE0;
extern "C" int DAT_00826FB4;
extern "C" char DAT_0080EFC0[];
extern "C" char DAT_007D1284[];
extern "C" char DAT_007D1298[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class InventoryBox;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<InventoryBox>::vfunc_02()
{
    sub_00492600(DAT_0080EFE0, DAT_00826FB0);
    DAT_00826FB4 = (int)DAT_0080EFC0;
    sub_00495A00((int)DAT_007D1298, 2, 0, 0, 64, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007D1284, 8, 0, 0, 68, 0, 0, 0, 0);
}

