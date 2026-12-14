// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StreqExprNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StreqExprNode::vfunc_03 (0x0048DEE0, 58 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Adds two child instruction sizes and fixed overhead, adding one more word for each applicable mode condition.
// ============================================================================
// bin: pc
// va: 0x0048DEE0
// what: Adds two child instruction sizes and fixed overhead, adding one more word for each applicable mode condition.
// tool: gpt-6.1-sol
// how: read

struct Field14
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

struct Field18
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

class Class_0048DEE0
{
public:
    int sub_0048DEE0(int a1);
    char m_pad00[0x14];
    Field14* m_Field14; // +0x14
    Field18* m_Field18; // +0x18
    bool m_Field1C; // +0x1C
};

int Class_0048DEE0::sub_0048DEE0(int a1)
{
    Field18* ptr;
    int result;

    ptr = m_Field18;
    result = m_Field14->vfunc_03(3) + ptr->vfunc_03(3) + 2;
    if (!m_Field1C) {
        result += 1;
    }
    if (a1 != 1) {
        result += 1;
    }
    return result;
}

// ============================================================================
// [VERIFIED] StreqExprNode::vfunc_04 (0x0048DF20, 194 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably writes a short run of 16-bit codes into a buffer, picked by two virtual lookups, and returns its length.
// ============================================================================
// bin: pc
// va: 0x0048DF20
// what: Probably writes a short run of 16-bit codes into a buffer, picked by two virtual lookups, and returns its length.
// how: read
// tool: claude-haiku
// verify: python portal/verify.py reports/to_submit/pc_0048DF20.cpp --va 0x0048DF20 --bin pc --match 'sub_0048DF20' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

struct Field14
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned int vfunc_04(int, int, int);
};

struct Field18
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned int vfunc_04(int, int, int);
};

class Class_0048DF20
{
public:
    char m_pad00[0x14];
    unsigned int sub_0048DF20(int a1, int a2, int a3);
    Field14* m_Field14; // +0x14
    Field18* m_Field18; // +0x18
    bool m_Field1C; // +0x1C
};

unsigned int Class_0048DF20::sub_0048DF20(int a1, int a2, int a3)
{
    unsigned short* buf = (unsigned short*)a1;
    unsigned int r;
    unsigned int c;

    r = m_Field14->vfunc_04(a1, a2, 3);
    buf[(unsigned short)r] = 0x50;
    r = m_Field18->vfunc_04(a1, r + 1, 3);
    buf[(unsigned short)r] = 0x53;
    r++;
    if (!m_Field1C) {
        buf[(unsigned short)r] = 0x18;
        r++;
    }
    if (a3 != 1) {
        switch (a3) {
        case 0:
            c = 0x44;
            break;
        case 2:
            c = 0x42;
            break;
        case 3:
            c = 0x43;
            break;
        default:
            c = 0x59;
            break;
        }
        buf[(unsigned short)r] = (unsigned short)c;
        r++;
    }
    return (unsigned short)r;
}

