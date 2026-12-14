// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_TrapezoidTemplate_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<TrapezoidTemplate>::vfunc_01 (0x00618BB0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00618BB0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00618BB0.cpp --va 0x00618BB0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VTrapezoidTemplate@@@@|vfunc_01@?$ConcreteClassRep@VTrapezoidTemplate@@@|vfunc_01@?$ConcreteClassRep@UTrapezoidTemplate@@@' --size 42

// Same machine code as ConcreteClassRep<CarAITask>::vfunc_01 (0x00149E40), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<TrapezoidTemplate>::vfunc_01 (0x00618BB0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00619F90(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class TrapezoidTemplate;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<TrapezoidTemplate>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(52, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_00619F90(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<TrapezoidTemplate>::vfunc_02 (0x00618BE0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionSurfaceType>::vfunc_02 (0x00011450), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<TrapezoidTemplate>::vfunc_02 (0x00618BE0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082D180;
extern "C" int DAT_0082D184;
extern "C" char DAT_0080F61C[];
extern "C" int DAT_0080F63C;
extern "C" void __cdecl sub_00618AC0(void);
extern "C" void __cdecl sub_00492600(int, int);

class TrapezoidTemplate;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<TrapezoidTemplate>::vfunc_02()
{
    sub_00492600(DAT_0080F63C, DAT_0082D180);
    DAT_0082D184 = (int)DAT_0080F61C;
    sub_00618AC0();
}

