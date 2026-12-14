// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AnimationStateCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AnimationStateCondition::vfunc_08 (0x0040F7A0, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040F7A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040F7A0.cpp --va 0x0040F7A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@AnimationStateCondition@@|vfunc_08@AnimationStateCondition@' --size 25

// AnimationStateCondition::vfunc_08 (0x0040F7A0, 25 bytes)

extern "C" int DAT_007B911C[];

class AnimationStateCondition {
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

int AnimationStateCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007B911C[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] AnimationStateCondition::vfunc_15 (0x0040F7C0, 35 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably checks whether a linked object's sub-part accepts this object, returning the result.
// ============================================================================
// bin: pc
// va: 0x0040F7C0
// what: Probably checks whether a linked object's sub-part accepts this object, returning the result.
// tool: claude-haiku
// verify: python portal/verify.py reports/to_submit/pc_0040F7C0.cpp --va 0x0040F7C0 --bin pc --match 'sub_0040F7C0'
// bin: pc
// va: 0x0040F7C0

extern "C" bool __fastcall sub_00668380(int self, int unused_edx, int a1);

class Class_0040F7C0
{
public:
    bool sub_0040F7C0(int a1, int a2);
};

bool Class_0040F7C0::sub_0040F7C0(int a1, int a2)
{
    bool r = false;
    if (a1 != 0) {
        int o = *(int *)(a1 + 0x10);
        if (o != 0) {
            r = sub_00668380(o + 0x148, o, (int)this + 0x10);
        }
    }
    return r;
}

// ============================================================================
// [VERIFIED] AnimationStateCondition::vfunc_03 (0x00410510, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationStateCondition::vfunc_03 (0x00410510, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040F740(void);
extern "C" void __cdecl sub_006E9810(int);

class AnimationStateCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual AnimationStateCondition* vfunc_03(int a1);
};

AnimationStateCondition* AnimationStateCondition::vfunc_03(int a1)
{
    sub_0040F740();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

