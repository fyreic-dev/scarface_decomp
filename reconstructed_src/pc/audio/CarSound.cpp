// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/CarSound.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CarSound::vfunc_12 (0x00481950, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_12 (0x00065430), which was matched first;
// its addresses and names were swapped for this function's.
// CarSound::vfunc_12 (0x00481950, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00811D84;

class CarSound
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual int vfunc_12();
};

int CarSound::vfunc_12()
{
    return DAT_00811D84;
}

// ============================================================================
// [VERIFIED] CarSound::vfunc_03 (0x00481990, 61 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00481990
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00481990.cpp --va 0x00481990 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@CarSound@@|vfunc_03@CarSound@' --size 61

extern "C" int DAT_00811D84;
extern "C" void __cdecl sub_006EE890(int, int);

class Class_00481990 {
  public:
    int sub_00481990(int a1);
    void sub_004819D0();
};

int Class_00481990::sub_00481990(int a1) {
    sub_004819D0();
    if (a1 & 1) {
        int value = DAT_00811D84;
        sub_006EE890(value ? value + 4 : 0, (int)this);
    }
    return (int)this;
}

