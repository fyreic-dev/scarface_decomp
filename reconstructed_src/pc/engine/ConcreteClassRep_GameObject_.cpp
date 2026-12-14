// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_GameObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<GameObject>::vfunc_01 (0x00446520, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a new GameObject for the class system: allocates 116 bytes and runs its constructor; null if the allocation fails.
// ============================================================================
// bin: pc
// va: 0x00446520
// what: Creates a new GameObject for the class system: allocates 116 bytes and runs its constructor; null if the allocation fails.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00446520.cpp --va 0x00446520 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VGameObject@@@@|vfunc_01@?$ConcreteClassRep@VGameObject@@@|vfunc_01@?$ConcreteClassRep@UGameObject@@@' --size 42

// origin-what: Creates a new GameObject for the class system: allocates 116 bytes and runs its constructor; null if the allocation fails.
// origin-how: twin
// unit: byte twin of xb 0x0002D490 (ConcreteClassRep<GameObject>::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ConcreteClassRep<GameObject>::vfunc_01 (0x0002D490, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00441F90(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class GameObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<GameObject>::vfunc_01() {
    int value;

    value = sub_0043CE20(116, m_Field28);
    if (value) {
        return ((Object *)value)->sub_00441F90(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<GameObject>::vfunc_02 (0x00446550, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00446550.cpp --va 0x00446550 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VGameObject@@@@|vfunc_02@?$ConcreteClassRep@VGameObject@@@|vfunc_02@?$ConcreteClassRep@UGameObject@@@'
// bin: pc
// va: 0x00446550
// unit: byte twin of xb 0x0002D4C0 (ConcreteClassRep<GameObject>::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: gemini-3.8-flash (the xb match), carried over by port_twins.py

// Same machine code as ConcreteClassRep<CollisionSurfaceType>::vfunc_02 (0x00011450), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<GameObject>::vfunc_02 (0x0002D4C0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080F038;
extern "C" int DAT_0080F03C;
extern "C" char DAT_0080F228[];
extern "C" int DAT_0080F248;
extern "C" void __cdecl sub_00446430(void);
extern "C" void __cdecl sub_00492600(int, int);

class GameObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<GameObject>::vfunc_02()
{
    sub_00492600(DAT_0080F248, DAT_0080F038);
    DAT_0080F03C = (int)DAT_0080F228;
    sub_00446430();
}

