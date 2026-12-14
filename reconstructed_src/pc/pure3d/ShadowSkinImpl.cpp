// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ShadowSkinImpl.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ShadowSkinImpl::vfunc_05 (0x00680ED0, 34 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00680ED0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00680ED0.cpp --va 0x00680ED0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ShadowSkinImpl@pure3d@@|vfunc_05@ShadowSkinImpl@pure3d@' --size 34

// Same machine code as pure3d::ShadowSkinImpl::vfunc_05 (Proto 0x002145D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowSkinImpl::vfunc_05 (Proto 0x00680ED0, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00680D50(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ShadowSkinImpl {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ShadowSkinImpl::vfunc_05() {
    int value;

    value = sub_006E97D0(156);
    if (value) {
        return ((Object *)value)->sub_00680D50((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ShadowSkinImpl::vfunc_03 (0x00681EC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowSkinImpl::vfunc_03 (0x00681EC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00680E50(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ShadowSkinImpl
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ShadowSkinImpl* vfunc_03(int a1);
};

ShadowSkinImpl* ShadowSkinImpl::vfunc_03(int a1)
{
    sub_00680E50();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::ShadowSkinImpl::vfunc_08 (0x006829E0, 74 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006829E0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006829E0.cpp --va 0x006829E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@ShadowSkinImpl@pure3d@@|vfunc_08@ShadowSkinImpl@pure3d@' --size 74

// unit: same source as xb 0x00259C30 (pure3d::ShadowSkinImpl::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ShadowSkinImpl::vfunc_08 (Proto 0x00215EF0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowSkinImpl::vfunc_08 (Proto 0x00259C30, 75 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field8C
{
    int sub_006684D0();
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace pure3d {

class ShadowSkinImpl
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
    void sub_00682050(int);
    char m_pad04[0x88];
    Field8C* m_Field8C; // +0x8C
    char m_pad90[0x8];
    int m_Field98; // +0x98
};

void ShadowSkinImpl::vfunc_08()
{
    if (!m_Field98) {
        int result = m_Field8C->sub_006684D0();
        if (result) {
            ((Object*)result)->vfunc_00();
        }
        int value = m_Field98;
        if (m_Field98) {
            ((Object*)value)->vfunc_01();
        }
        m_Field98 = result;
    }
    sub_00682050(m_Field98);
}

}

