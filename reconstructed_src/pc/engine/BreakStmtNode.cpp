// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BreakStmtNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BreakStmtNode::vfunc_00 (0x0048D2D0, 59 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048D2D0.cpp --va 0x0048D2D0 --bin pc --match 'vfunc_00@BreakStmtNode@@|vfunc_00@BreakStmtNode@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0048D2D0
// unit: same source as xb 0x0006BE00 (BreakStmtNode::vfunc_00): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

extern "C" char DAT_00739D9C[];
extern "C" unsigned char DAT_0081517C;
extern "C" int DAT_00815178;
extern "C" void __cdecl sub_005E1BB0(int level, const char* message, int a3, int a4);

class BreakStmtNode
{
public:
    virtual int vfunc_00(int a1);

    int m_04;
    int m_08;
    int m_0C;
};

// Script break statement: inside a loop it counts itself (when counting is on) and returns 2;
// outside one it reports an error (with two of the node's fields) and returns 0.
int BreakStmtNode::vfunc_00(int a1)
{
    if (a1) {
        if (DAT_0081517C)
            DAT_00815178++;
        return 2;
    }
    sub_005E1BB0(0, DAT_00739D9C, m_08, m_0C);
    return 0;
}

// ============================================================================
// [VERIFIED] BreakStmtNode::vfunc_01 (0x0048D310, 119 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores 12 and a value at the index and the next slot in the buffer, and returns the index after them.
// ============================================================================
// bin: pc
// va: 0x0048D310
// what: Stores 12 and a value at the index and the next slot in the buffer, and returns the index after them.
// tool: GPT-6 Astra for fyreic

static int DAT_00815178;
static unsigned char DAT_0081517C;
static int DAT_00815188;

class BreakStmtNode
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1, int a2, int a3, unsigned short a4);
    char m_pad04[0x8];
    int m_Field0C;
};

int BreakStmtNode::vfunc_01(int a1, int a2, int a3, unsigned short a4)
{
    int t1, t2;

    if (a4) {
        if (DAT_0081517C) {
            t1 = DAT_00815178 + DAT_00815178;
            DAT_00815178 = DAT_00815178 + 1;
            t2 = DAT_00815188;
            if (*(int*)(t2 + 36)) {
                *(int*)(*(int*)(t2 + 36) + (t1 * 4)) = m_Field0C;
                *(int*)(*(int*)(t2 + 36) + (t1 * 4) + 4) = (unsigned short)a2;
            }
        }
        *(unsigned short*)(a1 + (((unsigned short)a2) * 2)) = 12;
        a2 += 1;
        *(unsigned short*)(a1 + (((unsigned short)a2) * 2)) = a4;
        unsigned short r = (unsigned short)(a2 + 1);
        return r;
    }
    return (unsigned short)a2;
}

