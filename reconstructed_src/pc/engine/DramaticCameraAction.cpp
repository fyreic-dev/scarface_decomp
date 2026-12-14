// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DramaticCameraAction.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DramaticCameraAction::vfunc_12 (0x00418C00, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00418C00.cpp --va 0x00418C00 --bin pc --match 'vfunc_12@DramaticCameraAction@@|vfunc_12@DramaticCameraAction@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00418C00
// unit: same source as xb 0x000E4C30 (DramaticCameraAction::vfunc_12): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// DramaticCameraAction::vfunc_12 (0x000E4C30, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    bool sub_00562440();
    int sub_0055EFB0();
};

extern "C" int DAT_008251A8;

class DramaticCameraAction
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
    virtual int vfunc_12(int a1);
};

int DramaticCameraAction::vfunc_12(int a1)
{
    return !((Object*)((Object*)DAT_008251A8)->sub_0055EFB0())->sub_00562440();
}

// ============================================================================
// [VERIFIED] DramaticCameraAction::vfunc_08 (0x00418C20, 23 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00418C20
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00418C20.cpp --va 0x00418C20 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@DramaticCameraAction@@|vfunc_08@DramaticCameraAction@' --size 23

// unit: same source as xb 0x000E4C50 (DramaticCameraAction::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// DramaticCameraAction::vfunc_08 (0x000E4C50, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00418C20 {
    char pad_00[0x29]; /* off 0x0 */
    bool unk29;        /* off 0x29 */
};

struct Unk_00418C20_2 {
    int sub_00560E90(int);
};

extern "C" Unk_00418C20_2 *DAT_008251A8;

class DramaticCameraAction {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int DramaticCameraAction::vfunc_08() {
    Unk_00418C20 *ptr = (Unk_00418C20 *)m_Field08;
    if (ptr->unk29) {
        return DAT_008251A8->sub_00560E90(0);
    }
    return (int)ptr;
}

// ============================================================================
// [VERIFIED] DramaticCameraAction::vfunc_03 (0x00418D40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DramaticCameraAction::vfunc_03 (0x00418D40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00418CE0(void);
extern "C" void __cdecl sub_0043CE70(int);

class DramaticCameraAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DramaticCameraAction* vfunc_03(int a1);
};

DramaticCameraAction* DramaticCameraAction::vfunc_03(int a1)
{
    sub_00418CE0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

