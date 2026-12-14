// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DamageWeaponCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DamageWeaponCondition::vfunc_08 (0x00593470, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00593470
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00593470.cpp --va 0x00593470 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@DamageWeaponCondition@@|vfunc_08@DamageWeaponCondition@' --size 25

extern "C" int DAT_007D1AEC[];

class DamageWeaponCondition {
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

int DamageWeaponCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007D1AEC[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] DamageWeaponCondition::vfunc_03 (0x005937B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DamageWeaponCondition::vfunc_03 (0x005937B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00593460(void);
extern "C" void __cdecl sub_006E9810(int);

class DamageWeaponCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DamageWeaponCondition* vfunc_03(int a1);
};

DamageWeaponCondition* DamageWeaponCondition::vfunc_03(int a1)
{
    sub_00593460();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] DamageWeaponCondition::vfunc_15 (0x005937D0, 53 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005937D0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005937D0.cpp --va 0x005937D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@DamageWeaponCondition@@|vfunc_15@DamageWeaponCondition@' --size 53

struct Unk_005937D0 {
    char pad_00[0x1C]; /* off 0x0 */
    int unk1C;         /* off 0x1C */
};

class Class_005718C0 {
  public:
    bool sub_005718C0(int arg0);
};

extern "C" Class_005718C0 *__cdecl sub_00443A00(int);

class Class_005937D0 {
  public:
    bool sub_005937D0(int arg0, int arg1);
    char m_pad00[0x10]; /* off 0x0 */
    int m_Field10;      /* off 0x10 */
};

bool Class_005937D0::sub_005937D0(int arg0, int arg1) {
    bool result = false;
    Unk_005937D0 *ptr = (Unk_005937D0 *)arg0;
    if (ptr) {
        Class_005718C0 *obj = sub_00443A00(ptr->unk1C);
        if (obj) {
            result = obj->sub_005718C0(m_Field10);
        }
    }
    return result;
}

