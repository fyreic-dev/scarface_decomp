// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MeleeGetHitTypeCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MeleeGetHitTypeCondition::vfunc_08 (0x0040F5B0, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040F5B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040F5B0.cpp --va 0x0040F5B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@MeleeGetHitTypeCondition@@|vfunc_08@MeleeGetHitTypeCondition@' --size 25

// MeleeGetHitTypeCondition::vfunc_08 (0x0040F5B0, 25 bytes)

extern "C" int DAT_007B9100[];

class MeleeGetHitTypeCondition {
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

int MeleeGetHitTypeCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007B9100[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] MeleeGetHitTypeCondition::vfunc_03 (0x004100F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeGetHitTypeCondition::vfunc_03 (0x004100F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040F5A0(void);
extern "C" void __cdecl sub_006E9810(int);

class MeleeGetHitTypeCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual MeleeGetHitTypeCondition* vfunc_03(int a1);
};

MeleeGetHitTypeCondition* MeleeGetHitTypeCondition::vfunc_03(int a1)
{
    sub_0040F5A0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MeleeGetHitTypeCondition::vfunc_15 (0x00410110, 52 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MeleeGetHitTypeCondition::vfunc_15 (0x000DD8F0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00410110
// what: Melee condition: true when the hit type of the character the handle points to equals the type this condition checks for (type 11 counted as 1).
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_00443A00(...);
struct C_0060d880 { int sub_0060D880(); };

extern "C" bool __fastcall sub_00410110(char* value, int unused, int obj, int unused2)
{
    int value2;
    bool result = false;
    if (obj != 0) {
        value2 = (int)((C_0060d880*)(int)sub_00443A00((unsigned int)*(int*)((char*)obj + 0x1c)))->sub_0060D880();
        if (value2 == 11) {
            value2 = 1;
        }
        result = *(int*)((char*)(int)value + 0x10) == value2;
    }
    return result;
}

