// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_GenericWeaponHUD_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<GenericWeaponHUD>::vfunc_01 (0x005BFBA0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005BFBA0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005BFBA0.cpp --va 0x005BFBA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VGenericWeaponHUD@@@@|vfunc_01@?$ConcreteClassRep@VGenericWeaponHUD@@@|vfunc_01@?$ConcreteClassRep@UGenericWeaponHUD@@@' --size 45

// Same machine code as ConcreteClassRep<GenericWeaponHUD>::vfunc_01 (0x001BCAE0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<GenericWeaponHUD>::vfunc_01 (0x005BFBA0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005A3500(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class GenericWeaponHUD;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<GenericWeaponHUD>::vfunc_01() {
    int value;

    value = sub_0043CE20(272, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005A3500(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<GenericWeaponHUD>::vfunc_02 (0x005BFBD0, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<GenericWeaponHUD>::vfunc_02 (0x001BCB10), which was matched first;
// its addresses and names were swapped for this function's.
extern "C" int DAT_00827E9C;
extern "C" int DAT_00827EA0;
extern "C" unsigned char DAT_00827EA4;
extern "C" char DAT_00827FB0[];
extern "C" int DAT_00827FD0;
extern "C" unsigned char DAT_00827FD8;
extern "C" void __cdecl sub_00492600(int, int);

class GenericWeaponHUD;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<GenericWeaponHUD>::vfunc_02()
{
    sub_00492600(DAT_00827FD0, DAT_00827E9C);
    DAT_00827EA0 = (int)DAT_00827FB0;
    DAT_00827EA4 = 22;
    DAT_00827FD8 = 22;
}

