// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_HUDMissionReadout_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<HUDMissionReadout>::vfunc_01 (0x005D3220, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D3220
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D3220.cpp --va 0x005D3220 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VHUDMissionReadout@@@@|vfunc_01@?$ConcreteClassRep@VHUDMissionReadout@@@|vfunc_01@?$ConcreteClassRep@UHUDMissionReadout@@@' --size 45

// Same machine code as ConcreteClassRep<SaveGameController>::vfunc_01 (0x000CA100), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<HUDMissionReadout>::vfunc_01 (0x005D3220, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005D3220 {
    int sub_005CFD90(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class HUDMissionReadout;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<HUDMissionReadout>::vfunc_01() {
    int value;

    value = sub_0043CE20(196, m_Field28);
    if (value) {
        return ((Unk_005D3220 *)value)->sub_005CFD90(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<HUDMissionReadout>::vfunc_02 (0x005D3250, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<GenericWeaponHUD>::vfunc_02 (0x001BCB10), which was matched first;
// its addresses and names were swapped for this function's.
extern "C" int DAT_008297B8;
extern "C" int DAT_008297BC;
extern "C" unsigned char DAT_008297C0;
extern "C" char DAT_00829714[];
extern "C" int DAT_00829734;
extern "C" unsigned char DAT_0082973C;
extern "C" void __cdecl sub_00492600(int, int);

class HUDMissionReadout;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<HUDMissionReadout>::vfunc_02()
{
    sub_00492600(DAT_00829734, DAT_008297B8);
    DAT_008297BC = (int)DAT_00829714;
    DAT_008297C0 = 22;
    DAT_0082973C = 22;
}

