// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Display_List.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 4 functions matched (50.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::Display_List::vfunc_07 (0x0045D360, 65 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0045D360
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0045D360.cpp --va 0x0045D360 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@Display_List@renderer@@|vfunc_07@Display_List@renderer@' --size 65

// unit: byte twin of xb 0x00042940 (sub_00042940): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0045D360 (0x00042940, 65 bytes)

struct Unk_0045D360 {
    char pad_00[0x44]; /* off 0x0 */
    int field_44;      /* off 0x44 */
    int field_48;      /* off 0x48 */
};

class Class_0045D360 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int, int, int);

    void sub_0045D360(int arg0, int arg1, int arg2);
};

void Class_0045D360::sub_0045D360(int arg0, int arg1, int arg2) {
    Unk_0045D360 *ptr = (Unk_0045D360 *)arg0;
    int count = (ptr->field_48 - ptr->field_44) >> 4;
    for (unsigned int i = 0; i < (unsigned int)count; i++) {
        vfunc_08(arg0, i, arg1, arg2);
    }
}

// ============================================================================
// [VERIFIED] renderer::Display_List::vfunc_03 (0x0045F370, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::Display_List::vfunc_03 (0x0045F370, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0045D9A0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class Display_List
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Display_List* vfunc_03(int a1);
};

Display_List* Display_List::vfunc_03(int a1)
{
    sub_0045D9A0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

