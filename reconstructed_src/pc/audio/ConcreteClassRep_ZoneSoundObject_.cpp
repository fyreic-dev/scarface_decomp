// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/ConcreteClassRep_ZoneSoundObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<ZoneSoundObject>::vfunc_01 (0x005F0DA0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F0DA0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F0DA0.cpp --va 0x005F0DA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VZoneSoundObject@@@@|vfunc_01@?$ConcreteClassRep@VZoneSoundObject@@@|vfunc_01@?$ConcreteClassRep@UZoneSoundObject@@@' --size 42

// Same machine code as ConcreteClassRep<VehicleAITask>::vfunc_01 (0x0014A150), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<ZoneSoundObject>::vfunc_01 (0x005F0DA0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005F1B50(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class ZoneSoundObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<ZoneSoundObject>::vfunc_01() {
    int value;

    value = sub_0043CE20(40, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005F1B50(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<ZoneSoundObject>::vfunc_02 (0x005F0DD0, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<ZoneSoundObject>::vfunc_02 (0x001D7980), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005F0DD0
// what: Fills in the script system's description of the ZoneSoundObject class and lists its fields.
// tool: Claude Opus 5.5 (transplanted from proto:0x00024510, nearest by portal/tools/similar.py)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082B9AC;
extern "C" int DAT_0082B9B0;
extern "C" char DAT_007DB130[];
extern "C" char DAT_007DB140[];
extern "C" char DAT_0080F3E0[];
extern "C" int DAT_0080F400;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class ZoneSoundObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<ZoneSoundObject>::vfunc_02()
{
    sub_00492600(DAT_0080F400, DAT_0082B9AC);
    DAT_0082B9B0 = (int)DAT_0080F3E0;
    sub_00495A00((int)DAT_007DB140, 8, 0, 0, 32, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007DB130, 8, 0, 0, 36, 0, 0, 0, 0);
}

