// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISRenderableAnimationTrack.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISRenderableAnimationTrack::vfunc_08 (0x00598340, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// NISRenderableAnimationTrack::vfunc_08 (0x00598340, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_008273D8;

class NISRenderableAnimationTrack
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

int NISRenderableAnimationTrack::vfunc_08(int a1)
{
    return *(int*)(DAT_008273D8 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] NISRenderableAnimationTrack::vfunc_20 (0x00598420, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00598420
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00598420.cpp --va 0x00598420 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@NISRenderableAnimationTrack@@|vfunc_20@NISRenderableAnimationTrack@' --size 46

// Same machine code as ExecScriptFunctionTrack::vfunc_20 (0x000E9BE0), which was matched first;
// its addresses and names were swapped for this function's.
// NISRenderableAnimationTrack::vfunc_20 (0x00598420, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0058F850(int, int);
};

extern "C" int DAT_007BD6D0;
extern "C" int __cdecl sub_0043CE20(int, int);

class NISRenderableAnimationTrack {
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

int NISRenderableAnimationTrack::vfunc_20(int arg0) {
    int value;

    value = sub_0043CE20(24, DAT_007BD6D0);
    if (value) {
        return ((Object *)value)->sub_0058F850((int)this, arg0);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] NISRenderableAnimationTrack::vfunc_03 (0x005996A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISRenderableAnimationTrack::vfunc_03 (0x005996A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005983C0(void);
extern "C" void __cdecl sub_006E9810(int);

class NISRenderableAnimationTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISRenderableAnimationTrack* vfunc_03(int a1);
};

NISRenderableAnimationTrack* NISRenderableAnimationTrack::vfunc_03(int a1)
{
    sub_005983C0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

