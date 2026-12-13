// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/IfStmtNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] IfStmtNode::vfunc_00 (0x0048D590, 176 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Totals the encoded sizes of two node lists and records the second list's starting offset.
// ============================================================================
// bin: pc
// va: 0x0048D590
// what: Totals the encoded sizes of two node lists and records the second list's starting offset.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0048D590.cpp --va 0x0048D590 --bin pc --match 'sub_0048D590' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: starter draft written from the bytes (no AI)

extern "C" unsigned char DAT_0081517C;
extern "C" int DAT_00815178;

struct Obj_0048D590
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual int s3(int);
    virtual void s4();
    virtual int s5();
};

struct Node_0048D590
{
    virtual int s0(int);
    Node_0048D590* next;
};

class Class_0048D590
{
public:
    int sub_0048D590(int a1);
    int m_00[4];
    Obj_0048D590* m_10;
    Node_0048D590* m_14;
    Node_0048D590* m_18;
    long m_1C;
    int m_20;
    unsigned char m_24;
};

int Class_0048D590::sub_0048D590(int a1)
{
    int t, acc, v;
    Node_0048D590* n;
    if (DAT_0081517C) {
        DAT_00815178 += 1;
    }
    if (m_10->s5() == 1) {
        t = m_10->s3(1);
        m_24 = 1;
    } else {
        t = m_10->s3(2);
        m_24 = 0;
    }
    acc = 0;
    n = m_14;
    while (n) {
        acc += n->s0(a1);
        n = n->next;
    }
    n = m_18;
    if (n == 0) {
        m_1C = acc + t + 2;
    } else {
    m_20 = acc + t + 4;
    acc = 0;
    while (n) {
        acc += n->s0(a1);
        n = n->next;
    }
    m_1C = m_20 + acc;
    }
    return m_1C;
}

