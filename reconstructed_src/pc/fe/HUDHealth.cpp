// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDHealth.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDHealth::vfunc_29 (0x005C6550, 288 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably builds two child objects from named resources, positioning them and passing values from stored fields.
// ============================================================================
// bin: pc
// va: 0x005C6550
// what: Probably builds two child objects from named resources, positioning them and passing values from stored fields.
// how: read
// tool: claude-haiku
struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2(int a);
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned char a, unsigned char b, unsigned char c);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29(int a);
    virtual void v30();
    virtual void v31();
    virtual void v32(unsigned char* a, unsigned char* b, unsigned char* c);
    void sub_004073F0();
    void sub_005DBE20(void* p, int n);
    void sub_004C0380(void* p);
    void sub_005DB220(float a, float b, float c, float d);
};

struct Unk_005C6550 {
    char pad_00[0x78];              /* off 0x0 */
    void *field_78;                 /* off 0x78 */
    char pad_7C[0x1C];              /* off 0x7C */
    void *field_98;                 /* off 0x98 */
    void *field_9C;                 /* off 0x9C */
    char pad_A0[0x4];               /* off 0xA0 */
    Obj field_A4;                   /* off 0xA4 */
    char pad_A8[0x24];              /* off 0xA8 */
    Obj field_CC;                   /* off 0xCC */
    char pad_D0[0x20];              /* off 0xD0 */
    void *field_F0;                 /* off 0xF0 */
    void *field_F4;                 /* off 0xF4 */
    char pad_F8[0x4];               /* off 0xF8 */
    unsigned char field_FC;         /* off 0xFC */
    unsigned char field_FD;         /* off 0xFD */
    unsigned char field_FE;         /* off 0xFE */
};

struct Cls {
    void sub_005C6550();
    void sub_005C6260();
};

extern "C" void* __cdecl sub_00438F20(char* name);
extern "C" char DAT_00753E48[];
extern "C" char DAT_00753E34[];

void Cls::sub_005C6550() {
    Unk_005C6550 *self = (Unk_005C6550 *)this;
    sub_005C6260();
    self->field_98 = sub_00438F20(DAT_00753E48);
    if (self->field_78 != 0) {
        ((Obj*)self->field_F0)->sub_004073F0();
        ((Obj*)self->field_F0)->sub_005DBE20(self->field_78, 3);
        self->field_A4.sub_004C0380(self->field_F0);
        ((Obj*)self->field_78)->v32(&self->field_FC, &self->field_FD, &self->field_FE);
        self->field_A4.v5(self->field_FC, self->field_FD, self->field_FE);
        self->field_A4.sub_005DB220((float)self->field_FC, 0.0f, 200.0f, 0.0f);
        self->field_A4.v2(0);
    }
    self->field_9C = sub_00438F20(DAT_00753E34);
    ((Obj*)self->field_9C)->v29(0);
    ((Obj*)self->field_F4)->sub_004073F0();
    ((Obj*)self->field_F4)->sub_005DBE20(self->field_9C, 4);
    self->field_CC.sub_004C0380(self->field_F4);
    self->field_CC.sub_005DB220(0.0f, 150.0f, 250.0f, 0.0f);
}

// ============================================================================
// [VERIFIED] HUDHealth::vfunc_37 (0x005C6670, 114 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true if the base check passes; otherwise drives two objects' flags from a config check and returns false.
// ============================================================================
// bin: pc
// va: 0x005C6670
// what: Returns true if the base check passes; otherwise drives two objects' flags from a config check and returns false.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_0074E044[];
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __cdecl sub_004C05C0(int);

class V {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(int);
};

class Con {
public:
    static int evaluate(int, int, int, int, int);
};

class Class_005C6670 {
public:
    bool sub_005C6670(int a1, int a2);
    bool sub_005C6420(int a1, int a2);
    char pad0[0x78];
    V* f78;
    char pad1[0x98 - 0x7c];
    V* f98;
};

bool Class_005C6670::sub_005C6670(int a1, int a2) {
    if (sub_005C6420(a1, a2)) {
        return true;
    }
    if (f98 != 0) {
        int v = sub_004922D0((int)DAT_0074E044, 0, 0, 0, -1);
        if (sub_004C05C0(v)) {
            f98->v17(1);
        } else {
            f98->v17(0);
        }
    }
    if (f78 != 0) {
        f78->v17(1);
    }
    return false;
}

