// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WeaponTemplate.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WeaponTemplate::vfunc_00 (0x0061AD10, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponTemplate::vfunc_00 (0x0061AD10, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D21C[];

class WeaponTemplate
{
public:
    virtual void* vfunc_00();
};

void* WeaponTemplate::vfunc_00()
{
    return DAT_0082D21C;
}

// ============================================================================
// [VERIFIED] WeaponTemplate::vfunc_04 (0x0061AD20, 189 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0061AD20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0061AD20.cpp --va 0x0061AD20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@WeaponTemplate@@|vfunc_04@WeaponTemplate@' --size 189

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0061AD20 (PC 0x0061AD20, 189 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0072F994;
extern "C" int DAT_0082D2B0[];
extern "C" void __stdcall sub_004444D0(int);
extern "C" int __cdecl sub_00444540(int, int);

struct Unk_0061AD20_obj1 {
    char pad_00[0x19C]; /* off 0x0 */
    int unk19C;         /* off 0x19C */
};

struct Unk_0061AD20_obj2 {
    char pad_00[0x30]; /* off 0x0 */
    int unk30;         /* off 0x30 */
};

class Class_0061AD20 {
  public:
    int sub_0061AD20(int arg0);
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
    char pad_28[0x6C]; /* off 0x28 */
    int unk94;         /* off 0x94 */
    float unk98;       /* off 0x98 */
    int unk9C;         /* off 0x9C */
    int unkA0;         /* off 0xA0 */
    float unkA4;       /* off 0xA4 */
    float unkA8;       /* off 0xA8 */
    char pad_AC[0x4C]; /* off 0xAC */
    int unkF8;         /* off 0xF8 */
    char pad_FC[0x4];  /* off 0xFC */
    int unk100;        /* off 0x100 */
};

int Class_0061AD20::sub_0061AD20(int arg0) {
    int result;

    sub_004444D0(arg0);
    DAT_0082D2B0[unk24] = (int)this;
    if (unk98 < DAT_0072F994) {
        *(int *)&unk98 = unk94;
    }
    if (unkA4 < DAT_0072F994) {
        *(int *)&unkA4 = unk9C;
    }
    if (unkA8 < DAT_0072F994) {
        *(int *)&unkA8 = unkA0;
    }
    result = unk24;
    if (result == 14 || (result > 19 && result <= 23)) {
        result = sub_00444540(unkF8, 0);
        if (result) {
            result = ((Unk_0061AD20_obj1 *)result)->unk19C;
            result = sub_00444540(result, 0);
            if (result) {
                unk100 = ((Unk_0061AD20_obj2 *)result)->unk30;
            }
        }
    }
    return result;
}

