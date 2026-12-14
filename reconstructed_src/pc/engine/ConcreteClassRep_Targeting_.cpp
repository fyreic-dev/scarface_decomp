// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_Targeting_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<Targeting>::vfunc_01 (0x00610B00, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00610B00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00610B00.cpp --va 0x00610B00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VTargeting@@@@|vfunc_01@?$ConcreteClassRep@VTargeting@@@|vfunc_01@?$ConcreteClassRep@UTargeting@@@' --size 45

// Same machine code as ConcreteClassRep<Targeting>::vfunc_01 (0x001F61E0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<Targeting>::vfunc_01 (0x00610B00, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00611420(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class Targeting;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<Targeting>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(328, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_00611420(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<Targeting>::vfunc_02 (0x00610B30, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionSurfaceType>::vfunc_02 (0x00011450), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<Targeting>::vfunc_02 (0x00610B30, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082CD38;
extern "C" int DAT_0082CD3C;
extern "C" char DAT_0080F228[];
extern "C" int DAT_0080F248;
extern "C" void __cdecl sub_006107F0(void);
extern "C" void __cdecl sub_00492600(int, int);

class Targeting;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<Targeting>::vfunc_02()
{
    sub_00492600(DAT_0080F248, DAT_0082CD38);
    DAT_0082CD3C = (int)DAT_0080F228;
    sub_006107F0();
}

