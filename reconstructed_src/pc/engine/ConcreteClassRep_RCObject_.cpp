// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_RCObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<RCObject>::vfunc_01 (0x00447100, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a new RCObject for the class system: allocates 176 bytes and runs its constructor; null if the allocation fails.
// ============================================================================
// bin: pc
// va: 0x00447100
// what: Creates a new RCObject for the class system: allocates 176 bytes and runs its constructor; null if the allocation fails.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00447100.cpp --va 0x00447100 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VRCObject@@@@|vfunc_01@?$ConcreteClassRep@VRCObject@@@|vfunc_01@?$ConcreteClassRep@URCObject@@@' --size 45

// origin-what: Creates a new RCObject for the class system: allocates 176 bytes and runs its constructor; null if the allocation fails.
// origin-how: twin
// unit: byte twin of xb 0x0002DB70 (ConcreteClassRep<RCObject>::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ConcreteClassRep<RCObject>::vfunc_01 (0x0002DB70, 45 bytes)

struct Object {
    int sub_00443500(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class RCObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<RCObject>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(176, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_00443500(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<RCObject>::vfunc_02 (0x00447130, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionBehaviourTypeGroup>::vfunc_02 (0x00011400), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<RCObject>::vfunc_02 (0x00447130, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080F350;
extern "C" int DAT_0080F354;
extern "C" char DAT_0080F254[];
extern "C" int DAT_0080F274;
extern "C" void __cdecl sub_00492600(int, int);

class RCObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<RCObject>::vfunc_02()
{
    sub_00492600(DAT_0080F274, DAT_0080F350);
    DAT_0080F354 = (int)DAT_0080F254;
}

