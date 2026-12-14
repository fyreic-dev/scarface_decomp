// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SlotAssignNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SlotAssignNode::vfunc_04 (0x0048EDF0, 339 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Emits code for an expression with optional operands, a split identifier and a final type conversion.
// ============================================================================
// bin: pc
// va: 0x0048EDF0
// what: Emits code for an expression with optional operands, a split identifier and a final type conversion.
// how: read
// tool: claude-haiku
struct VfA {
  virtual void f0();
  virtual void f1();
  virtual void f2();
  virtual void f3();
  virtual int f4(int, int, int);
};

struct Obj {
  char pad[0x10];
  VfA* p10;
  VfA* p14;
  int p18;
  VfA* p1c;
};

extern "C" int DAT_007C1ECC;

extern "C" int __fastcall sub_0048EDF0(Obj* self, int dummy, int a1, int a2, int a3) {
  unsigned short* out = (unsigned short*)a1;
  int esi = self->p1c->f4(a1, a2, 3);
  out[(unsigned short)esi] = 77;
  esi++;
  if (self->p14) {
    esi = self->p14->f4(a1, esi, 3);
    out[(unsigned short)esi] = 77;
    esi++;
  }
  if (self->p10) {
    esi = self->p10->f4(a1, esi, 3);
    out[(unsigned short)esi] = 50;
  } else {
    out[(unsigned short)esi] = 51;
  }
  esi++;
  out[(unsigned short)esi] = 52;
  esi++;
  int r = ((int (__cdecl*)(int, int))DAT_007C1ECC)(self->p18, esi);
  out[(unsigned short)esi] = (unsigned short)((unsigned int)r >> 16);
  esi++;
  out[(unsigned short)esi] = (unsigned short)r;
  esi++;
  if (self->p14) {
    out[(unsigned short)esi] = 0x52;
    esi++;
    out[(unsigned short)esi] = 0x35;
    esi++;
  }
  out[(unsigned short)esi] = 0x52;
  esi++;
  out[(unsigned short)esi] = 0x3b;
  esi++;
  if (a3 == 3) return (unsigned short)esi;
  unsigned short ch;
  switch (a3) {
  case 0:
    ch = 62;
    break;
  case 1:
    ch = 60;
    break;
  case 2:
    ch = 61;
    break;
  default:
    ch = 89;
    break;
  }
  out[(unsigned short)esi] = ch;
  esi++;
  return (unsigned short)esi;
}

// ============================================================================
// [VERIFIED] SlotAssignNode::vfunc_03 (0x0048FE20, 122 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Computes output size from required and optional child sizes plus fixed overhead, optionally registering a formatted identifier.
// ============================================================================
// bin: pc
// va: 0x0048FE20
// what: Computes output size from required and optional child sizes plus fixed overhead, optionally registering a formatted identifier.
// tool: gpt-6.1-sol
// how: read

struct Field1C {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
    void sub_0048F890(int, int, int);
};

extern "C" Object DAT_00815068;
extern "C" int __cdecl sub_00498A00(int);

class Class_0048FE20 {
  public:
    int sub_0048FE20(int input);
    char m_pad00[0x10]; /* off 0x0 */
    Field1C *m_Field10; /* off 0x10 */
    Field1C *m_Field14; /* off 0x14 */
    int m_Field18;      /* off 0x18 */
    Field1C *m_Field1C; /* off 0x1C */
};

int Class_0048FE20::sub_0048FE20(int input) {
    int value, temp;

    value = 0;
    if (input != 3) {
        value = 1;
    }
    temp = m_Field18;
    if (m_Field18) {
        DAT_00815068.sub_0048F890(sub_00498A00(temp), 1, 0);
    }
    value += m_Field1C->vfunc_03(3);
    if (m_Field10) {
        value = value + m_Field10->vfunc_03(3) + 6;
    } else {
        value += 6;
    }
    if (m_Field14) {
        value = value + m_Field14->vfunc_03(3) + 3;
    }
    return value + 1;
}

