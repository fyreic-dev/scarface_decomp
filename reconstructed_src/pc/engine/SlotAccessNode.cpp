// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SlotAccessNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SlotAccessNode::vfunc_04 (0x0048ECE0, 258 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits child instructions and a callback-derived value with type-dependent suffixes, returning the final buffer index.
// ============================================================================
// bin: pc
// va: 0x0048ECE0
// what: Emits child instructions and a callback-derived value with type-dependent suffixes, returning the final buffer index.
// tool: gpt-6.1-sol
// how: read

typedef unsigned short U;
struct F {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual int v4(U*,U,int);};
extern "C" unsigned (__cdecl *DAT_007C1ECC)(int,U);
struct S {char pad[16];F* f10;F* f14;int f18;int sub_0048ECE0(U*,U,int);};
int S::sub_0048ECE0(U* buf,U p,int n) {
if(n==0)return p;
if(f14){p=f14->v4(buf,p,3);buf[p++]=0x4d;}
p=f10->v4(buf,p,3);
buf[p++]=0x32;buf[p++]=0x34;
unsigned v=DAT_007C1ECC(f18,p);buf[p++]=v>>16;buf[p++]=v;
if(f14){buf[p++]=0x52;buf[p++]=0x35;}
switch(n){case 1:buf[p++]=0x36;break;case 2:buf[p++]=0x37;break;case 3:buf[p++]=0x38;break;}
return p;
}

// ============================================================================
// [VERIFIED] SlotAccessNode::vfunc_03 (0x0048FDC0, 89 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0048FDC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0048FDC0.cpp --va 0x0048FDC0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@SlotAccessNode@@|vfunc_03@SlotAccessNode@' --size 89

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0048FDC0 (PC 0x0048FDC0, 89 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

struct Field14 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

struct Object {
    void sub_0048F890(int, int, int);
};

extern "C" Object DAT_00815068;
extern "C" int __cdecl sub_00498A00(int);

class Class_0048FDC0 {
  public:
    int sub_0048FDC0(int arg0);
    char m_pad00[0x10]; /* off 0x0 */
    Field10 *m_Field10; /* off 0x10 */
    Field14 *m_Field14; /* off 0x14 */
    int m_Field18;      /* off 0x18 */
};

int Class_0048FDC0::sub_0048FDC0(int arg0) {
    int value;
    int field_18;

    if (!arg0) {
        return 0;
    }
    value = 0;
    field_18 = m_Field18;
    if (m_Field18) {
        DAT_00815068.sub_0048F890(sub_00498A00(field_18), 1, 0);
    }
    if (m_Field14) {
        value = m_Field14->vfunc_03(3);
        value += 3;
    }
    return m_Field10->vfunc_03(3) + value + 5;
}

