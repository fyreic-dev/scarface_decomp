// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WeaponGroupCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WeaponGroupCondition::vfunc_08 (0x0040F6B0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponGroupCondition::vfunc_08 (0x0040F6B0, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD454;

class WeaponGroupCondition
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
    virtual int vfunc_08(int a1);
};

int WeaponGroupCondition::vfunc_08(int a1)
{
    return *(int*)(DAT_007FD454 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] WeaponGroupCondition::vfunc_03 (0x004104B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponGroupCondition::vfunc_03 (0x004104B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040F6E0(void);
extern "C" void __cdecl sub_006E9810(int);

class WeaponGroupCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual WeaponGroupCondition* vfunc_03(int a1);
};

WeaponGroupCondition* WeaponGroupCondition::vfunc_03(int a1)
{
    sub_0040F6E0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WeaponGroupCondition::vfunc_15 (0x004104D0, 61 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004104D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004104D0.cpp --va 0x004104D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@WeaponGroupCondition@@|vfunc_15@WeaponGroupCondition@' --size 61

// unit: same source as xb 0x000DDA30 (WeaponGroupCondition::vfunc_15): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as WeaponGroupCondition::vfunc_15 (Proto 0x000CBD00), which was matched first;
// its addresses and names were swapped for this function's.

// WeaponGroupCondition::vfunc_15 (Proto 0x000DDA30, 61 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00572CC0();
};

struct Unk_004104D0 {
    char pad_00[0x1C]; /* off 0x0 */
    int unk1C;         /* off 0x1C */
};

extern "C" int DAT_007BC450[];
extern "C" int __cdecl sub_00443A00(int);

class WeaponGroupCondition {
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
    virtual bool vfunc_15(int a1, int a2);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

bool WeaponGroupCondition::vfunc_15(int a1, int a2) {
    Unk_004104D0 *obj;
    int value;

    if (a1) {
        obj = (Unk_004104D0 *)a1;
        value = sub_00443A00(obj->unk1C);
        if (value) {
            return m_Field10 == DAT_007BC450[((Object *)value)->sub_00572CC0()];
        }
    }
    return false;
}

