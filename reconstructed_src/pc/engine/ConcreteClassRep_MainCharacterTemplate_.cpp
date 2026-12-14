// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_MainCharacterTemplate_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<MainCharacterTemplate>::vfunc_01 (0x006174F0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006174F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006174F0.cpp --va 0x006174F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VMainCharacterTemplate@@@@|vfunc_01@?$ConcreteClassRep@VMainCharacterTemplate@@@|vfunc_01@?$ConcreteClassRep@UMainCharacterTemplate@@@' --size 45

// Same machine code as ConcreteClassRep<InventoryOwner>::vfunc_01 (0x0017AA50), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<MainCharacterTemplate>::vfunc_01 (0x006174F0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_006157B0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class MainCharacterTemplate;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<MainCharacterTemplate>::vfunc_01() {
    int result;

    result = sub_0043CE20(172, m_Field28);
    if (result) {
        return ((Object *)result)->sub_006157B0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<MainCharacterTemplate>::vfunc_02 (0x00617520, 90 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00617520.cpp --va 0x00617520 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VMainCharacterTemplate@@@@'
// bin: pc
// va: 0x00617520
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then registers its fields (sub_00073780).
// how: twin
// unit: byte twin of xb 0x001FCD10 (xb_001FCD10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082CE68;
extern "C" int DAT_0082CE3C;
extern "C" int DAT_0082CE6C;
extern "C" char DAT_0082CE1C[];
extern "C" char DAT_007DE18C[];
extern "C" char DAT_007DE19C[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class MainCharacterTemplate;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<MainCharacterTemplate>::vfunc_02()
{
    sub_00492600(DAT_0082CE3C, DAT_0082CE68);
    DAT_0082CE6C = (int)DAT_0082CE1C;
    sub_00495A00((int)DAT_007DE19C, 8, 0, 0, 164, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007DE18C, 4, 0, 0, 168, 0, 0, 0, 0);
}

