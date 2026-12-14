// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISRenderableAction.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISRenderableAction::vfunc_07 (0x0058F800, 72 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0058F800
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0058F800.cpp --va 0x0058F800 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@NISRenderableAction@@|vfunc_07@NISRenderableAction@' --size 72

// sub_0058F800 (PC 0x0058F800, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0043DF20();
    void sub_0043DF40(int, int);
};

extern "C" int DAT_0080ECF4;
extern "C" int __cdecl sub_00466310(int, int, int, int);
extern "C" int __cdecl sub_0047E700(int);

class Class_0058F800 {
  public:
    bool sub_0058F800(int a1);
    char m_pad00[0x8];
    int m_Field08; // +0x08
};

bool Class_0058F800::sub_0058F800(int a1) {
    int value;
    int result;

    value = sub_0047E700(((Object *)DAT_0080ECF4)->sub_0043DF20());
    result = sub_00466310(m_Field08 + 20, value, 0, 0);
    if (result) {
        ((Object *)DAT_0080ECF4)->sub_0043DF40(m_Field08 + 148, result);
    }
    return false;
}

// ============================================================================
// [VERIFIED] NISRenderableAction::vfunc_03 (0x00590E10, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISRenderableAction::vfunc_03 (0x00590E10, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0058F7A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISRenderableAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISRenderableAction* vfunc_03(int a1);
};

NISRenderableAction* NISRenderableAction::vfunc_03(int a1)
{
    sub_0058F7A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

