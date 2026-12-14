// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_CharacterObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<CharacterObject>::vfunc_01 (0x005885C0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005885C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005885C0.cpp --va 0x005885C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VCharacterObject@@@@|vfunc_01@?$ConcreteClassRep@VCharacterObject@@@|vfunc_01@?$ConcreteClassRep@UCharacterObject@@@' --size 45

// Same machine code as ConcreteClassRep<CharacterObject>::vfunc_01 (0x00179120), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<CharacterObject>::vfunc_01 (0x005885C0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00573870(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class CharacterObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<CharacterObject>::vfunc_01() {
    int value;

    value = sub_0043CE20(1072, m_Field28);
    if (value) {
        return ((Object *)value)->sub_00573870(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<CharacterObject>::vfunc_02 (0x00589580, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CollisionSurfaceType>::vfunc_02 (0x00011450), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<CharacterObject>::vfunc_02 (0x00589580, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082600C;
extern "C" int DAT_00826010;
extern "C" char DAT_008270C4[];
extern "C" int DAT_008270E4;
extern "C" void __cdecl sub_00588AF0(void);
extern "C" void __cdecl sub_00492600(int, int);

class CharacterObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<CharacterObject>::vfunc_02()
{
    sub_00492600(DAT_008270E4, DAT_0082600C);
    DAT_00826010 = (int)DAT_008270C4;
    sub_00588AF0();
}

