// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StrcatExprNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StrcatExprNode::vfunc_04 (0x0048E030, 144 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably writes a short sequence of command codes into an output array using two sub-component indices and a mode value.
// ============================================================================
// bin: pc
// va: 0x0048E030
// what: Probably writes a short sequence of command codes into an output array using two sub-component indices and a mode value.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048E030.cpp --va 0x0048E030 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@StrcatExprNode@@|vfunc_04@StrcatExprNode@' --size 144

// unit: byte twin of xb 0x0006D240 (sub_0006D240): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0048E030 (0x0006D240, 144 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0048E030 {
    unsigned short unk00[0x80]; /* off 0x0 */
};

struct Field14 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned int vfunc_04(int, int, int);
};

struct Field18 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned int vfunc_04(int, int, int);
};

class Class_0048E030 {
  public:
    int sub_0048E030(int arg0, int arg1, int arg2);
    char m_pad00[0x14]; /* off 0x0 */
    Field14 *m_Field14; /* off 0x14 */
    Field18 *m_Field18; /* off 0x18 */
    int m_Field1C;      /* off 0x1C */
};

int Class_0048E030::sub_0048E030(int arg0, int arg1, int arg2) {
    Unk_0048E030 *buf = (Unk_0048E030 *)arg0;
    int value;

    value = m_Field14->vfunc_04(arg0, arg1, 3);
    if (!m_Field1C) {
        buf->unk00[(unsigned short)value] = 77;
    } else {
        buf->unk00[(unsigned short)value] = 78;
        value += 1;
        buf->unk00[(unsigned short)value] = (unsigned short)m_Field1C;
    }
    value = m_Field18->vfunc_04(arg0, value + 1, 3);
    buf->unk00[(unsigned short)value] = 81;
    value += 1;
    if (arg2 == 1) {
        buf->unk00[(unsigned short)value] = 60;
        value = (unsigned short)(value + arg2);
        return value;
    }
    if (arg2 == 2) {
        buf->unk00[(unsigned short)value] = 61;
        value += 1;
    }
    value = (unsigned short)value;
    return value;
}

