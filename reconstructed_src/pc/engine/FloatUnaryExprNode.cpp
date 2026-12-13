// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FloatUnaryExprNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FloatUnaryExprNode::vfunc_03 (0x0048E2B0, 29 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Asks slot 3 of the node at +0x14 (with 2) for a size and adds 1 when its own argument is 2, otherwise 2.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048E2B0.cpp --va 0x0048E2B0 --bin pc --match 'vfunc_03@FloatUnaryExprNode@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0048E2B0
// what: Asks slot 3 of the node at +0x14 (with 2) for a size and adds 1 when its own argument is 2, otherwise 2.
// how: twin
// unit: same source as xb 0x0006CD30 (xb_0006CD30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Node_0048E2B0
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int type);   // +0x0C
};

class FloatUnaryExprNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int type);
    char m_pad04[0x10];
    Node_0048E2B0* m_Field14;    // +0x14
};

int FloatUnaryExprNode::vfunc_03(int type)
{
    int size = m_Field14->vfunc_03(2);
    if (type != 2) {
        return size + 2;
    }
    return size + 1;
}

// ============================================================================
// [VERIFIED] FloatUnaryExprNode::vfunc_04 (0x0048E2D0, 145 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes the operand followed by an operator and any required type conversion.
// ============================================================================
// bin: pc
// va: 0x0048E2D0
// what: Writes the operand followed by an operator and any required type conversion.
// how: read
// tool: claude-haiku
struct Field14
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(unsigned short* buf, int a, int b);
};

class Class_0048E2D0
{
public:
    int sub_0048E2D0(unsigned short* a1, int a2, int a3);
    char m_pad00[0x14];
    Field14* m_Field14;
};

int Class_0048E2D0::sub_0048E2D0(unsigned short* a1, int a2, int a3)
{
    unsigned short k = (unsigned short)m_Field14->vfunc_04(a1, a2, 2);
    a1[k] = 0x23;
    unsigned short n = k + 1;
    if (a3 == 2)
        return n;
    unsigned short c;
    switch ((unsigned int)a3) {
      case 0: c = 0x41; break;
      case 1: c = 0x3f; break;
      case 3: c = 0x40; break;
      default: c = 0x59; break;
    }
    a1[n] = c;
    return (unsigned short)(n + 1);
}

