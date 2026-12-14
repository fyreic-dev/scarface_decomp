// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/ConcreteClassRep_PauseMenuPageControllerConfig_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<PauseMenuPageControllerConfig>::vfunc_01 (0x005E6F70, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E6F70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E6F70.cpp --va 0x005E6F70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VPauseMenuPageControllerConfig@@@@|vfunc_01@?$ConcreteClassRep@VPauseMenuPageControllerConfig@@@|vfunc_01@?$ConcreteClassRep@UPauseMenuPageControllerConfig@@@' --size 42

// Same machine code as ConcreteClassRep<AITask_NearlyHitByCar>::vfunc_01 (0x0011B520), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<PauseMenuPageControllerConfig>::vfunc_01 (0x005E6F70, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005E25E0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class PauseMenuPageControllerConfig;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<PauseMenuPageControllerConfig>::vfunc_01() {
    int value;

    value = sub_0043CE20(124, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005E25E0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<PauseMenuPageControllerConfig>::vfunc_02 (0x005E6FA0, 39 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<SaveGameObject>::vfunc_02 (0x000CA0D0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<PauseMenuPageControllerConfig>::vfunc_02 (0x005E6FA0, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082A994[];
extern "C" int DAT_0082A9B4;
extern "C" int DAT_0082AC1C;
extern "C" int DAT_0082AC20;
extern "C" unsigned char DAT_0082AC24;
extern "C" void __cdecl sub_00492600(int, int);

class PauseMenuPageControllerConfig;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<PauseMenuPageControllerConfig>::vfunc_02()
{
    sub_00492600(DAT_0082A9B4, DAT_0082AC1C);
    DAT_0082AC20 = (int)DAT_0082A994;
    DAT_0082AC24 = 7;
}

