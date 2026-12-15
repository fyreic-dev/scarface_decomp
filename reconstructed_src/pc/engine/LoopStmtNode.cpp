// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LoopStmtNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LoopStmtNode::vfunc_01 (0x0048D820, 282 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Compiles a loop statement: records its line when recording, compiles the init, the entry test (unless it is a do-loop) with its exit branch, the body, the step
// ============================================================================
// bin: pc
// va: 0x0048D820
// what: Compiles a loop statement: records its line when recording, compiles the init, the entry test (unless it is a do-loop) with its exit branch, the body, the step and the closing test with its branch back.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_0048D820.cpp --va 0x0048D820 --bin pc --match 'vfunc_01@LoopStmtNode@'

struct Node_0048D820
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned short vfunc_04(unsigned short*, unsigned short, int);
};

struct Table_0048D820
{
    char pad00[0x24];
    int* m_Field24;
};

static int DAT_00815178;    // file-local: the game's instruction order needs it
static unsigned char DAT_0081517C;    // file-local: the game's instruction order needs it
static Table_0048D820* DAT_00815188;    // file-local: the game's instruction order needs it
extern "C" unsigned short __cdecl sub_0048D1E0(void*, unsigned short*, unsigned short, unsigned short, unsigned short);

class LoopStmtNode
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(unsigned short* code, unsigned short ip, int a3, int a4);
    char m_pad04[8];
    int m_Field0C; // +0x0C
    Node_0048D820* m_Field10; // +0x10
    Node_0048D820* m_Field14; // +0x14
    Node_0048D820* m_Field18; // +0x18
    void* m_Field1C; // +0x1C
    bool m_Field20; // +0x20
    char m_pad21[3];
    unsigned short m_Field24; // +0x24
    char m_pad26[2];
    unsigned short m_Field28; // +0x28
    char m_pad2A[2];
    unsigned short m_Field2C; // +0x2C
    char m_pad2E[2];
    bool m_Field30; // +0x30
};

int LoopStmtNode::vfunc_01(unsigned short* code, unsigned short ip, int a3, int a4)
{
    if (DAT_0081517C) {
        int index = DAT_00815178 + DAT_00815178;
        DAT_00815178 = DAT_00815178 + 1;
        if (DAT_00815188->m_Field24) {
            DAT_00815188->m_Field24[index] = m_Field0C;
            DAT_00815188->m_Field24[index + 1] = ip;
        }
    }
    unsigned int start = ip;
    if (m_Field14) {
        ip = m_Field14->vfunc_04(code, ip, 0);
    }
    if (!m_Field20) {
        ip = m_Field10->vfunc_04(code, ip, m_Field30 ? 1 : 2);
        code[ip++] = m_Field30 ? 7 : 6;
        code[ip++] = m_Field24 + start;
    }
    ip = sub_0048D1E0(m_Field1C, code, ip, m_Field28 + start, m_Field24 + start);
    if (m_Field18) {
        ip = m_Field18->vfunc_04(code, ip, 0);
    }
    ip = m_Field10->vfunc_04(code, ip, m_Field30 ? 1 : 2);
    code[ip++] = m_Field30 ? 9 : 8;
    code[ip++] = m_Field2C + start;
    return ip;
}

