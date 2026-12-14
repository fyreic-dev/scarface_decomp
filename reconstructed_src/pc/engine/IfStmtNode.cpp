// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/IfStmtNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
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

// ============================================================================
// [VERIFIED] IfStmtNode::vfunc_01 (0x0048D640, 262 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Compiles an if statement: records its line when recording, compiles the test, emits the branch opcode and offsets, then the then-block, a jump over the else-blo
// ============================================================================
// bin: pc
// va: 0x0048D640
// what: Compiles an if statement: records its line when recording, compiles the test, emits the branch opcode and offsets, then the then-block, a jump over the else-block and the else-block.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_0048D640.cpp --va 0x0048D640 --bin pc --match 'vfunc_01@IfStmtNode@'

struct Node_0048D640
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned short vfunc_04(unsigned short*, unsigned short, int);
};

struct Table_0048D640
{
    char pad00[0x24];
    int* m_Field24;
};

static int DAT_00815178;    // file-local: the game's instruction order needs it
static unsigned char DAT_0081517C;    // file-local: the game's instruction order needs it
static Table_0048D640* DAT_00815188;    // file-local: the game's instruction order needs it
extern "C" unsigned short __cdecl sub_0048D1E0(void*, unsigned short*, unsigned short, int, int);

class IfStmtNode
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(unsigned short* code, unsigned short ip, int a3, int a4);
    char m_pad04[8];
    int m_Field0C; // +0x0C
    Node_0048D640* m_Field10; // +0x10
    void* m_Field14; // +0x14
    void* m_Field18; // +0x18
    unsigned short m_Field1C; // +0x1C
    char m_pad1E[2];
    unsigned short m_Field20; // +0x20
    char m_pad22[2];
    bool m_Field24; // +0x24
};

int IfStmtNode::vfunc_01(unsigned short* code, unsigned short ip, int a3, int a4)
{
    unsigned int start = ip;
    if (DAT_0081517C) {
        int index = DAT_00815178 + DAT_00815178;
        DAT_00815178 = DAT_00815178 + 1;
        if (DAT_00815188->m_Field24) {
            DAT_00815188->m_Field24[index] = m_Field0C;
            DAT_00815188->m_Field24[index + 1] = start;
        }
    }
    ip = m_Field10->vfunc_04(code, ip, m_Field24 ? 1 : 2);
    code[ip++] = m_Field24 ? 7 : 6;
    if (m_Field18) {
        code[ip++] = m_Field20 + start;
        ip = sub_0048D1E0(m_Field14, code, ip, a3, a4);
        code[ip++] = 0xC;
        code[ip++] = m_Field1C + start;
        return sub_0048D1E0(m_Field18, code, ip, a3, a4);
    }
    code[ip++] = m_Field1C + start;
    return sub_0048D1E0(m_Field14, code, ip, a3, a4);
}

