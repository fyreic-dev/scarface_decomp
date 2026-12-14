// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_IntimidationHUD_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<IntimidationHUD>::vfunc_01 (0x005C0570, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C0570
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C0570.cpp --va 0x005C0570 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VIntimidationHUD@@@@|vfunc_01@?$ConcreteClassRep@VIntimidationHUD@@@|vfunc_01@?$ConcreteClassRep@UIntimidationHUD@@@' --size 45

// Same machine code as ConcreteClassRep<IntimidationHUD>::vfunc_01 (0x001BEC10), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<IntimidationHUD>::vfunc_01 (0x005C0570, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005A7C00(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class IntimidationHUD;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<IntimidationHUD>::vfunc_01() {
    int value;

    value = sub_0043CE20(1360, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005A7C00(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<IntimidationHUD>::vfunc_02 (0x005C05A0, 68 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Registers the script class IntimidationHUD: links it to its parent class, sets its group and type code (22) and adds one field at +0x54C (0x73780).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C05A0.cpp --va 0x005C05A0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VIntimidationHUD@@@'
// bin: pc
// va: 0x005C05A0
// what: Registers the script class IntimidationHUD: links it to its parent class, sets its group and type code (22) and adds one field at +0x54C (0x73780).
// how: twin
// unit: byte twin of xb 0x001BEC40 (xb_001BEC40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" char DAT_00827FB0[];
extern "C" char DAT_007D50E4[];
extern "C" int DAT_00827FD0;
extern "C" int DAT_00828398;
extern "C" int DAT_0082839C;
extern "C" unsigned char DAT_008283A0;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class IntimidationHUD;

template <class T0> class ConcreteClassRep
{
public:
    void vfunc_02();
};

template <> void ConcreteClassRep<IntimidationHUD>::vfunc_02()
{
    sub_00492600(DAT_00827FD0, DAT_00828398);
    DAT_0082839C = (int)DAT_00827FB0;
    DAT_008283A0 = 0x16;
    sub_00495A00((int)DAT_007D50E4, 4, 0, 0, 0x54C, 0, 0, 0, 0);
}

