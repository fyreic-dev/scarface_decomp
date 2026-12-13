// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/WheelController.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WheelController::vfunc_04 (0x004E2200, 220 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores a gated input and derives a flag from the linked object's motion and state.
// ============================================================================
// bin: pc
// va: 0x004E2200
// what: Stores a gated input and derives a flag from the linked object's motion and state.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_004E2200.cpp --va 0x004E2200 --bin pc --match sub_004E2200@Self
extern "C" float DAT_00730c8c;
extern "C" float DAT_0072f994;
extern "C" float DAT_0073cb7c;
extern "C" float DAT_0073cb34;

struct Other {
  bool sub_004D2190(int);
  char p0[0x48];
  float f48;
  char p1[0x1ac - 0x4c];
  float d1ac;
  float d1b0;
  char p2[0x1d0 - 0x1b4];
  float d1d0;
};

static float absbits(float u) {
  *(unsigned int*)&u &= 0x7fffffff;
  return u;
}

struct Self {
  int p0;
  Other* other;
  unsigned long p8;
  const char* name;
  char p10[0x10];
  float f20;
  unsigned int d24;
  char p28[0x8a - 0x28];
  unsigned char low:5;
  unsigned char flag:1;
  unsigned char high:2;
  unsigned char b8b;

  void sub_004E2200(float a1, unsigned int a2, bool a3);
};

void Self::sub_004E2200(float a1, unsigned int a2, bool a3) {
  Other* o = other;
  float v;
  if (!(o->f48 >= DAT_00730c8c) || (b8b & 2))
    v = DAT_0072f994;
  else
    v = a1;
  f20 = v;
  d24 = a2;
  bool bl = ((name && *name) || (absbits(o->d1d0) < DAT_0073cb7c && absbits(o->d1b0) > DAT_0073cb34)) && absbits(o->d1ac) >= DAT_00730c8c;
  bool r = !o->sub_004D2190(0) || (a3 && !bl);
  flag=r;
}