// ============================================================================
// [VERIFIED] HUDHealth::vfunc_44 (0x005C66F0, 259 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Registers an event listener and updates a child control after activation.
// ============================================================================
// bin: pc
// va: 0x005C66F0
// what: Registers an event listener and updates a child control after activation.
// how: read
// tool: gpt-6.1-sol
struct Child { virtual void f0(int); virtual void f1(int); virtual void f2(int); virtual void f3(int); virtual void f4(int); virtual void f5(int); virtual void f6(int); virtual void f7(int); virtual void f8(int); virtual void f9(int); virtual void f10(int); virtual void f11(int); virtual void f12(int); virtual void f13(int); virtual void f14(int); virtual void f15(int); virtual void f16(int); virtual void f17(int); void sub_00438190(int); };
struct HUDElement2 { bool ActivateElement(int); virtual void f0(int); virtual void f1(int); virtual void f2(int); virtual void f3(int); virtual void f4(int); virtual void f5(int); virtual void f6(int); virtual void f7(int); virtual void f8(int); virtual void f9(int); virtual void f10(int); virtual void f11(int); virtual void f12(int); virtual void f13(int); virtual void f14(int); virtual void f15(int); virtual void f16(int); virtual void f17(int); virtual void f18(int); virtual void f19(int); virtual void f20(int); virtual void f21(int); virtual void f22(int); virtual void f23(int); virtual void f24(int); virtual void f25(int); virtual void f26(int); virtual void f27(int); virtual void f28(int); virtual void f29(int); virtual void f30(int); virtual void f31(int); virtual void f32(int); virtual void f33(int); virtual void f34(int); virtual void f35(int); virtual void f36(int); virtual void f37(int); virtual void f38(int); virtual void f39(int); virtual void f40(int); virtual void f41(int); virtual void f42(int); virtual void f43(int); virtual void f44(int); virtual void f45(int); virtual void f46(int); virtual void f47(int); virtual void f48(int); virtual void f49(int); virtual void f50(int); virtual void f51(int); virtual void f52(int); virtual void f53(int); virtual void f54(int); virtual void f55(int); virtual void f56(int); virtual void f57(int); virtual void f58(int); virtual void f59(int); virtual void f60(float,int); virtual void f61(float); };
struct Manager { void sub_00430920(int,void*,int); int sub_00430580(int,int); float sub_00430590(int,int); };
struct Self : HUDElement2 { 
char a[0x60]; char data[0x14]; Child* child; char b[0x88]; bool flag;
};
extern "C" Manager* __cdecl sub_00430570();
extern "C" bool __fastcall sub_005C66F0(Self* s,int,int arg) {
if(s->ActivateElement(arg)) return true;
Manager* m=sub_00430570();
m->sub_00430920(0x77,s?s->data:0,0);
s->flag=m->sub_00430580(0x77,0)>=1;
if(s->flag) {
m->sub_00430920(0x27,s->data,0);
m->sub_00430920(0x28,s->data,0);
s->f61(m->sub_00430590(0x28,0));
s->f60(m->sub_00430590(0x27,0),1);
} else {
m->sub_00430920(0x25,s->data,0);
m->sub_00430920(0x26,s->data,0);
s->f61(m->sub_00430590(0x26,0));
s->f60(m->sub_00430590(0x25,0),1);
}
if(s->child) {
s->child->sub_00438190(m->sub_00430580(0x78,0));
s->child->f17(1);
}
return false;
}

// ============================================================================
// [VERIFIED] HUDHealth::vfunc_45 (0x005C6800, 119 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Deactivates the HUD element, or if it remains active, updates four UI entries depending on a flag.
// ============================================================================
// bin: pc
// va: 0x005C6800
// what: Deactivates the HUD element, or if it remains active, updates four UI entries depending on a flag.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C6800.cpp --va 0x005C6800 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@HUDHealth@@|vfunc_45@HUDHealth@' --size 119

extern "C" void *__cdecl sub_00430570(void);

class Unk_005C6800 {
  public:
    void sub_004309D0(int arg0, void *arg1);
};

class HUDElement2 {
  public:
    bool DeactivateElement(int a1);
};

class Class_005C6800 {
  public:
    bool sub_005C6800(int arg0);
    char m_pad00[0x64];       /* off 0x0 */
    char m_Field64[0x40];     /* off 0x64 */
    char m_pad_a4[0x60];      /* off 0xa4 */
    unsigned char m_Field104; /* off 0x104 */
};

bool Class_005C6800::sub_005C6800(int arg0) {
    if (((HUDElement2 *)this)->DeactivateElement(arg0)) {
        return true;
    }
    Unk_005C6800 *ptr = (Unk_005C6800 *)sub_00430570();
    ptr->sub_004309D0(0x77, this ? (void *)m_Field64 : (void *)0);
    if (m_Field104 != 0) {
        ptr->sub_004309D0(0x27, m_Field64);
        ptr->sub_004309D0(0x28, m_Field64);
    } else {
        ptr->sub_004309D0(0x25, m_Field64);
        ptr->sub_004309D0(0x26, m_Field64);
    }
    return false;
}

// ============================================================================
// [VERIFIED] HUDHealth::vfunc_00 (0x005C7970, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDHealth::vfunc_00 (0x005C7970, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008291EC[];

class HUDHealth
{
public:
    virtual void* vfunc_00();
};

void* HUDHealth::vfunc_00()
{
    return DAT_008291EC;
}

// ============================================================================
// [VERIFIED] HUDHealth::vfunc_01 (0x005C8BE0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDHealth::vfunc_01 (0x005C8BE0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C7980(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDHealth
{
public:
    virtual void vfunc_00();
    virtual HUDHealth* vfunc_01(int a1);
};

HUDHealth* HUDHealth::vfunc_01(int a1)
{
    sub_005C7980();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

