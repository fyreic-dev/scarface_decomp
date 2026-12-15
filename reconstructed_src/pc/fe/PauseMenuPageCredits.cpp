// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageCredits.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageCredits::vfunc_00 (0x005E2B70, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageCredits::vfunc_00 (0x005E2B70, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082ABA4[];

class PauseMenuPageCredits
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageCredits::vfunc_00()
{
    return DAT_0082ABA4;
}

// ============================================================================
// [VERIFIED] PauseMenuPageCredits::vfunc_59 (0x005E2B80, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably updates the linked object's value to the sum of two fields and calls its method.
// ============================================================================
// bin: pc
// va: 0x005E2B80
// what: Probably updates the linked object's value to the sum of two fields and calls its method.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// Same machine code as sub_001CC0A0 (0x001CC0A0), which was matched first;
// its addresses and names were swapped for this function's.

struct Unk_005E2B80 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

struct Unk_005E2B80_2 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
    void sub_005C4D90(int arg0);
};

struct Unk_005E2B80_3 {
    char pad_00[0x28]; /* off 0x0 */
    int unk28;         /* off 0x28 */
    char pad_2C[0xC];  /* off 0x2C */
    int unk38;         /* off 0x38 */
};

class Class_005E2B80 {
  public:
    void sub_005E2B80();
    char m_pad00[0x68];        /* off 0x0 */
    Unk_005E2B80_3 *m_Field68; /* off 0x68 */
    Unk_005E2B80_2 *m_Field6C; /* off 0x6C */
    char m_pad70[0x38];        /* off 0x70 */
    Unk_005E2B80 m_FieldA8;    /* off 0xA8 */
};

