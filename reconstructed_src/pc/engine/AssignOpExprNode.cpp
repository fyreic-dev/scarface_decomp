// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AssignOpExprNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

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

