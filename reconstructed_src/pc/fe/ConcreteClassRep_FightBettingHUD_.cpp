// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ConcreteClassRep_FightBettingHUD_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<FightBettingHUD>::vfunc_01 (0x005BF990, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a new FightBettingHUD for the class system: allocates 568 bytes and runs its constructor; null if the allocation fails.
// ============================================================================
// bin: pc
// va: 0x005BF990
// what: Creates a new FightBettingHUD for the class system: allocates 568 bytes and runs its constructor; null if the allocation fails.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005BF990.cpp --va 0x005BF990 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VFightBettingHUD@@@@|vfunc_01@?$ConcreteClassRep@VFightBettingHUD@@@|vfunc_01@?$ConcreteClassRep@UFightBettingHUD@@@' --size 45

// origin-what: Creates a new FightBettingHUD for the class system: allocates 568 bytes and runs its constructor; null if the allocation fails.
// origin-how: twin
// unit: byte twin of xb 0x001BC9D0 (ConcreteClassRep<FightBettingHUD>::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ConcreteClassRep<FightBettingHUD>::vfunc_01 (0x001BC9D0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005A0160(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class FightBettingHUD;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<FightBettingHUD>::vfunc_01() {
    int value;

    value = sub_0043CE20(568, m_Field28);
    if (value) {
        return ((Object *)value)->sub_005A0160(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<FightBettingHUD>::vfunc_02 (0x005BF9C0, 39 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<SaveGameObject>::vfunc_02 (0x000CA0D0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<FightBettingHUD>::vfunc_02 (0x005BF9C0, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00828480[];
extern "C" int DAT_008284A0;
extern "C" int DAT_00827D94;
extern "C" int DAT_00827D98;
extern "C" unsigned char DAT_00827D9C;
extern "C" void __cdecl sub_00492600(int, int);

class FightBettingHUD;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<FightBettingHUD>::vfunc_02()
{
    sub_00492600(DAT_008284A0, DAT_00827D94);
    DAT_00827D98 = (int)DAT_00828480;
    DAT_00827D9C = 7;
}

