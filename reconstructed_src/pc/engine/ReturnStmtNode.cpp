// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ReturnStmtNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ReturnStmtNode::vfunc_00 (0x0048D4D0, 46 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Bumps a counter when a flag is set, then returns one more than a child's result.
// ============================================================================
// bin: pc
// va: 0x0048D4D0
// what: Bumps a counter when a flag is set, then returns one more than a child's result.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_0048D4D0.cpp --va 0x0048D4D0 --bin pc --match 'sub_0048D4D0'
// bin: pc
// va: 0x0048D4D0
// unit: byte twin of xb 0x0006A3C0 (sub_0006A3C0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0048D4D0 (0x0006A3C0, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

extern "C" int DAT_00815178;
extern "C" bool DAT_0081517C;

class Class_0048D4D0
{
public:
    int sub_0048D4D0(int a1);
    char m_pad00[0x10];
    Field10* m_Field10; // +0x10
};

int Class_0048D4D0::sub_0048D4D0(int a1)
{
    if (DAT_0081517C) {
        DAT_00815178 += 1;
    }
    if (!m_Field10) {
        return 1;
    }
    return m_Field10->vfunc_03(3) + 1;
}

// ============================================================================
// [VERIFIED] ReturnStmtNode::vfunc_01 (0x0048D500, 131 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When recording is on, writes this node's field and index into the line table, then stores opcode 13 at the position returned by its child or its own index and r
// ============================================================================
// bin: pc
// va: 0x0048D500
// what: When recording is on, writes this node's field and index into the line table, then stores opcode 13 at the position returned by its child or its own index and returns the next position.
// tool: GPT-6 Astra for fyreic

// ReturnStmtNode::vfunc_01 (PC 0x0048D500, 131 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int, int, int);
};

static int DAT_00815178;    // file-local: the game's instruction order needs it
static unsigned char DAT_0081517C;    // file-local: the game's instruction order needs it
static int DAT_00815188;    // file-local: the game's instruction order needs it

class ReturnStmtNode
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1, int a2, int a3, int a4);
    char m_pad04[0x8];
    int m_Field0C;
    Object* volatile m_Field10;
};

int ReturnStmtNode::vfunc_01(int a1, int a2, int a3, int a4)
{
    int r_ecx, r_esi, t1, t2, t6, res;

    r_ecx = (int)this;
    r_esi = a2;
    if (DAT_0081517C) {
        t1 = DAT_00815178 + DAT_00815178;
        DAT_00815178 = DAT_00815178 + 1;
        t2 = DAT_00815188;
        if (!*(int*)(DAT_00815188 + 36)) goto L_43;
        *(int*)(*(int*)(t2 + 36) + (t1 * 4)) = *(int*)(r_ecx + 12);
        *(int*)(*(int*)(t2 + 36) + (t1 * 4) + 4) = (unsigned short)((unsigned short)a2);
    }
L_43:
    if (!m_Field10) {
        r_ecx = a1;
        *(unsigned short*)(r_ecx + (((unsigned short)r_esi) * 2)) = 13;
        r_esi += 1;
        return (unsigned short)r_esi;
    }
    r_ecx = (int)m_Field10;
    t6 = r_esi;
    r_esi = a1;
    res = ((Object*)r_ecx)->vfunc_04(a1, t6, 3);
    *(unsigned short*)(r_esi + (((unsigned short)res) * 2)) = 13;
    return (unsigned short)(res + 1);
}

