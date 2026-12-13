// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SlotAssignNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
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

