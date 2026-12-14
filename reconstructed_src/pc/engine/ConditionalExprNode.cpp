// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConditionalExprNode.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConditionalExprNode::vfunc_03 (0x0048D940, 86 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sums values from three helper objects and records a flag from one of them.
// ============================================================================
// bin: pc
// va: 0x0048D940
// what: Sums values from three helper objects and records a flag from one of them.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048D940.cpp --va 0x0048D940 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@ConditionalExprNode@@|vfunc_03@ConditionalExprNode@' --size 86

class Iface_E {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual int vt3(int a);
    virtual void s4();
    virtual int vt5();
};

class Obj_E {
public:
    char pad_0[0x10];
    Iface_E* p_10;
    Iface_E* p_18;
    Iface_E* p_14;
    char b_1c;
    int sub_0048D940(int arg);
};

int Obj_E::sub_0048D940(int arg)
{
    unsigned int result = this->p_10->vt5();
    int value;
    if (result == 1) {
        value = this->p_10->vt3(result);
        this->b_1c = 1;
    } else {
        value = this->p_10->vt3(2);
        this->b_1c = 0;
    }
    Iface_E* ptr_14 = this->p_14;
    Iface_E* ptr_18 = this->p_18;
    return (ptr_18->vt3(arg)) + ((ptr_14->vt3(arg)) + value) + 4;
}

// ============================================================================
// [VERIFIED] ConditionalExprNode::vfunc_04 (0x0048D9A0, 132 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits three child instructions with a mode-dependent code and backfills two branch offsets, returning the final buffer index.
// ============================================================================
// bin: pc
// va: 0x0048D9A0
// what: Emits three child instructions with a mode-dependent code and backfills two branch offsets, returning the final buffer index.
// tool: gpt-6.1-sol
// how: read

struct Obj {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v03() = 0;
    virtual void v02() = 0;
    virtual int v04(unsigned short* o, int a, int b) = 0;
};

class Class_0048D9A0
{
public:
    int sub_0048D9A0(unsigned short* out, int a2, int a3);
    char m_pad00[0x10];
    Obj* m_10;
    Obj* m_14;
    Obj* m_18;
    char m_1c;
};

int Class_0048D9A0::sub_0048D9A0(unsigned short*out,int a2,int a3){
 int n=m_10->v04(out,a2,m_1c?1:2);
 out[(unsigned short)n++]=(m_1c!=0)+6;
 int p=(unsigned short)n++;
 n=m_14->v04(out,n,a3);
 out[(unsigned short)n++]=12;
 int q=(unsigned short)n++;
 out[p]=(unsigned short)n;
 n=m_18->v04(out,n,a3);
 out[q]=(unsigned short)n;
 return (unsigned short)n;
}

// ============================================================================
// [VERIFIED] ConditionalExprNode::vfunc_05 (0x0048DA30, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048DA30.cpp --va 0x0048DA30 --bin pc --match 'vfunc_05@ConditionalExprNode@@|vfunc_05@ConditionalExprNode@'
// bin: pc
// va: 0x0048DA30
// unit: byte twin of xb 0x0006C4F0 (ConditionalExprNode::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ConditionalExprNode::vfunc_05 (0x0006C4F0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field14
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
};

class ConditionalExprNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    char m_pad04[0x10];
    Field14* m_Field14; // +0x14
};

void ConditionalExprNode::vfunc_05()
{
    m_Field14->vfunc_05();
}

