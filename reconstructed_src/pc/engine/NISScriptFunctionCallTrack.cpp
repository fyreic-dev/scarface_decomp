// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISScriptFunctionCallTrack.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISScriptFunctionCallTrack::vfunc_08 (0x00599130, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// NISScriptFunctionCallTrack::vfunc_08 (0x00599130, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00827440;

class NISScriptFunctionCallTrack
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

int NISScriptFunctionCallTrack::vfunc_08(int a1)
{
    return *(int*)(DAT_00827440 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] NISScriptFunctionCallTrack::vfunc_20 (0x00599170, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00599170
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00599170.cpp --va 0x00599170 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@NISScriptFunctionCallTrack@@|vfunc_20@NISScriptFunctionCallTrack@' --size 46

// Same machine code as DramaticCameraTrack::vfunc_20 (0x000E8A00), which was matched first;
// its addresses and names were swapped for this function's.
// NISScriptFunctionCallTrack::vfunc_20 (0x00599170, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00591360(int, int);
};

extern "C" int DAT_007BD6D0;
extern "C" int __cdecl sub_0043CE20(int, int);

class NISScriptFunctionCallTrack {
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

int NISScriptFunctionCallTrack::vfunc_20(int a1) {
    int ptr;

    ptr = sub_0043CE20(16, DAT_007BD6D0);
    if (ptr) {
        return ((Object *)ptr)->sub_00591360((int)this, a1);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] NISScriptFunctionCallTrack::vfunc_03 (0x005998D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISScriptFunctionCallTrack::vfunc_03 (0x005998D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00599160(void);
extern "C" void __cdecl sub_006E9810(int);

class NISScriptFunctionCallTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISScriptFunctionCallTrack* vfunc_03(int a1);
};

NISScriptFunctionCallTrack* NISScriptFunctionCallTrack::vfunc_03(int a1)
{
    sub_00599160();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

