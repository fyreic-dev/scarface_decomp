// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GlanceAbsentMindedly.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GlanceAbsentMindedly::vfunc_00 (0x004F8990, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether sub_000CA1C0 on the member at +0x10 answers no.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F8990.cpp --va 0x004F8990 --bin pc --match 'vfunc_00@GlanceAbsentMindedly@@|vfunc_00@GlanceAbsentMindedly@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F8990
// what: Says whether sub_000CA1C0 on the member at +0x10 answers no.
// how: twin
// unit: same source as xb 0x000EFDE0 (GlanceAbsentMindedly::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'not of a member's answer', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Member_004F8990
{
public:
    bool sub_00401220();
};

class Class_004F8990
{
public:
    int sub_004F8990();
    char m_pad00[0x10];
    Member_004F8990 m_Field10; // +0x10
};

int Class_004F8990::sub_004F8990()
{
    return !m_Field10.sub_00401220();
}

// ============================================================================
// [VERIFIED] GlanceAbsentMindedly::vfunc_02 (0x004F89A0, 51 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F89A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F89A0.cpp --va 0x004F89A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@GlanceAbsentMindedly@@|vfunc_02@GlanceAbsentMindedly@' --size 51

// Same machine code as GlanceAbsentMindedly::vfunc_02 (0x000EFDF0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Glance absent-mindedly: points the given character's head toward a target position computed from this behaviour's settings.
// origin-how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_0051eb30 {
    int sub_0051EB30(unsigned int, unsigned int);
};
struct Unk_004F89A0 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
    double sub_005709D0();
};
extern "C" int __cdecl sub_00571270(unsigned int, unsigned int, float);

extern "C" void __fastcall sub_004F89A0(char *arg0, int arg1, int arg2) {
    int local_array[9];
    ((C_0051eb30 *)arg2)
        ->sub_0051EB30((unsigned int)0,
                       (unsigned int)(int)sub_00571270((int)&local_array, (int)&((Unk_004F89A0 *)arg0)->unk14,
                                                       (float)((Unk_004F89A0 *)arg0)->sub_005709D0()));
}

// ============================================================================
// [VERIFIED] GlanceAbsentMindedly::vfunc_03 (0x004F8FC0, 32 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes a value computed from two fixed numbers to a member routine.
// ============================================================================
// bin: pc
// va: 0x004F8FC0
// what: Passes a value computed from two fixed numbers to a member routine.
// tool: claude-haiku
extern "C" int __cdecl sub_00401330(int, int);

class Inner_004F8FC0
{
public:
    void sub_00401200(int);
};

class Class_004F8FC0
{
public:
    void sub_004F8FC0();
    char m_pad00[0x8];
    Inner_004F8FC0 m_Field08; // +0x08
};

void Class_004F8FC0::sub_004F8FC0()
{
    m_Field08.sub_00401200(sub_00401330(7000, 14000));
}

