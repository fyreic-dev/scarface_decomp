// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_HUDElement2_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<HUDElement2>::vfunc_01 (0x005BFF90, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005BFF90
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005BFF90.cpp --va 0x005BFF90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VHUDElement2@@@@|vfunc_01@?$ConcreteClassRep@VHUDElement2@@@|vfunc_01@?$ConcreteClassRep@UHUDElement2@@@' --size 42

// Same machine code as ConcreteClassRep<AttractPointTemplate>::vfunc_01 (0x0011AE30), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<HUDElement2>::vfunc_01 (0x005BFF90, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005A37F0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class HUDElement2;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<HUDElement2>::vfunc_01() {
    int value;

    value = sub_0043CE20(100, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005A37F0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<HUDElement2>::vfunc_02 (0x005BFFC0, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Fills in the script system's description of the HUDElement2 class and lists its fields.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BFFC0.cpp --va 0x005BFFC0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VHUDElement2@@@@|vfunc_02@?$ConcreteClassRep@VHUDElement2@@@|vfunc_02@?$ConcreteClassRep@UHUDElement2@@@'
// bin: pc
// va: 0x005BFFC0
// what: Fills in the script system's description of the HUDElement2 class and lists its fields.
// how: twin
// unit: byte twin of xb 0x001BD1A0 (ConcreteClassRep<HUDElement2>::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (transplanted from proto:0x00024510, nearest by portal/tools/similar.py) (the xb match), carried over by port_twins.py

// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00827FD0;
extern "C" int DAT_00827FD4;
extern "C" char DAT_007D4E70[];
extern "C" char DAT_007D4E78[];
extern "C" char DAT_0080F3E0[];
extern "C" int DAT_0080F400;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class HUDElement2;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<HUDElement2>::vfunc_02()
{
    sub_00492600(DAT_0080F400, DAT_00827FD0);
    DAT_00827FD4 = (int)DAT_0080F3E0;
    sub_00495A00((int)DAT_007D4E78, 8, 0, 0, 84, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007D4E70, 8, 0, 0, 88, 0, 0, 0, 0);
}

