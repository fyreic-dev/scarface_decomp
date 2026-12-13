// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FloatBinaryExprNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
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

