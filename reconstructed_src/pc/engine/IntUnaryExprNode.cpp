// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/IntUnaryExprNode.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] IntUnaryExprNode::vfunc_00 (0x0048D450, 29 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048D450.cpp --va 0x0048D450 --bin pc --match 'vfunc_00@IntUnaryExprNode@@|vfunc_00@IntUnaryExprNode@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0048D450
// unit: same source as xb 0x0006BF60 (IntUnaryExprNode::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// IntUnaryExprNode::vfunc_00 (0x0006BF60, 28 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00815178;
extern "C" bool DAT_0081517C;

class IntUnaryExprNode
{
public:
    virtual void vfunc_00(int a1);
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int);
};

void IntUnaryExprNode::vfunc_00(int a1)
{
    if (DAT_0081517C) {
        DAT_00815178 += 1;
    }
    a1 = 0;
    vfunc_03(a1);
}

// ============================================================================
// [VERIFIED] IntUnaryExprNode::vfunc_01 (0x0048D470, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When recording is on, writes the node's field at +0x0C and the given position into the next pair of the line table, then compiles the node with mode 0 through i
// ============================================================================
// bin: pc
// va: 0x0048D470
// what: When recording is on, writes the node's field at +0x0C and the given position into the next pair of the line table, then compiles the node with mode 0 through its own slot 4.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_0048D470.cpp --va 0x0048D470 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@IntUnaryExprNode@'

// IntUnaryExprNode::vfunc_01 (PC 0x0048D470, 84 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int, int, int);
};

static int DAT_00815178;    // file-local: the game's instruction order needs it
static unsigned char DAT_0081517C;    // file-local: the game's instruction order needs it
static int DAT_00815188;    // file-local: the game's instruction order needs it

class IntUnaryExprNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1, int a2, int a3, int a4);
};

void IntUnaryExprNode::vfunc_01(int a1, int a2, int a3, int a4)
{
    int r_ecx, t1, t2;

    r_ecx = (int)this;
    if (DAT_0081517C) {
        t1 = DAT_00815178 + DAT_00815178;
        DAT_00815178 = DAT_00815178 + 1;
        t2 = DAT_00815188;
        if (!*(int*)(DAT_00815188 + 36)) goto L_43;
        *(int*)(*(int*)(t2 + 36) + (t1 * 4)) = *(int*)(r_ecx + 12);
        *(int*)(*(int*)(t2 + 36) + (t1 * 4) + 4) = (unsigned short)((unsigned short)a2);
    }
L_43:
    ((Object*)r_ecx)->vfunc_04(a1, a2, 0);
}

// ============================================================================
// [VERIFIED] IntUnaryExprNode::vfunc_03 (0x0048E190, 74 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Computes a mode from a sub-object, sets a flag from it, and returns a value offset by one or two based on the argument.
// ============================================================================
// bin: pc
// va: 0x0048E190
// what: Computes a mode from a sub-object, sets a flag from it, and returns a value offset by one or two based on the argument.
// how: read
// tool: gemini-4 (high effort)
struct Field14
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
    virtual void vfunc_04();
    virtual int vfunc_05();
};

class Class_0048E190
{
public:
    int sub_0048E190(int a1);
    char m_pad00[0x10];
    int m_Field10;      // +0x10
    Field14* m_Field14; // +0x14
    bool m_Field18;     // +0x18
};

int Class_0048E190::sub_0048E190(int a1)
{
    m_Field18 = true;
    int mode = m_Field14->vfunc_05();
    if ((m_Field10 == 0x21 && mode == 2) || mode == 3)
    {
        m_Field18 = false;
    }
    int r = m_Field14->vfunc_03(m_Field18 ? 1 : 2);
    if (a1 != 1)
    {
        return r + 2;
    }
    return r + 1;
}

// ============================================================================
// [VERIFIED] IntUnaryExprNode::vfunc_04 (0x0048E1E0, 193 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits a unary expression with an optional negation or complement and result conversion.
// ============================================================================
// bin: pc
// va: 0x0048E1E0
// what: Emits a unary expression with an optional negation or complement and result conversion.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py x --match sub_0048E1E0 --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
struct Obj
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int, int, int);
};

class Class_0048E1E0
{
public:
    char m_pad00[0x10];
    int m_Field10;
    int sub_0048E1E0(int a1, int a2, int a3);
    Obj* m_Field14;
    bool m_Field18;
};

int Class_0048E1E0::sub_0048E1E0(int a1, int a2, int a3)
{
    unsigned short* buf = (unsigned short*)a1;
    int r = m_Field14->vfunc_04(a1, a2, m_Field18 ? 1 : 2);
    if (m_Field10 == 0x21) {
        buf[(unsigned short)r] = m_Field18 ? 24 : 25;
        r = r + 1;
    } else if (m_Field10 == 0x7e) {
        buf[(unsigned short)r] = 26;
        r = r + 1;
    }
    if(a3==1) return (unsigned short)r;
    unsigned short ch;
    switch(a3) {
    case 0:ch=0x44;break;
    case 2:ch=0x42;break;
    case 3:ch=0x43;break;
    default:ch=0x59;break;
    }
    buf[(unsigned short)r]=ch;
    ++r;
    return (unsigned short)r;
}

