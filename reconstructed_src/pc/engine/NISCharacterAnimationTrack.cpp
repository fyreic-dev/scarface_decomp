// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISCharacterAnimationTrack.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISCharacterAnimationTrack::vfunc_08 (0x005987E0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// NISCharacterAnimationTrack::vfunc_08 (0x005987E0, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_008273F8;

class NISCharacterAnimationTrack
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

int NISCharacterAnimationTrack::vfunc_08(int a1)
{
    return *(int*)(DAT_008273F8 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] NISCharacterAnimationTrack::vfunc_20 (0x005988C0, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005988C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005988C0.cpp --va 0x005988C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@NISCharacterAnimationTrack@@|vfunc_20@NISCharacterAnimationTrack@' --size 46

// Same machine code as TargetAnimationTrack::vfunc_20 (0x000EA2C0), which was matched first;
// its addresses and names were swapped for this function's.
// NISCharacterAnimationTrack::vfunc_20 (0x005988C0, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00591230(int, int);
};

extern "C" int DAT_007BD6D0;
extern "C" int __cdecl sub_0043CE20(int, int);

class NISCharacterAnimationTrack {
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
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual int vfunc_20(int a1);
};

int NISCharacterAnimationTrack::vfunc_20(int a1) {
    int value;

    value = sub_0043CE20(36, DAT_007BD6D0);
    if (value) {
        return ((Object *)value)->sub_00591230((int)this, a1);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] NISCharacterAnimationTrack::vfunc_03 (0x00599720, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISCharacterAnimationTrack::vfunc_03 (0x00599720, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00598860(void);
extern "C" void __cdecl sub_006E9810(int);

class NISCharacterAnimationTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISCharacterAnimationTrack* vfunc_03(int a1);
};

NISCharacterAnimationTrack* NISCharacterAnimationTrack::vfunc_03(int a1)
{
    sub_00598860();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

