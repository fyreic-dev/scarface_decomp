// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_MiniHUDElement_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<MiniHUDElement>::vfunc_01 (0x005C0670, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C0670
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C0670.cpp --va 0x005C0670 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VMiniHUDElement@@@@|vfunc_01@?$ConcreteClassRep@VMiniHUDElement@@@|vfunc_01@?$ConcreteClassRep@UMiniHUDElement@@@' --size 42

// Same machine code as ConcreteClassRep<VehicleAITask>::vfunc_01 (0x0014A150), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<MiniHUDElement>::vfunc_01 (0x005C0670, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005AF6D0(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class MiniHUDElement;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<MiniHUDElement>::vfunc_01() {
    int value;

    value = sub_0043CE20(40, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005AF6D0(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<MiniHUDElement>::vfunc_02 (0x005C06A0, 65 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Registers the script class MiniHUDElement: links it to its parent class, sets its group and type code (7) and adds one field at +0x24 (0x73780).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C06A0.cpp --va 0x005C06A0 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VMiniHUDElement@@@'
// bin: pc
// va: 0x005C06A0
// what: Registers the script class MiniHUDElement: links it to its parent class, sets its group and type code (7) and adds one field at +0x24 (0x73780).
// how: twin
// unit: byte twin of xb 0x001BF510 (xb_001BF510): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" char DAT_0080F3E0[];
extern "C" char DAT_007D5128[];
extern "C" int DAT_0080F400;
extern "C" int DAT_008284A0;
extern "C" int DAT_008284A4;
extern "C" unsigned char DAT_008284A8;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class MiniHUDElement;

template <class T0> class ConcreteClassRep
{
public:
    void vfunc_02();
};

template <> void ConcreteClassRep<MiniHUDElement>::vfunc_02()
{
    sub_00492600(DAT_0080F400, DAT_008284A0);
    DAT_008284A4 = (int)DAT_0080F3E0;
    DAT_008284A8 = 7;
    sub_00495A00((int)DAT_007D5128, 8, 0, 0, 0x24, 0, 0, 0, 0);
}

