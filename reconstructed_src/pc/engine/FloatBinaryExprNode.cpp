// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FloatBinaryExprNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FloatBinaryExprNode::vfunc_03 (0x0048DA40, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the sum of two sub-object query results plus one, with one more added when the argument is not 2.
// ============================================================================
// bin: pc
// va: 0x0048DA40
// what: Returns the sum of two sub-object query results plus one, with one more added when the argument is not 2.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
class Obj_0048DA40
{
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual int f3(int a);
};

class Class_0048DA40
{
public:
    int sub_0048DA40(int a1);
    char m_pad00[0x14];
    Obj_0048DA40* m_14;
    Obj_0048DA40* m_18;
};

int Class_0048DA40::sub_0048DA40(int a1)
{
    Obj_0048DA40* o1 = m_18;
    int r = m_14->f3(2);
    r = r + o1->f3(2) + 1;
    if (a1 != 2) {
        r = r + 1;
    }
    return r;
}

// ============================================================================
// [VERIFIED] FloatBinaryExprNode::vfunc_04 (0x0048DA70, 236 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits the bytecode for a binary float expression: both operands, the operator opcode, then a conversion opcode chosen by the mode.
// ============================================================================
// bin: pc
// va: 0x0048DA70
// what: Emits the bytecode for a binary float expression: both operands, the operator opcode, then a conversion opcode chosen by the mode.
// tool: claude-opus-5-5 (swarm2 T8)
struct ExprNode_0048DA70
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(unsigned short* code, unsigned short pos, int mode);
};

class FloatBinaryExprNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(unsigned short* code, unsigned short pos, int mode);
    char m_pad04[0xC];
    int m_Op; // +0x10
    ExprNode_0048DA70* m_Left; // +0x14
    ExprNode_0048DA70* m_Right; // +0x18
};

int FloatBinaryExprNode::vfunc_04(unsigned short* code, unsigned short pos, int mode)
{
    unsigned short p = m_Right->vfunc_04(code, pos, 2);
    p = m_Left->vfunc_04(code, p, 2);
    unsigned short op = 0x59;
    switch (m_Op) {
    case '+': op = 0x1F; break;
    case '-': op = 0x20; break;
    case '/': op = 0x22; break;
    case '*': op = 0x21; break;
    }
    code[p++] = op;
    if (mode != 2) {
        switch (mode) {
        case 0: op = 0x41; break;
        case 1: op = 0x3F; break;
        case 3: op = 0x40; break;
        default: op = 0x59; break;
        }
        code[p++] = op;
    }
    return p;
}

