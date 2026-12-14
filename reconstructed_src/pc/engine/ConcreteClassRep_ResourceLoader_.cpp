// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_ResourceLoader_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<ResourceLoader>::vfunc_01 (0x006018A0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006018A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006018A0.cpp --va 0x006018A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VResourceLoader@@@@|vfunc_01@?$ConcreteClassRep@VResourceLoader@@@|vfunc_01@?$ConcreteClassRep@UResourceLoader@@@' --size 45

// Same machine code as ConcreteClassRep<WorldAmbienceSpawnObject>::vfunc_01 (0x001E7420), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<ResourceLoader>::vfunc_01 (0x006018A0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005FE510(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class ResourceLoader;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<ResourceLoader>::vfunc_01() {
    int result;

    result = sub_0043CE20(188, m_Field28);
    if (result) {
        return ((Object *)result)->sub_005FE510(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<ResourceLoader>::vfunc_02 (0x006018D0, 61 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Slot 2 of the class's ConcreteClassRep: calls sub_00070520 with two globals, stores a table address, then sub_00073780 with the class record.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006018D0.cpp --va 0x006018D0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VResourceLoader@@@@'
// bin: pc
// va: 0x006018D0
// what: Slot 2 of the class's ConcreteClassRep: calls sub_00070520 with two globals, stores a table address, then sub_00073780 with the class record.
// how: twin
// unit: byte twin of xb 0x001E7990 (xb_001E7990): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" int DAT_0082BF90;
extern "C" int DAT_0082BF94;
extern "C" char DAT_007DC360[];
extern "C" char DAT_0082BC2C[];
extern "C" int DAT_0082BC4C;
extern "C" char sub_005FE6C0[];
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class ResourceLoader;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<ResourceLoader>::vfunc_02()
{
    sub_00492600(DAT_0082BC4C, DAT_0082BF90);
    DAT_0082BF94 = (int)DAT_0082BC2C;
    sub_00495A00((int)DAT_007DC360, 8, 0, 0, 0, 0, 0, (int)sub_005FE6C0, 0);
}