void Class_005E2B80::sub_005E2B80() {
    Unk_005E2B80 *obj = &m_FieldA8;
    obj->vfunc_02();
    Unk_005E2B80_2 *ptr = m_Field6C;
    if (m_Field6C != 0) {
        ptr->unk14 = m_Field68->unk38;
        m_Field6C->sub_005C4D90(m_Field68->unk38 + m_Field68->unk28);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageCredits::vfunc_60 (0x005E2BC0, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies a value from one block into another, then passes a summed value to a linked object.
// ============================================================================
// bin: pc
// va: 0x005E2BC0
// what: Copies a value from one block into another, then passes a summed value to a linked object.
// tool: claude-haiku
class sub_005E2BC0_V {
public:
    virtual void f0() throw(...);
    virtual void f1() throw(...);
    virtual void f2() throw(...);
    virtual void f3() throw(...);
};

struct sub_005E2BC0_Q {
    char pad[0x28];
    int m28;
    char pad2[0x38 - 0x2c];
    int m38;
};

class sub_005E2BC0_P {
public:
    char pad[0x14];
    int m14;
    void sub_005C4D90(int a) throw(...);
};

class sub_005E2BC0_Obj {
public:
    char pad[0x68];
    sub_005E2BC0_Q* m68;
    sub_005E2BC0_P* m6c;
    char pad2[0xa8 - 0x70];
    sub_005E2BC0_V sub_a8;
    void sub_005E2BC0() throw(...);
};

void sub_005E2BC0_Obj::sub_005E2BC0() throw(...) {
    sub_a8.f3();
    sub_005E2BC0_P* p = m6c;
    if (p != 0) {
        sub_005E2BC0_Q* q = m68;
        p->m14 = q->m38;
        sub_005E2BC0_Q* r = m68;
        int v = r->m38 + r->m28;
        m6c->sub_005C4D90(v);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageCredits::vfunc_01 (0x005E2C00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageCredits::vfunc_01 (0x005E2C00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E2C20(void);
extern "C" void __cdecl sub_0043CE70(int);

class PauseMenuPageCredits
{
public:
    virtual void vfunc_00();
    virtual PauseMenuPageCredits* vfunc_01(int a1);
};

PauseMenuPageCredits* PauseMenuPageCredits::vfunc_01(int a1)
{
    sub_005E2C20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PauseMenuPageCredits::vfunc_44 (0x005E2C70, 310 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Activates a pause page, registers eleven numbered text widgets, configures timed selection, and creates a linked resource request.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E2C70.cpp --va 0x005E2C70 --bin pc --match sub_005E2C70@PauseMenuPage
// bin: pc
// what: Activates a pause page, registers eleven numbered text widgets, configures timed selection, and creates a linked resource request.
// va: 0x005E2C70
// tool: gpt-6.1-sol
// how: read

struct Vt40 {
  virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
  virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
  virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
  virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
  virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
  virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
  virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
  virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
  virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
  virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
  virtual void v39(int a, int b, int c) = 0;
};

struct Blob {
  void sub_005A2C10(int a);
  void sub_005A2C20(int a, int b, int c, int d, float e, int f);
  void sub_005A2D20(Vt40* o);
};

struct Ob {
  char pad0[0x24];
  int f24;
};

struct L {
  unsigned char b;
  int v;
};

struct PauseMenuPage {
  char pad0[0x7c];
  Vt40* slots[11];
  char pad1[0x100 - 0xa8];
  Ob* f100;
  bool ActivateElement(int a);
  bool sub_005E2C70(int a);
};

extern "C" char DAT_007393e4;
extern "C" char DAT_007582bc;
extern "C" char DAT_007582b0;
extern "C" char DAT_00758298;
extern "C" char DAT_00758290;
extern "C" void __cdecl sub_0043CC30(int s);
extern "C" Vt40* __cdecl sub_00438F20(int a);
extern "C" int __cdecl sub_004C0D70(int a, int b);
extern "C" int (__cdecl* DAT_0072f1f0)(int);
extern "C" Ob* __cdecl sub_0049C3D0(L* l);
extern "C" Ob* __cdecl sub_0049C480(int s);
extern "C" void __cdecl sub_0049CD30(Ob* o, int* x, int a, int b);
struct Con { static int evaluate(int, int, int, int, int); };
struct Tmp { int key[2];void sub_0043FEE0(int s);Tmp(int s){sub_0043FEE0(s);} };
inline void apply(Ob* o,const Tmp& t){sub_0049CD30(o,(int*)&t,0,0);}

bool PauseMenuPage::sub_005E2C70(int a) {
  PauseMenuPage* self = this;
  if (ActivateElement(a)) {
    return true;
  }
  sub_0043CC30((int)&DAT_007393e4);
  Blob* b = (Blob*)((char*)self + 0xa8);
  b->sub_005A2C10(0x14);
  int i = 1;
  Vt40** p = self->slots;
  for (int n = 11; n > 0; n--) {
    *p = sub_00438F20(sub_004C0D70((int)&DAT_007582bc, i));
    (*p)->v39(sub_004C0D70((int)&DAT_007582b0, i), 0, 1);
    b->sub_005A2D20(*p);
    p++;
    i++;
  }
  int r = Con::evaluate((int)&DAT_00758298, 0, 0, 0, -1);
  int q = DAT_0072f1f0(r);
  b->sub_005A2C20(0xa, q, 0x14, 1, 5000.0f, 1);
  L l;
  l.v = 2;
  l.b = 0;
  self->f100 = sub_0049C3D0(&l);
  Ob* r2 = sub_0049C480((int)&DAT_00758290);
  if (r2) {
    r2->f24 = 0x101;
  }
  apply(self->f100,Tmp((int)&DAT_00758290));
  return false;
}

// ============================================================================
// [VERIFIED] PauseMenuPageCredits::vfunc_45 (0x005E2DB0, 187 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: PauseMenuPageCredits::DeactivateElement: unless the PauseMenuPage base handles it, clears the credits state, resets the member at +0xA8, deletes the object at +
// ============================================================================
// bin: pc
// va: 0x005E2DB0
// what: PauseMenuPageCredits::DeactivateElement: unless the PauseMenuPage base handles it, clears the credits state, resets the member at +0xA8, deletes the object at +0x6C, releases the handle at +0x100 and runs the console command that leaves the page.
// tool: Claude Opus 5.5 (compiler study cs3: the kept bool)

struct FieldA8
{
    void sub_005A2C70();
};

class Class_005E1BB0
{
public:
    ~Class_005E1BB0() { sub_005E1BB0(); }
    void sub_005E1BB0();
};

struct Credits
{
    void Clear()
    {
        for (int i = 0; i < 11; i++)
            m_Values[i] = 0.0f;
    }
    float m_Values[11];
};

extern "C" void __cdecl sub_00491A70(const char* format, ...);
extern "C" void __cdecl sub_0049AEC0(int);

class PauseMenuPage
{
public:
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
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool DeactivateElement(int a1);
    int sub_00673C00();
};

class PauseMenuPageCredits : public PauseMenuPage
{
public:
    virtual bool DeactivateElement(int a1);
    char m_pad04[0x68];
    Class_005E1BB0* m_Field6C; // +0x6C
    char m_pad70[0xC];
    Credits m_Field7C; // +0x7C
    FieldA8 m_FieldA8; // +0xA8
    char m_padA9[0x57];
    int m_Field100; // +0x100
};

bool PauseMenuPageCredits::DeactivateElement(int a1)
{
    if (PauseMenuPage::DeactivateElement(a1)) {
        return true;
    }
    m_Field7C.Clear();
    m_FieldA8.sub_005A2C70();
    if (m_Field6C) {
        delete m_Field6C;
        m_Field6C = 0;
    }
    if (m_Field100) {
        sub_0049AEC0(m_Field100);
        m_Field100 = 0;
    }
    sub_00491A70("PauseMenuSetCurrentPage( false, %s );", sub_00673C00());
    return false;
}

// ============================================================================
// [VERIFIED] PauseMenuPageCredits::vfunc_54 (0x005E2E70, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, forwards the update to two operations and sends a named request if the linked object's low state bits differ from one.
// ============================================================================
// bin: pc
// va: 0x005E2E70
// what: When enabled, forwards the update to two operations and sends a named request if the linked object's low state bits differ from one.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E2E70.cpp --va 0x005E2E70 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_005E2E70

// unit: same source as xb 0x001CC480 (sub_001CC480): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct FieldA8 {
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

struct Object {
    int sub_004182B0(int);
};

extern "C" char DAT_00758290[];
extern "C" void __cdecl sub_0049AF50(int, int, int);
extern "C" bool __cdecl sub_0049AF90(int);
extern "C" void __stdcall sub_005E1C10(int);

class Class_005E2E70 {
  public:
    void sub_005E2E70(int arg0);
    char m_pad00[0x60];      /* off 0x0 */
    unsigned char m_Field60; /* off 0x60 */
    char m_pad61[0x47];      /* off 0x61 */
    FieldA8 m_FieldA8;       /* off 0xA8 */
    char m_padAC[0x54];      /* off 0xAC */
    int m_Field100;          /* off 0x100 */
};

void Class_005E2E70::sub_005E2E70(int arg0) {
    int scratch;

    if (m_Field60 & 1) {
        sub_005E1C10(arg0);
        m_FieldA8.vfunc_01(arg0);
        if (!sub_0049AF90(m_Field100)) {
            sub_0049AF50(m_Field100, ((Object *)(int)(&scratch))->sub_004182B0((int)DAT_00758290), 1);
        }
    }
}

