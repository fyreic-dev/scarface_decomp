// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDHealth.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 7 functions matched (71.43%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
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
// [VERIFIED] HUDHealth::vfunc_45 (0x005C6800, 119 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Deactivates the HUD element, or if it remains active, updates four UI entries depending on a flag.
// ============================================================================
// bin: pc
// va: 0x005C6800
// what: Deactivates the HUD element, or if it remains active, updates four UI entries depending on a flag.
// tool: claude-haiku
extern "C" void* __cdecl sub_00430570(void);

class Ui_005C6800
{
public:
    void sub_004309D0(int a, void* p);
};

class HUDElement2
{
public:
    bool DeactivateElement(int a1);
};

class Class_005C6800
{
public:
    bool sub_005C6800(int a1);
    char m_pad00[0x64];
    char m_Field64[0x40];
    char m_pad_a4[0x60];
    unsigned char m_Field104;
};

bool Class_005C6800::sub_005C6800(int a1)
{
    if (((HUDElement2*)this)->DeactivateElement(a1)) {
        return true;
    }
    Ui_005C6800* ui = (Ui_005C6800*)sub_00430570();
    ui->sub_004309D0(0x77, this ? (void*)((char*)this + 0x64) : (void*)0);
    if (m_Field104 != 0) {
        ui->sub_004309D0(0x27, (char*)this + 0x64);
        ui->sub_004309D0(0x28, (char*)this + 0x64);
    } else {
        ui->sub_004309D0(0x25, (char*)this + 0x64);
        ui->sub_004309D0(0x26, (char*)this + 0x64);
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

