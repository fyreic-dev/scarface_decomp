// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_TraceFireObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<TraceFireObject>::vfunc_01 (0x005EC4F0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005EC4F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005EC4F0.cpp --va 0x005EC4F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VTraceFireObject@@@@|vfunc_01@?$ConcreteClassRep@VTraceFireObject@@@|vfunc_01@?$ConcreteClassRep@UTraceFireObject@@@' --size 45

// Same machine code as ConcreteClassRep<TraceFireObject>::vfunc_01 (0x001D35C0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<TraceFireObject>::vfunc_01 (0x005EC4F0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005ECC20(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class TraceFireObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<TraceFireObject>::vfunc_01() {
    int result;

    result = sub_0043CE20(280, m_Field28);
    if (result) {
        return ((Object *)result)->sub_005ECC20(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<TraceFireObject>::vfunc_02 (0x005EC520, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionBehaviourTypeGroup>::vfunc_02 (0x00011400), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<TraceFireObject>::vfunc_02 (0x005EC520, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082B2F4;
extern "C" int DAT_0082B2F8;
extern "C" char DAT_0080F330[];
extern "C" int DAT_0080F350;
extern "C" void __cdecl sub_00492600(int, int);

class TraceFireObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<TraceFireObject>::vfunc_02()
{
    sub_00492600(DAT_0080F350, DAT_0082B2F4);
    DAT_0082B2F8 = (int)DAT_0080F330;
}

