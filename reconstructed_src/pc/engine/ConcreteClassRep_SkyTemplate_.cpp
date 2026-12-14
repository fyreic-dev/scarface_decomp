// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_SkyTemplate_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<SkyTemplate>::vfunc_01 (0x006186D0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006186D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006186D0.cpp --va 0x006186D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VSkyTemplate@@@@|vfunc_01@?$ConcreteClassRep@VSkyTemplate@@@|vfunc_01@?$ConcreteClassRep@USkyTemplate@@@' --size 42

// Same machine code as ConcreteClassRep<PositionObject>::vfunc_01 (0x0002DAB0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<SkyTemplate>::vfunc_01 (0x006186D0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00619E40(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class SkyTemplate;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<SkyTemplate>::vfunc_01() {
    int value;

    value = sub_0043CE20(44, m_Field28);
    if (value) {
        return ((Object *)value)->sub_00619E40(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<SkyTemplate>::vfunc_02 (0x00618700, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<SkyTemplate>::vfunc_02 (Proto 0x001C2400), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00618700
// what: Fills in the script system's description of the SkyTemplate class and lists its fields.
// tool: Claude Opus 5.5 (transplanted from proto:0x00024510, nearest by portal/tools/similar.py)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082D0FC;
extern "C" int DAT_0082D100;
extern "C" char DAT_007DEE48[];
extern "C" char DAT_007DEE54[];
extern "C" char DAT_0080F61C[];
extern "C" int DAT_0080F63C;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class SkyTemplate;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<SkyTemplate>::vfunc_02()
{
    sub_00492600(DAT_0080F63C, DAT_0082D0FC);
    DAT_0082D100 = (int)DAT_0080F61C;
    sub_00495A00((int)DAT_007DEE54, 8, 0, 0, 36, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007DEE48, 8, 0, 0, 40, 0, 0, 0, 0);
}

