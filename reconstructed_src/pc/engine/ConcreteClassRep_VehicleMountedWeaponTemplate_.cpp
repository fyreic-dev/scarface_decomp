// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_VehicleMountedWeaponTemplate_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<VehicleMountedWeaponTemplate>::vfunc_01 (0x00624C00, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00624C00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00624C00.cpp --va 0x00624C00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VVehicleMountedWeaponTemplate@@@@|vfunc_01@?$ConcreteClassRep@VVehicleMountedWeaponTemplate@@@|vfunc_01@?$ConcreteClassRep@UVehicleMountedWeaponTemplate@@@' --size 45

// Same machine code as ConcreteClassRep<EmpireHUD>::vfunc_01 (0x001BD240), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<VehicleMountedWeaponTemplate>::vfunc_01 (0x00624C00, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0062B420(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class VehicleMountedWeaponTemplate;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<VehicleMountedWeaponTemplate>::vfunc_01() {
    int value;

    value = sub_0043CE20(128, m_Field28);
    if (value) {
        return ((Object *)value)->sub_0062B420(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<VehicleMountedWeaponTemplate>::vfunc_02 (0x00624C30, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionSurfaceType>::vfunc_02 (0x00011450), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<VehicleMountedWeaponTemplate>::vfunc_02 (0x00624C30, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082DAA8;
extern "C" int DAT_0082DAAC;
extern "C" char DAT_0082D744[];
extern "C" int DAT_0082D764;
extern "C" void __cdecl sub_00622D70(void);
extern "C" void __cdecl sub_00492600(int, int);

class VehicleMountedWeaponTemplate;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<VehicleMountedWeaponTemplate>::vfunc_02()
{
    sub_00492600(DAT_0082D764, DAT_0082DAA8);
    DAT_0082DAAC = (int)DAT_0082D744;
    sub_00622D70();
}

