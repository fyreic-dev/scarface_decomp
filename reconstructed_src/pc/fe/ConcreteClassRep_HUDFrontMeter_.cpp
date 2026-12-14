// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_HUDFrontMeter_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<HUDFrontMeter>::vfunc_01 (0x005D24C0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D24C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D24C0.cpp --va 0x005D24C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VHUDFrontMeter@@@@|vfunc_01@?$ConcreteClassRep@VHUDFrontMeter@@@|vfunc_01@?$ConcreteClassRep@UHUDFrontMeter@@@' --size 45

// Same machine code as ConcreteClassRep<AttractPoint>::vfunc_01 (0x0011AE60), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<HUDFrontMeter>::vfunc_01 (0x005D24C0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005C8280(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class HUDFrontMeter;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<HUDFrontMeter>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(152, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_005C8280(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<HUDFrontMeter>::vfunc_02 (0x005D24F0, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<GenericWeaponHUD>::vfunc_02 (0x001BCB10), which was matched first;
// its addresses and names were swapped for this function's.
extern "C" int DAT_008292BC;
extern "C" int DAT_008292C0;
extern "C" unsigned char DAT_008292C4;
extern "C" char DAT_00829194[];
extern "C" int DAT_008291B4;
extern "C" unsigned char DAT_008291BC;
extern "C" void __cdecl sub_00492600(int, int);

class HUDFrontMeter;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<HUDFrontMeter>::vfunc_02()
{
    sub_00492600(DAT_008291B4, DAT_008292BC);
    DAT_008292C0 = (int)DAT_00829194;
    DAT_008292C4 = 22;
    DAT_008291BC = 22;
}

