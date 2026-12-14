// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_CanUse50Cal.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_CanUse50Cal::vfunc_01 (0x00542AF0, 32 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00542AF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00542AF0.cpp --va 0x00542AF0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Mod_CanUse50Cal@AICommandMods@@|vfunc_01@Mod_CanUse50Cal@AICommandMods@' --size 32

// AICommandMods::Mod_CanUse50Cal::vfunc_01 (0x00542AF0, 32 bytes)

struct Object {
    int sub_00574010();
};

namespace AICommandMods {

struct Unk_00542AF0 {
    char pad_00[0x541]; /* off 0x0 */
    bool unk541;        /* off 0x541 */
};

class Mod_CanUse50Cal {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1, int a2);
    char m_pad04[0x4];
    bool m_Field08; // +0x08
};

void Mod_CanUse50Cal::vfunc_01(int a1, int a2) {
    Unk_00542AF0 *ptr;

    ptr = (Unk_00542AF0 *)((Object *)a2)->sub_00574010();
    m_Field08 = ptr->unk541;
    ptr->unk541 = true;
}

} // namespace AICommandMods

// ============================================================================
// [VERIFIED] AICommandMods::Mod_CanUse50Cal::vfunc_03 (0x00542B10, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommandMods::Mod_CanUse50Cal::vfunc_03 (0x001344C0), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_CanUse50Cal::vfunc_03 (0x00542B10, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00574010();
};

namespace AICommandMods {

class Mod_CanUse50Cal
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1, int a2);
    char m_pad04[0x4];
    bool m_Field08; // +0x08
};

void Mod_CanUse50Cal::vfunc_03(int a1, int a2)
{
    *(bool*)(((Object*)a2)->sub_00574010() + 1345) = m_Field08;
}

}

// ============================================================================
// [VERIFIED] AICommandMods::Mod_CanUse50Cal::vfunc_00 (0x00543EC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_CanUse50Cal::vfunc_00 (0x00543EC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00543EE0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace AICommandMods {

class Mod_CanUse50Cal
{
public:
    virtual Mod_CanUse50Cal* vfunc_00(int a1);
};

Mod_CanUse50Cal* Mod_CanUse50Cal::vfunc_00(int a1)
{
    sub_00543EE0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

