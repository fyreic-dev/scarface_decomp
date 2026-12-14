// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WeaponCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WeaponCondition::vfunc_08 (0x00593420, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00593420
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00593420.cpp --va 0x00593420 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@WeaponCondition@@|vfunc_08@WeaponCondition@' --size 25

extern "C" int DAT_007D1AE8[];

class WeaponCondition {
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

int WeaponCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007D1AE8[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] WeaponCondition::vfunc_03 (0x00593750, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponCondition::vfunc_03 (0x00593750, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00593410(void);
extern "C" void __cdecl sub_006E9810(int);

class WeaponCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual WeaponCondition* vfunc_03(int a1);
};

WeaponCondition* WeaponCondition::vfunc_03(int a1)
{
    sub_00593410();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WeaponCondition::vfunc_15 (0x00593770, 55 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the state reported by the object referenced by the given record matches this object's stored value.
// ============================================================================
// bin: pc
// va: 0x00593770
// what: Returns true when the state reported by the object referenced by the given record matches this object's stored value.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00593770.cpp --va 0x00593770 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@WeaponCondition@@|vfunc_15@WeaponCondition@' --size 55

struct Unk_00593770 {
    char pad_00[0x1C]; /* off 0x0 */
    int unk1C;         /* off 0x1C */
};

class Class_00572CC0 {
  public:
    int sub_00572CC0();
};

extern "C" Class_00572CC0 *__cdecl sub_00443A00(int);

class Class_00593770 {
  public:
    bool sub_00593770(int arg0, int arg1);
    char m_pad00[0x10]; /* off 0x0 */
    int m_Field10;      /* off 0x10 */
};

bool Class_00593770::sub_00593770(int arg0, int arg1) {
    bool result = false;
    Unk_00593770 *ptr = (Unk_00593770 *)arg0;
    if (ptr) {
        Class_00572CC0 *obj = sub_00443A00(ptr->unk1C);
        if (obj) {
            result = (obj->sub_00572CC0() == m_Field10);
        }
    }
    return result;
}

