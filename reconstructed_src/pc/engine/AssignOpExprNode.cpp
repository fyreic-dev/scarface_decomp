// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AssignOpExprNode.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AssignOpExprNode::vfunc_04 (0x0048EA30, 300 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Compiles an assignment operator: the target's address, the variable id (with load and operator codes when it has a value expression), the store opcodes for its
// ============================================================================
// bin: pc
// va: 0x0048EA30
// what: Compiles an assignment operator: the target's address, the variable id (with load and operator codes when it has a value expression), the store opcodes for its type and slot, and a conversion code when the wanted type differs.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_0048EA30.cpp --va 0x0048EA30 --bin pc --match 'vfunc_04@AssignOpExprNode@'

static __declspec(noinline) unsigned short sub_0048D260(unsigned sel, unsigned code)
{
    if (sel == 3) {
        switch (code) { case 0: return 62; case 1: return 60; case 2: return 61; }
    } else if (sel == 2) {
        switch (code) { case 0: return 65; case 1: return 63; case 3: return 64; }
    } else if (sel == 1) {
        switch (code) { case 0: return 68; case 2: return 66; case 3: return 67; }
    }
    return 89;
}

extern "C" unsigned (__cdecl* DAT_007C1ECC)(int, unsigned short);

struct Node_0048EA30
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned vfunc_04(unsigned short*, unsigned short, unsigned);
};

class AssignOpExprNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual unsigned vfunc_04(unsigned short* out, unsigned short ip, unsigned type);
    char m_pad04[0xC];
    int m_Field10; // +0x10
    bool m_Field14; // +0x14
    char m_pad15[0x3];
    Node_0048EA30* m_Field18; // +0x18
    Node_0048EA30* m_Field1C; // +0x1C
    char m_pad20[4];
    unsigned short m_Field24; // +0x24
    char m_pad26[2];
    unsigned m_Field28; // +0x28
};

unsigned AssignOpExprNode::vfunc_04(unsigned short* out, unsigned short ip, unsigned type)
{
    unsigned short n = m_Field18->vfunc_04(out, ip, m_Field28);
    if (!m_Field1C) {
        out[n++] = (m_Field14 ? 1 : 0) + 0x26;
        unsigned value = DAT_007C1ECC(m_Field10, n);
        out[n++] = (unsigned short)(value >> 16);
        out[n++] = (unsigned short)value;
    } else {
        out[n++] = 0x49;
        unsigned value = DAT_007C1ECC(m_Field10, n);
        out[n++] = (unsigned short)(value >> 16);
        out[n++] = (unsigned short)value;
        out[n++] = 0x4d;
        n = m_Field1C->vfunc_04(out, n, 3);
        out[n++] = 0x51;
        out[n++] = (m_Field14 ? 1 : 0) + 0x2a;
    }
    out[n++] = (m_Field28 == 2 ? 1 : 0) + 0x2c;
    out[n++] = m_Field24;
    out[n++] = (m_Field28 == 2 ? 1 : 0) + 0x2f;
    if (m_Field28 != type) {
        out[n++] = sub_0048D260(m_Field28, type);
    }
    return n;
}

// ============================================================================
// [VERIFIED] AssignOpExprNode::vfunc_05 (0x0048EB60, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Decodes an instruction and returns its kind.
// ============================================================================
// bin: pc
// va: 0x0048EB60
// what: Decodes an instruction and returns its kind.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0048EB60.cpp --va 0x0048EB60 --bin pc --match sub_0048EB60@X
static __declspec(noinline) void sub_0048E950(int code,int* kind,int* value) {
switch(code) {
case 0x2a: *kind=2; *value=0x1f; return;
case 0x2b: *kind=2; *value=0x20; return;
case 0x2d: *kind=2; *value=0x21; return;
case 0x2f: *kind=2; *value=0x22; return;
case 0x25: *kind=1; *value=0x15; return;
case 0x26: *kind=1; *value=0x16; return;
case 0x5e: *kind=1; *value=0x14; return;
case 0x7c: *kind=1; *value=0x17; return;
case 0x123: *kind=1; *value=0x1c; return;
case 0x124: *kind=1; *value=0x1b; return;
}
}
struct X {char pad[32];int code,value,kind; int sub_0048EB60();};
int X::sub_0048EB60() {sub_0048E950(code,&kind,&value); return kind;}

// ============================================================================
// [VERIFIED] AssignOpExprNode::vfunc_03 (0x0048FCD0, 111 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Maps an operator to its type and code, optionally registers a formatted identifier, and returns the computed output size.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048FCD0.cpp --va 0x0048FCD0 --bin pc --match sub_0048FCD0@Obj
// bin: pc
// what: Maps an operator to its type and code, optionally registers a formatted identifier, and returns the computed output size.
// va: 0x0048FCD0
// tool: gpt-6.1-sol
// how: read

static __declspec(noinline) void sub_0048E950(int code,int* kind,int* val) {
 switch(code) {
 case 0x2b:*kind=2;*val=0x1f;return;
 case 0x2d:*kind=2;*val=0x20;return;
 case 0x2e:*kind=2;*val=0x21;return;
 case 0x2f:*kind=2;*val=0x22;return;
 case 0x25:*kind=1;*val=0x15;return;
 case 0x2a:*kind=1;*val=0x16;return;
 case 0x5e:*kind=1;*val=0x14;return;
 case 0x7c:*kind=1;*val=0x17;return;
 case 0x123:*kind=1;*val=0x1c;return;
 case 0x124:*kind=1;*val=0x1b;return;
 }
}
struct Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3(int);
};

struct Sub28 {
    void sub_0048E950();
    int m_00;
};

struct Glob {
    void sub_0048F890(int,int,int);
};

extern "C" Glob DAT_00815068;
extern "C" int __cdecl sub_00498A00(int);

struct Obj {
    char pad00[0x10];
    int m_10;
    char pad14[4];
    Iface* m_18;
    Iface* m_1c;
    int m_20;
    int m_24;
    Sub28 m_28;
    int sub_0048FCD0(int a1);
};

int Obj::sub_0048FCD0(int a1) {
    sub_0048E950(m_20,&m_28.m_00,&m_24);
    if (m_10) {
        DAT_00815068.sub_0048F890(sub_00498A00(m_10),1,0);
    }
    int r = m_18->v3(m_28.m_00);
    if (a1 != m_28.m_00) {
        r++;
    }
    if (!m_1c) {
        return r + 6;
    }
    return m_1c->v3(3) + r + 9;
}

