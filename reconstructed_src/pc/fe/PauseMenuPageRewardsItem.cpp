// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageRewardsItem.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::PauseMenuPageRewardsItem::vfunc_05 (0x005E5070, 183 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Selects a message based on the current entry and shows its label.
// ============================================================================
// bin: pc
// va: 0x005E5070
// what: Selects a message based on the current entry and shows its label.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py x --match Mgr::Thing
struct Ent { char pad[8]; int f8; };

class Obj {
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
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39(const char*,int,int);
};

extern "C" const char* __cdecl sub_00491A70(const char* a, int b);
extern "C" bool __cdecl IsNonEmptyNonExcludedName(const char* s);
extern "C" char DAT_007592f8;
extern "C" char DAT_00759238;
extern "C" char DAT_007592dc;
extern "C" char DAT_007592D0, DAT_007592C4, DAT_007592B4;

class Mgr {
public:
  int pad[13];
  Obj* f34;
  Obj* f38;
  void Thing(Ent* e);
};

void Mgr::Thing(Ent* e) {
  int edi = e->f8;
  if (f34) {
    f34->v39(sub_00491A70(&DAT_007592f8, edi),0,0);
  }
  if (f38) {
    if (IsNonEmptyNonExcludedName((const char*)sub_00491A70(&DAT_00759238, e->f8))) {
      const char* s=IsNonEmptyNonExcludedName(sub_00491A70(&DAT_007592dc,edi))?&DAT_007592D0:&DAT_007592C4;
      f38->v39(s,0,0);
    } else {
      f38->v39(&DAT_007592B4,0,0);
    }
    f38->v17(1);
  }
}

