// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Vector1DOFChannel.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Vector1DOFChannel::vfunc_03 (0x0066F7D0, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Vector1DOFChannel::vfunc_03 (Proto 0x002439B0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x0066F7D0
// what: Writes the time of the given key of a one-axis vector channel, and the vector with that axis filled in, to two outputs.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __fastcall sub_0066F7D0(char* value, int unused, int value2, int obj, int obj2)
{
    int ptr = *(int*)((char*)(int)value + 0x14);
    int value3 = value2;
    value2 = *(short*)((char*)ptr + value3 * 2);
    *(float*)obj = (float)value2;
    *(int*)obj2 = *(int*)((char*)(int)value + 0x1c);
    *(int*)((char*)obj2 + 4) = *(int*)((char*)(int)value + 0x20);
    *(int*)((char*)obj2 + 8) = *(int*)((char*)(int)value + 0x24);
    *(int*)((char*)obj2 + *(int*)((char*)(int)value + 0x18) * 4) = *(int*)((char*)*(int*)((char*)(int)value + 0x28) + value3 * 4);
    return obj2;
}

// ============================================================================
// [VERIFIED] pure3d::Vector1DOFChannel::vfunc_01 (0x006704C0, 70 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006704C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006704C0.cpp --va 0x006704C0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Vector1DOFChannel@pure3d@@|vfunc_01@Vector1DOFChannel@pure3d@' --size 70

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// pure3d::Vector1DOFChannel::vfunc_01 (PC 0x006704C0, 70 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class Vector1DOFChannel
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x4];
    int m_Field14; // +0x14
    char m_pad18[0x10];
    int m_Field28; // +0x28
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

void Vector1DOFChannel::vfunc_01()
{
    if (!m_Field0C) {
        sub_0043CE70(m_Field28);
    }
    m_Field28 = 0;
    if (!m_Field0C) {
        sub_0043CE70(m_Field14);
        m_Field14 = 0;
        return;
    }
    Release_01(*(Object**)&(m_Field0C));
    m_Field14 = 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::Vector1DOFChannel::vfunc_00 (0x00672880, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Vector1DOFChannel::vfunc_00 (0x00672880, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00670A70(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class Vector1DOFChannel
{
public:
    virtual Vector1DOFChannel* vfunc_00(int a1);
};

Vector1DOFChannel* Vector1DOFChannel::vfunc_00(int a1)
{
    sub_00670A70();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

