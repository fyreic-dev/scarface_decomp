// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_VehicleDamageEffectProperties_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<VehicleDamageEffectProperties>::vfunc_01 (0x00627350, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00627350
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00627350.cpp --va 0x00627350 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VVehicleDamageEffectProperties@@@@|vfunc_01@?$ConcreteClassRep@VVehicleDamageEffectProperties@@@|vfunc_01@?$ConcreteClassRep@UVehicleDamageEffectProperties@@@' --size 45

// Same machine code as ConcreteClassRep<EmpireHUD>::vfunc_01 (0x001BD240), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<VehicleDamageEffectProperties>::vfunc_01 (0x00627350, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0062ED90(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class VehicleDamageEffectProperties;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<VehicleDamageEffectProperties>::vfunc_01() {
    int value;

    value = sub_0043CE20(128, m_Field28);
    if (value) {
        return ((Object *)value)->sub_0062ED90(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<VehicleDamageEffectProperties>::vfunc_02 (0x00627380, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionSurfaceType>::vfunc_02 (0x00011450), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<VehicleDamageEffectProperties>::vfunc_02 (0x00627380, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082DD68;
extern "C" int DAT_0082DD6C;
extern "C" char DAT_0080F3E0[];
extern "C" int DAT_0080F400;
extern "C" void __cdecl sub_00625BF0(void);
extern "C" void __cdecl sub_00492600(int, int);

class VehicleDamageEffectProperties;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<VehicleDamageEffectProperties>::vfunc_02()
{
    sub_00492600(DAT_0080F400, DAT_0082DD68);
    DAT_0082DD6C = (int)DAT_0080F3E0;
    sub_00625BF0();
}

