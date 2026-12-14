// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_HelicopterArtTemplate_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<HelicopterArtTemplate>::vfunc_01 (0x0061FA80, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0061FA80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0061FA80.cpp --va 0x0061FA80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VHelicopterArtTemplate@@@@|vfunc_01@?$ConcreteClassRep@VHelicopterArtTemplate@@@|vfunc_01@?$ConcreteClassRep@UHelicopterArtTemplate@@@' --size 45

// Same machine code as ConcreteClassRep<StatePropObject>::vfunc_01 (0x001EE600), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<HelicopterArtTemplate>::vfunc_01 (0x0061FA80, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0061CAE0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class HelicopterArtTemplate;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<HelicopterArtTemplate>::vfunc_01() {
    int value;

    value = sub_0043CE20(300, m_Field28);
    if (value) {
        return ((Object *)value)->sub_0061CAE0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<HelicopterArtTemplate>::vfunc_02 (0x0061FAB0, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionBehaviourTypeGroup>::vfunc_02 (0x00011400), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<HelicopterArtTemplate>::vfunc_02 (0x0061FAB0, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082D624;
extern "C" int DAT_0082D628;
extern "C" char DAT_0082D6E0[];
extern "C" int DAT_0082D700;
extern "C" void __cdecl sub_00492600(int, int);

class HelicopterArtTemplate;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<HelicopterArtTemplate>::vfunc_02()
{
    sub_00492600(DAT_0082D700, DAT_0082D624);
    DAT_0082D628 = (int)DAT_0082D6E0;
}

