// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/DisplayList.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 4 functions matched (50.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::DisplayList::vfunc_09 (0x00686410, 49 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00686410
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00686410.cpp --va 0x00686410 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@DisplayList@pure3d@@|vfunc_09@DisplayList@pure3d@' --size 49

// Same machine code as sub_00217000 (Proto 0x00217000), which was matched first;
// its addresses and names were swapped for this function's.
// sub_00686410 (Proto 0x00686410, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00686410 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
};

class Class_00686410 {
  public:
    void sub_00686410();
    char m_pad00[0xC];        // +0x00
    unsigned int m_Field0C;   // +0x0C
    char m_pad10[0x8];        // +0x10
    Unk_00686410 **m_Field18; // +0x18
};

void Class_00686410::sub_00686410() {
    int index;

    index = 0;
    if (m_Field0C > 0) {
        do {
            Unk_00686410 *ptr = m_Field18[index];
            ptr->vfunc_04();
            ptr = m_Field18[index];
            ptr->vfunc_05();
            index += 1;
        } while ((unsigned int)index < (unsigned int)m_Field0C);
    }
}

// ============================================================================
// [VERIFIED] pure3d::DisplayList::vfunc_03 (0x00686610, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::DisplayList::vfunc_03 (0x00686610, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006864E0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class DisplayList
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DisplayList* vfunc_03(int a1);
};

DisplayList* DisplayList::vfunc_03(int a1)
{
    sub_006864E0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

