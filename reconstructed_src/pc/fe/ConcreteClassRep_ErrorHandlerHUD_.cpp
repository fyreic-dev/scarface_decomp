// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_ErrorHandlerHUD_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<ErrorHandlerHUD>::vfunc_01 (0x005D14A0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D14A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D14A0.cpp --va 0x005D14A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VErrorHandlerHUD@@@@|vfunc_01@?$ConcreteClassRep@VErrorHandlerHUD@@@|vfunc_01@?$ConcreteClassRep@UErrorHandlerHUD@@@' --size 45

// Same machine code as ConcreteClassRep<EmpireHUD>::vfunc_01 (0x001BD240), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<ErrorHandlerHUD>::vfunc_01 (0x005D14A0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005C3A40(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class ErrorHandlerHUD;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<ErrorHandlerHUD>::vfunc_01() {
    int value;

    value = sub_0043CE20(128, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005C3A40(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<ErrorHandlerHUD>::vfunc_02 (0x005D14D0, 39 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<SaveGameObject>::vfunc_02 (0x000CA0D0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<ErrorHandlerHUD>::vfunc_02 (0x005D14D0, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827FB0[];
extern "C" int DAT_00827FD0;
extern "C" int DAT_00829104;
extern "C" int DAT_00829108;
extern "C" unsigned char DAT_0082910C;
extern "C" void __cdecl sub_00492600(int, int);

class ErrorHandlerHUD;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<ErrorHandlerHUD>::vfunc_02()
{
    sub_00492600(DAT_00827FD0, DAT_00829104);
    DAT_00829108 = (int)DAT_00827FB0;
    DAT_0082910C = 7;
}

