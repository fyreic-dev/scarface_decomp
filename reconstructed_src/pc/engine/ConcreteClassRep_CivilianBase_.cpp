// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_CivilianBase_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<CivilianBase>::vfunc_01 (0x00589670, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00589670
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00589670.cpp --va 0x00589670 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VCivilianBase@@@@|vfunc_01@?$ConcreteClassRep@VCivilianBase@@@|vfunc_01@?$ConcreteClassRep@UCivilianBase@@@' --size 45

// Same machine code as ConcreteClassRep<CharacterObject>::vfunc_01 (0x00179120), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<CivilianBase>::vfunc_01 (0x00589670, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0057C550(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class CivilianBase;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<CivilianBase>::vfunc_01() {
    int value;

    value = sub_0043CE20(1072, m_Field28);
    if (value) {
        return ((Object *)value)->sub_0057C550(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<CivilianBase>::vfunc_02 (0x0058A2E0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionSurfaceType>::vfunc_02 (0x00011450), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<CivilianBase>::vfunc_02 (0x0058A2E0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00826D88;
extern "C" int DAT_00826D8C;
extern "C" char DAT_00825FEC[];
extern "C" int DAT_0082600C;
extern "C" void __cdecl sub_00589D10(void);
extern "C" void __cdecl sub_00492600(int, int);

class CivilianBase;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<CivilianBase>::vfunc_02()
{
    sub_00492600(DAT_0082600C, DAT_00826D88);
    DAT_00826D8C = (int)DAT_00825FEC;
    sub_00589D10();
}

