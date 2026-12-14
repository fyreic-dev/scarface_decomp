// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MaybeCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::MaybeCondition::vfunc_08 (0x00648530, 16 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::MaybeCondition::vfunc_08 (Proto 0x001FB8D0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::MaybeCondition::vfunc_08 (Proto 0x00648530, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0083087C;

namespace fight {

class MaybeCondition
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
    virtual int vfunc_08(int a1);
};

int MaybeCondition::vfunc_08(int a1)
{
    return *(int*)(DAT_0083087C + (a1 * 4));
}

}

// ============================================================================
// [VERIFIED] fight::MaybeCondition::vfunc_15 (0x00648550, 74 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns 1 when the scaled current time is below the stored threshold, otherwise 0.
// ============================================================================
// bin: pc
// va: 0x00648550
// what: Returns 1 when the scaled current time is below the stored threshold, otherwise 0.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00648550.cpp --va 0x00648550 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@MaybeCondition@fight@@|vfunc_15@MaybeCondition@fight@' --size 74

// Same machine code as sub_00227930 (0x00227930), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// sub_00648550 (0x00648550, 74 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007EBAB8;
extern "C" float DAT_0072F994;
extern "C" int DAT_00830870;
extern "C" float DAT_0072FA40;

class Class_00648550 {
  public:
    int sub_00648550(int a1, int a2);
    char m_pad00[0x10];
    float m_Field10; // +0x10
};

int Class_00648550::sub_00648550(int arg0, int arg1) {
    float result;

    if (!DAT_007EBAB8) {
        result = DAT_0072F994;
    } else {
        result = ((float(__cdecl *)(int, int))DAT_007EBAB8)(arg0, DAT_00830870);
    }
    if (result * DAT_0072FA40 < m_Field10) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] fight::MaybeCondition::vfunc_03 (0x006485A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// fight::MaybeCondition::vfunc_03 (0x006485A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00648540(void);
extern "C" void __cdecl sub_006E9810(int);

namespace fight {

class MaybeCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual MaybeCondition* vfunc_03(int a1);
};

MaybeCondition* MaybeCondition::vfunc_03(int a1)
{
    sub_00648540();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

