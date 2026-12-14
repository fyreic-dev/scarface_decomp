// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_ParticleEffectObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<ParticleEffectObject>::vfunc_01 (0x005EB850, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005EB850
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005EB850.cpp --va 0x005EB850 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VParticleEffectObject@@@@|vfunc_01@?$ConcreteClassRep@VParticleEffectObject@@@|vfunc_01@?$ConcreteClassRep@UParticleEffectObject@@@' --size 45

// Same machine code as ConcreteClassRep<HUDHeatMeter>::vfunc_01 (0x001BE0F0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<ParticleEffectObject>::vfunc_01 (0x005EB850, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005EAC90(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class ParticleEffectObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<ParticleEffectObject>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(180, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_005EAC90(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<ParticleEffectObject>::vfunc_02 (0x005EB880, 64 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005EB880.cpp --va 0x005EB880 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VParticleEffectObject@@@@'
// bin: pc
// va: 0x005EB880
// what: Slot 2 of the class's ConcreteClassRep: links its namespaces (two globals), stores a table address, then sub_00073780 with the class record.
// how: twin
// unit: byte twin of xb 0x001D2B50 (xb_001D2B50): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082B034;
extern "C" int DAT_0080F350;
extern "C" int DAT_0082B038;
extern "C" char DAT_0080F330[];
extern "C" char DAT_007DA0A4[];
extern "C" char sub_005E11A0[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class ParticleEffectObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<ParticleEffectObject>::vfunc_02()
{
    sub_00492600(DAT_0080F350, DAT_0082B034);
    DAT_0082B038 = (int)DAT_0080F330;
    sub_00495A00((int)DAT_007DA0A4, 8, 0, 0, 176, 0, (int)sub_005E11A0, 0, 0);
}

