// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ExecScriptFunctionTrack.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ExecScriptFunctionTrack::vfunc_08 (0x0041EC70, 25 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041EC70
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041EC70.cpp --va 0x0041EC70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@ExecScriptFunctionTrack@@|vfunc_08@ExecScriptFunctionTrack@' --size 25

// Same machine code as ExecScriptFunctionTrack::vfunc_08 (Proto 0x000D7540), which was matched first;
// its addresses and names were swapped for this function's.
// ExecScriptFunctionTrack::vfunc_08 (Proto 0x0041EC70, 25 bytes)

extern "C" int DAT_007BB50C[];

class ExecScriptFunctionTrack {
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

int ExecScriptFunctionTrack::vfunc_08(int arg0) {
    int result = 0;

    if (arg0 >= 0 && (unsigned int)arg0 < 2) {
        result = DAT_007BB50C[arg0];
    }
    return result;
}

// ============================================================================
// [VERIFIED] ExecScriptFunctionTrack::vfunc_20 (0x0041EC90, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041EC90
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041EC90.cpp --va 0x0041EC90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@ExecScriptFunctionTrack@@|vfunc_20@ExecScriptFunctionTrack@' --size 46

// Same machine code as ExecScriptFunctionTrack::vfunc_20 (0x000E9BE0), which was matched first;
// its addresses and names were swapped for this function's.
// ExecScriptFunctionTrack::vfunc_20 (0x0041EC90, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0041EC90 {
    int sub_0041A2D0(int, int);
};

extern "C" int DAT_007BD6D0;
extern "C" int __cdecl sub_0043CE20(int, int);

class ExecScriptFunctionTrack {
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

int ExecScriptFunctionTrack::vfunc_20(int arg0) {
    int value;

    value = sub_0043CE20(24, DAT_007BD6D0);
    if (value) {
        return ((Unk_0041EC90 *)value)->sub_0041A2D0((int)this, arg0);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ExecScriptFunctionTrack::vfunc_03 (0x0041ED00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ExecScriptFunctionTrack::vfunc_03 (0x0041ED00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041EC60(void);
extern "C" void __cdecl sub_006E9810(int);

class ExecScriptFunctionTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ExecScriptFunctionTrack* vfunc_03(int a1);
};

ExecScriptFunctionTrack* ExecScriptFunctionTrack::vfunc_03(int a1)
{
    sub_0041EC60();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

