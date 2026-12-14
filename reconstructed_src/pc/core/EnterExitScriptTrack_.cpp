// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/EnterExitScriptTrack_.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_03 (0x00435B90, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_03 (0x000227A0), which was matched first;
// its addresses and names were swapped for this function's.
// FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_03 (0x00435B90, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00435BB0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace fight { class EnterExitScriptTrack; }

namespace FightTree { 
template <class T0> class FightActionController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual FightActionController<fight::EnterExitScriptTrack>* vfunc_03(int a1);
};
}

template <> FightTree::FightActionController<fight::EnterExitScriptTrack>* FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_03(int a1)
{
    sub_00435BB0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_18 (0x00643DB0, 13 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_18 (Proto 0x001FBF50), which was matched first;
// its addresses and names were swapped for this function's.
// FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_18 (Proto 0x00643DB0, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace fight { class EnterExitScriptTrack; }

namespace FightTree { 
template <class T0> class FightActionController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual int vfunc_18(int a1);
};
}

template <> int FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_18(int a1)
{
    *(int*)a1 = -65281;
    return a1;
}

// ============================================================================
// [VERIFIED] FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_08 (0x00645430, 25 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00645430
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00645430.cpp --va 0x00645430 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@?$FightActionController@VEnterExitScriptTrack@fight@@@FightTree@@|vfunc_08@?$FightActionController@' --size 25

// Same machine code as FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_08 (Proto 0x001F8300), which was matched first;
// its addresses and names were swapped for this function's.
// FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_08 (Proto 0x00645430, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007EB964[];

namespace fight {
class EnterExitScriptTrack;
}

namespace FightTree {
template <class T0> class FightActionController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1);
};
} // namespace FightTree

template <> int FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_08(int arg0) {
    int result;

    result = 0;
    if (arg0 >= 0) {
        if ((unsigned int)arg0 < (unsigned int)2) {
            result = DAT_007EB964[arg0];
        }
    }
    return result;
}

