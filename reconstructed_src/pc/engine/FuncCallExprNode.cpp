// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FuncCallExprNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FuncCallExprNode::vfunc_03 (0x0048FD40, 115 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0048FD40
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048FD40.cpp --va 0x0048FD40 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@FuncCallExprNode@@|vfunc_03@FuncCallExprNode@' --size 115

// unit: same source as xb 0x0006E600 (FuncCallExprNode::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Unk_0048FD40 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
    Unk_0048FD40 *next; /* off 0x04 */
};

struct Unk_0048FD40_2 {
    void sub_0048F890(int, int, int);
};

struct Unk_0048FD40_3 {
    char pad_00[0x10];   /* off 0x00 */
    int unk10;           /* off 0x10 */
    int unk14;           /* off 0x14 */
    Unk_0048FD40 *unk18; /* off 0x18 */
};

extern "C" Unk_0048FD40_2 DAT_00815068;
extern "C" int __cdecl sub_00498A00(int);

class FuncCallExprNode {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int a1);
};

int FuncCallExprNode::vfunc_03(int arg0) {
    Unk_0048FD40_3 *self = (Unk_0048FD40_3 *)this;
    int value = 0;
    Unk_0048FD40 *ptr;

    if (arg0 != 3) {
        value = 1;
    }
    if (self->unk10) {
        DAT_00815068.sub_0048F890(sub_00498A00(self->unk10), 1, 0);
    }
    if (self->unk14) {
        DAT_00815068.sub_0048F890(sub_00498A00(self->unk14), 1, 0);
    }
    for (ptr = self->unk18; ptr != 0; ptr = ptr->next) {
        value += ptr->vfunc_03(3) + 1;
    }
    return value + 7;
}

