// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/IntChannel.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::IntChannel::vfunc_02 (0x0066F140, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::IntChannel::vfunc_02 (0x0066F140, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00544E49[];

namespace pure3d {

class IntChannel
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void* vfunc_02();
};

void* IntChannel::vfunc_02()
{
    return DAT_00544E49;
}

}

// ============================================================================
// [VERIFIED] pure3d::IntChannel::vfunc_01 (0x006705F0, 70 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006705F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006705F0.cpp --va 0x006705F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@IntChannel@pure3d@@|vfunc_01@IntChannel@pure3d@' --size 70

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// pure3d::IntChannel::vfunc_01 (PC 0x006705F0, 70 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class IntChannel
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x4];
    int m_Field14; // +0x14
    int m_Field18; // +0x18
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

void IntChannel::vfunc_01()
{
    if (!m_Field0C) {
        sub_0043CE70(m_Field18);
    }
    m_Field18 = 0;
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
// [VERIFIED] pure3d::IntChannel::vfunc_00 (0x00672800, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::IntChannel::vfunc_00 (0x00672800, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00670720(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class IntChannel
{
public:
    virtual IntChannel* vfunc_00(int a1);
};

IntChannel* IntChannel::vfunc_00(int a1)
{
    sub_00670720();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

