// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SlotAssignOpNode.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SlotAssignOpNode::vfunc_04 (0x0048EF50, 260 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits child operations, an encoded identifier, stored operation codes, and an optional type conversion into a 16-bit buffer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048EF50.cpp --va 0x0048EF50 --bin pc --match sub_0048EF50@Obj
// bin: pc
// what: Emits child operations, an encoded identifier, stored operation codes, and an optional type conversion into a 16-bit buffer.
// va: 0x0048EF50
// tool: gpt-6.1-sol
// how: read

extern "C" unsigned (__cdecl*DAT_007C1ECC)(int,unsigned short);
static __declspec(noinline) unsigned short sub_0048D260(unsigned sel,unsigned code){
if(sel==3){switch(code){case 0:return 62;case 1:return 60;case 2:return 61;}}
else if(sel==2){switch(code){case 0:return 65;case 1:return 63;case 3:return 64;}}
else if(sel==1){switch(code){case 0:return 68;case 2:return 66;case 3:return 67;}}
return 89;}

struct Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned short v4(int, unsigned short, int);
};

struct Obj {
    char pad0[0x10];
    Iface* p10;
    Iface* p14;
    int p18;
    char pad1c[0x20 - 0x1c];
    Iface* p20;
    int p24;
    int p28;
    int sub_0048EF50(int a1, int a2, int a3);
};

int Obj::sub_0048EF50(int a1, int a2, int a3) {
    unsigned short* o = (unsigned short*)a1;
    unsigned short r = p20->v4(a1, a2, p28);
    if (p14) {
        r=p14->v4(a1,r,3);
        o[r] = 0x4d;
        r++;
    }
    unsigned short s = p10->v4(a1, r, 3);
    o[s++] = 0x32;
    o[s++] = 0x34;
    unsigned int q = DAT_007C1ECC(p18, s);
    o[s++] = (unsigned short)(q >> 16);
    o[s++] = (unsigned short)q;
    if (p14) {
        o[s++] = 0x52;
        o[s++] = 0x35;
    }
    o[s] = (p28 == 2) + 0x36;
    s++;
    o[s] = (unsigned short)p24;
    s++;
    o[s] = (p28 == 2) + 0x39;
    s++;
    if (p28 != a3) {
        o[s] = sub_0048D260(p28,a3);
        s++;
    }
    return s;
}

// ============================================================================
// [VERIFIED] SlotAssignOpNode::vfunc_05 (0x0048F060, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the instruction type after decoding the supplied code.
// ============================================================================
// bin: pc
// va: 0x0048F060
// what: Returns the instruction type after decoding the supplied code.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0048F060.cpp --va 0x0048F060 --bin pc --match sub_0048F060@O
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
struct O {char pad[28];int code;int pad2;int val;int kind;int sub_0048F060();};
int O::sub_0048F060() {
 sub_0048E950(code,&kind,&val);
 return kind;
}

// ============================================================================
// [VERIFIED] SlotAssignOpNode::vfunc_03 (0x0048FEA0, 131 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Maps an operator to a type and code, registers an optional identifier, and sums child output sizes and conversion overhead.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0048FEA0.cpp --va 0x0048FEA0 --bin pc --match sub_0048FEA0@Class_0048FEA0
// bin: pc
// what: Maps an operator to a type and code, registers an optional identifier, and sums child output sizes and conversion overhead.
// va: 0x0048FEA0
// tool: model not recorded
// how: read

static __declspec(noinline) void sub_0048E950(int code, int *kind, int *val) {
    switch (code) {
    case 0x2b:
        *kind = 2;
        *val = 0x1f;
        return;
    case 0x2d:
        *kind = 2;
        *val = 0x20;
        return;
    case 0x2e:
        *kind = 2;
        *val = 0x21;
        return;
    case 0x2f:
        *kind = 2;
        *val = 0x22;
        return;
    case 0x25:
        *kind = 1;
        *val = 0x15;
        return;
    case 0x2a:
        *kind = 1;
        *val = 0x16;
        return;
    case 0x5e:
        *kind = 1;
        *val = 0x14;
        return;
    case 0x7c:
        *kind = 1;
        *val = 0x17;
        return;
    case 0x123:
        *kind = 1;
        *val = 0x1c;
        return;
    case 0x124:
        *kind = 1;
        *val = 0x1b;
        return;
    }
}
struct Field10_0048FEA0 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

struct Field20_0048FEA0 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

struct Field28_0048FEA0 {
    void sub_0048E950();
};

struct Object_0048FEA0 {
    void sub_0048F890(int, int, int);
};

extern "C" Object_0048FEA0 DAT_00815068;
extern "C" int __cdecl sub_00498A00(int);

class Class_0048FEA0 {
  public:
    int sub_0048FEA0(int a1);
    char m_pad00[0x10];
    Field10_0048FEA0 *m_Field10;
    Field10_0048FEA0 *volatile m_Field14;
    int m_Field18;
    int m_Field1C;
    Field20_0048FEA0 *m_Field20;
    int m_Field24;
    int m_Field28;
};

int Class_0048FEA0::sub_0048FEA0(int a1) {
    int value;
    sub_0048E950(m_Field1C, &m_Field28, &m_Field24);
    int saved = m_Field18;
    if (saved) {
        DAT_00815068.sub_0048F890(sub_00498A00(saved), 1, 0);
    }
    value = m_Field20->vfunc_03(m_Field28);
    if (a1 != m_Field28) {
        value += 1;
    }
    if (m_Field14) {
        Field10_0048FEA0 *other = m_Field14;
        return other->vfunc_03(3) + ((m_Field10->vfunc_03(3)) + value) + 10;
    }
    return m_Field10->vfunc_03(3) + value + 7;
}

