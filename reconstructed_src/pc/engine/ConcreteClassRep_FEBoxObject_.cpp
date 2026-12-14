// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_FEBoxObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<FEBoxObject>::vfunc_01 (0x0043A730, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0043A730
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0043A730.cpp --va 0x0043A730 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VFEBoxObject@@@@|vfunc_01@?$ConcreteClassRep@VFEBoxObject@@@|vfunc_01@?$ConcreteClassRep@UFEBoxObject@@@' --size 42

// Same machine code as ConcreteClassRep<ActionMap>::vfunc_01 (0x00020A10), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<FEBoxObject>::vfunc_01 (0x0043A730, 42 bytes)

struct Unk_0043A760 {
    int sub_0043A760(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class Class_0043A730 {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char pad_04[0x24]; /* off 0x4 */
    char field_28;     /* off 0x28 */
};

int Class_0043A730::vfunc_01() {
    int value;

    value = sub_0043CE20(52, field_28);
    if (value) {
        return ((Unk_0043A760 *)value)->sub_0043A760(0, field_28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<FEBoxObject>::vfunc_02 (0x0043A790, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionSurfaceType>::vfunc_02 (0x00011450), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<FEBoxObject>::vfunc_02 (0x0043A790, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080C428;
extern "C" int DAT_0080C42C;
extern "C" char DAT_0080C2D4[];
extern "C" int DAT_0080C2F4;
extern "C" void __cdecl sub_00439E20(void);
extern "C" void __cdecl sub_00492600(int, int);

class FEBoxObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<FEBoxObject>::vfunc_02()
{
    sub_00492600(DAT_0080C2F4, DAT_0080C428);
    DAT_0080C42C = (int)DAT_0080C2D4;
    sub_00439E20();
}

