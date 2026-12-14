// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AirplaneTemplate.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AirplaneTemplate::vfunc_00 (0x0061B990, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AirplaneTemplate::vfunc_00 (0x0061B990, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D420[];

class AirplaneTemplate
{
public:
    virtual void* vfunc_00();
};

void* AirplaneTemplate::vfunc_00()
{
    return DAT_0082D420;
}

// ============================================================================
// [VERIFIED] AirplaneTemplate::vfunc_01 (0x0061BA20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AirplaneTemplate::vfunc_01 (0x0061BA20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0061B980(void);
extern "C" void __cdecl sub_0043CE70(int);

class AirplaneTemplate
{
public:
    virtual void vfunc_00();
    virtual AirplaneTemplate* vfunc_01(int a1);
};

AirplaneTemplate* AirplaneTemplate::vfunc_01(int a1)
{
    sub_0061B980();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AirplaneTemplate::vfunc_04 (0x0061BA40, 219 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resolves vehicle template references and caches component pointers at offsets 300 and 112, returning the final cached pointer.
// ============================================================================
// bin: pc
// va: 0x0061BA40
// what: Resolves vehicle template references and caches component pointers at offsets 300 and 112, returning the final cached pointer.
// tool: x86-msvc71-q27-auto-r002
// how: read

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007E013C[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" int __cdecl sub_00444540(int, int);
extern "C" void __stdcall sub_0062E510(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct Unk_0061BA40_2 {
    void sub_004BF5B0(int);
};

class Class_0061BA40 {
  public:
    int sub_0061BA40(int arg0);
    char m_pad00[0x90];      /* off 0x0 */
    int m_Field90;           /* off 0x90 */
    int m_Field94;           /* off 0x94 */
    int m_Field98;           /* off 0x98 */
    char m_pad9C[0x50];      /* off 0x9C */
    int m_FieldEC;           /* off 0xEC */
    int m_FieldF0;           /* off 0xF0 */
    int m_FieldF4;           /* off 0xF4 */
    Unk_0061BA40_2 m_FieldF8; /* off 0xF8 */
    char m_padF9[0x3];       /* off 0xF9 */
    int m_FieldFC;           /* off 0xFC */
    Unk_0061BA40_2 m_Field100; /* off 0x100 */
};

int Class_0061BA40::sub_0061BA40(int arg0) {
    int value0;
    int value1;
    int value2;
    int value3;
    int value4;
    int value5;

    sub_0062E510(arg0);
    value0 = sub_00443A00(m_Field90);
    m_FieldF8.sub_004BF5B0(value0);
    value1 = 0;
    if (sub_00443A00(*(int *)&m_FieldF8)) {
        value1 = sub_00443A00(*(int *)&m_FieldF8);
        value1 += 300;
    }
    value2 = m_FieldFC;
    m_FieldEC = value1;
    if (value2) {
        value3 = sub_00444540(value2, 0);
        value4 = sub_007027CC(value3, 0, (int)DAT_007B8C70, (int)DAT_007E013C, 0);
        m_Field100.sub_004BF5B0(value4);
    } else {
        m_Field100.sub_004BF5B0(0);
    }
    value5 = sub_00443A00(m_Field94);
    if (value5) {
        value5 += 112;
    } else {
        value5 = 0;
    }
    m_FieldF0 = value5;
    value5 = sub_00443A00(m_Field98);
    if (value5) {
        value5 += 112;
    } else {
        value5 = 0;
    }
    m_FieldF4 = value5;
    return value5;
}

// ============================================================================
// [VERIFIED] AirplaneTemplate::vfunc_11 (0x0062D870, 111 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks two linked objects and, when their flags are set, updates one and notifies the other.
// ============================================================================
// bin: pc
// va: 0x0062D870
// what: Checks two linked objects and, when their flags are set, updates one and notifies the other.
// tool: claude-haiku
extern "C" char DAT_0082c020[];
extern "C" void* __cdecl sub_00443A00(void* p);

struct G {
    unsigned char sub_00602420(int a, int b);
    void sub_00708110(int a);
};

struct Obj {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void v11();
    char p0[0x22 - 4];
    unsigned char b22;
};

struct Self {
    char p0[0x30];
    int f30;
    char p1[0x90 - 0x34];
    void* f90;
    char p2[0xd4 - 0x94];
    int fd4;
};

extern "C" void __fastcall sub_0062D870(void* self, int unused) {
    Self* s = (Self*)self;
    if (s->fd4 != 0) {
        int v = s->f30;
        if (((G*)*(void**)DAT_0082c020)->sub_00602420(1, v)) {
            ((G*)*(void**)DAT_0082c020)->sub_00708110(0);
        }
    }
    Obj* a = (Obj*)sub_00443A00(s->f90);
    if (a != 0) {
        Obj* b = (Obj*)sub_00443A00(s->f90);
        if (b->b22 != 0) {
            Obj* c = (Obj*)sub_00443A00(s->f90);
            c->v11();
        }
    }
}

// ============================================================================
// [VERIFIED] AirplaneTemplate::vfunc_10 (0x0062E910, 243 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies state into an inactive linked object, applies linked transform data and a shared value when eligible, and initializes its helper.
// ============================================================================
// bin: pc
// va: 0x0062E910
// what: Copies state into an inactive linked object, applies linked transform data and a shared value when eligible, and initializes its helper.
// tool: claude-haiku
// how: read

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    void sub_004CCFA0(int);
    bool sub_00602420(int, int);
    void sub_00708110(int);
};

struct Unk_00443A00 {
    char pad_00[0x20];       /* off 0x0 */
    unsigned short field_20; /* off 0x20 */
    bool field_22;           /* off 0x22 */
    char pad_23;             /* off 0x23 */
    char field_24[0x10];     /* off 0x24 */
    Object field_34;         /* off 0x34 */
};

extern "C" int DAT_0082C020;
extern "C" int __cdecl sub_00443A00(int);

class Class_0062E910 {
  public:
    void sub_0062E910();
    void sub_0062D8E0();
    char m_pad00[0x20];
    unsigned short m_Field20; // +0x20
    char m_pad22[0xE];
    int m_Field30; // +0x30
    char m_pad34[0x5C];
    int m_Field90; // +0x90
    char m_pad94[0xC];
    int m_FieldA0; // +0xA0
    char m_padA4[0x30];
    int m_FieldD4; // +0xD4
};

void Class_0062E910::sub_0062E910() {
    if (sub_00443A00(m_Field90)) {
        if (!((Unk_00443A00 *)sub_00443A00(m_Field90))->field_22) {
            unsigned short value = m_Field20;
            ((Unk_00443A00 *)sub_00443A00(m_Field90))->field_20 = value;
            ((Object *)sub_00443A00(m_Field90))->vfunc_10();
        }
    }
    if (sub_00443A00(m_Field90)) {
        if (sub_00443A00(m_FieldA0) && !((Unk_00443A00 *)sub_00443A00(m_FieldA0))->field_22) {
            int ptr = sub_00443A00(m_Field90);
            ((Unk_00443A00 *)ptr)->field_34.sub_004CCFA0((int)((Unk_00443A00 *)sub_00443A00(m_FieldA0))->field_24);
        }
    }
    if (m_FieldD4) {
        int value = m_Field30;
        if (((Object *)DAT_0082C020)->sub_00602420(1, value)) {
            ((Object *)DAT_0082C020)->sub_00708110(m_FieldD4);
        }
    }
    sub_0062D8E0();
}

