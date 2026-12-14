// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_AmbientSpawnObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<AmbientSpawnObject>::vfunc_01 (0x00601220, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00601220
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00601220.cpp --va 0x00601220 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VAmbientSpawnObject@@@@|vfunc_01@?$ConcreteClassRep@VAmbientSpawnObject@@@|vfunc_01@?$ConcreteClassRep@UAmbientSpawnObject@@@' --size 45

// Same machine code as ConcreteClassRep<TriggeredSpawnObject>::vfunc_01 (0x001E76B0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<AmbientSpawnObject>::vfunc_01 (0x00601220, 45 bytes)

struct Object {
    int sub_005F20A0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class AmbientSpawnObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<AmbientSpawnObject>::vfunc_01() {
    int value;

    value = sub_0043CE20(504, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005F20A0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<AmbientSpawnObject>::vfunc_02 (0x00601250, 90 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<AmbientSpawnObject>::vfunc_02 (0x001E7710), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00601250
// what: Fills in the script system's description of the AmbientSpawnObject class and lists its fields.
// tool: Claude Opus 5.5 (transplanted from xb:0x000268A0, nearest by portal/tools/similar.py)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082BE30;
extern "C" int DAT_0082BE34;
extern "C" char DAT_007DC1F4[];
extern "C" char DAT_007DC204[];
extern "C" char DAT_0082BCB0[];
extern "C" int DAT_0082BCD0;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class AmbientSpawnObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<AmbientSpawnObject>::vfunc_02()
{
    sub_00492600(DAT_0082BCD0, DAT_0082BE30);
    DAT_0082BE34 = (int)DAT_0082BCB0;
    sub_00495A00((int)DAT_007DC204, 2, 0, 0, 248, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007DC1F4, 2, 0, 0, 236, 0, 0, 0, 0);
}

