// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageHomeItem.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageHome::PauseMenuPageHomeItem::vfunc_03 (0x005E3410, 26 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E3410
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E3410.cpp --va 0x005E3410 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@PauseMenuPageHomeItem@PauseMenuPageHome@@|vfunc_03@PauseMenuPageHomeItem@PauseMenuPageHome@' --size 26

// Same machine code as PauseMenuPageHome::PauseMenuPageHomeItem::vfunc_03 (0x001CB930), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageHome::PauseMenuPageHomeItem::vfunc_03 (0x005E3410, 26 bytes)

struct Object {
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
    virtual int vfunc_17(int);
};

namespace PauseMenuPageHome {

class PauseMenuPageHomeItem {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
    char m_pad04[0x1];
    unsigned char m_Field05; // +0x05
    char m_pad06[0x2E];
    int m_Field34; // +0x34
};

void PauseMenuPageHomeItem::vfunc_03(int arg0) {
    m_Field05 = (unsigned char)arg0;
    if (m_Field34) {
        ((Object *)m_Field34)->vfunc_17(arg0);
    }
}

} // namespace PauseMenuPageHome

// ============================================================================
// [VERIFIED] PauseMenuPageHome::PauseMenuPageHomeItem::vfunc_00 (0x005E3900, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageHome::PauseMenuPageHomeItem::vfunc_00 (0x005E3900, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E35A0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace PauseMenuPageHome {

class PauseMenuPageHomeItem
{
public:
    virtual PauseMenuPageHomeItem* vfunc_00(int a1);
};

PauseMenuPageHomeItem* PauseMenuPageHomeItem::vfunc_00(int a1)
{
    sub_005E35A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

