// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/IsRageMode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] IsRageMode::vfunc_15 (0x0040FC10, 40 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040FC10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040FC10.cpp --va 0x0040FC10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@IsRageMode@@|vfunc_15@IsRageMode@' --size 40

// unit: byte twin of xb 0x000DD590 (IsRageMode::vfunc_15): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as IsRageMode::vfunc_15 (Proto 0x000CB840), which was matched first;
// its addresses and names were swapped for this function's.
// IsRageMode::vfunc_15 (Proto 0x000DD590, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_005865E0(void);
extern "C" bool __cdecl sub_00586600(void);
extern "C" bool __cdecl sub_00586620(void);

class IsRageMode {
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
    virtual int vfunc_15(int a1, int a2);
};

int IsRageMode::vfunc_15(int a1, int a2) {
    if (sub_005865E0()) {
        if (!sub_00586600() && !sub_00586620()) {
            return 1;
        }
    }
    return 0;
}

// ============================================================================
// [VERIFIED] IsRageMode::vfunc_03 (0x00410710, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// IsRageMode::vfunc_03 (0x00410710, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040FC00(void);
extern "C" void __cdecl sub_006E9810(int);

class IsRageMode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual IsRageMode* vfunc_03(int a1);
};

IsRageMode* IsRageMode::vfunc_03(int a1)
{
    sub_0040FC00();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

