// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageStatsItem.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageStats::PauseMenuPageStatsItem::vfunc_05 (0x005E5FB0, 384 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads named properties, passes a name check to the node and a linked object, and updates linked coordinates and text.
// ============================================================================
// bin: pc
// va: 0x005E5FB0
// what: Reads named properties, passes a name check to the node and a linked object, and updates linked coordinates and text.
// tool: gpt-6.2-sol
// how: read

struct Obj {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
  virtual void v15(); virtual void v16();
  virtual void s17(int);
  virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
  virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
  virtual void s33(int, int);
  virtual void s34(int*, int*);
  virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
  virtual void s39(const char*, int, int);
};
struct Node {
  char pad0[8];
  const char* name;
  void sub_005C4510(int);
};
struct Rec {
  char pad0[0x34];
  Obj* f34;
  Obj* f38;
  void sub_005E5FB0(Node* arg);
};
extern "C" const char* sub_00491A70(const char*, const char*);
extern "C" bool IsNonEmptyNonExcludedName(const char*);
extern "C" int (__cdecl* DAT_0072f1f0)(const char*);
extern "C" void sub_006DE9B0(char*, const char*, int);
extern "C" int sub_00437A40(int, char*, char*);
extern "C" char DAT_0075983c[];
extern "C" char DAT_00759814[];
extern "C" char DAT_007597f0[];
extern "C" char DAT_007597cc[];
extern "C" char DAT_007597a8[];
extern "C" char DAT_00759784[];
extern "C" char DAT_007597a0[];
extern "C" int strcmp(const char*, const char*);

void Rec::sub_005E5FB0(Node* arg) {
  const char* ebx = arg->name;
  union { unsigned char b; int d; } u;
  u.b = IsNonEmptyNonExcludedName(sub_00491A70(DAT_0075983c, ebx));
  int edi = u.d;
  arg->sub_005C4510(edi);
  int idx = DAT_0072f1f0(sub_00491A70(DAT_00759814, ebx));
  if (f34) {
    int x = 0, y = 0;
    f34->s34(&x, &y);
    f34->s33(idx * 20 + 0xd2, y);
    f34->s39(sub_00491A70(DAT_007597f0, ebx), 0, 0);
  }
  if (f38) {
    char bufA[20], bufB[20];
    sub_006DE9B0(bufA, sub_00491A70(DAT_007597cc, ebx), 20);
    sub_006DE9B0(bufB, sub_00491A70(DAT_007597a8, ebx), 20);
    f38->s17(edi);
    if (u.b) {
      if (strcmp("time", bufA) == 0) {
        f38->s39(sub_00491A70(DAT_00759784, ebx), 0, 1);
      } else {
        f38->s39(reinterpret_cast<const char*>(sub_00437A40(DAT_0072f1f0(sub_00491A70(DAT_00759784, ebx)), bufA, bufB)), 0, 1);
      }
    }
  }
}

