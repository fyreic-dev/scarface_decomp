// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_FleeWhenOutGunned.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_39 (0x0050F560, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0050F560.cpp --va 0x0050F560 --bin pc --match 'vfunc_39@AITask_FleeWhenOutGunned@@|vfunc_39@AITask_FleeWhenOutGunned@'
// bin: pc
// va: 0x0050F560
// unit: byte twin of xb 0x00106DD0 (AITask_FleeWhenOutGunned::vfunc_39): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AITask_FleeWhenOutGunned::vfunc_36 (Proto 0x000F0430), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeWhenOutGunned::vfunc_39 (Proto 0x00106DD0, 19 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_0050EFB0(int);

class AITask_FleeWhenOutGunned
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
    char m_pad04[0x13D];
    bool m_Field141; // +0x141
};

void AITask_FleeWhenOutGunned::vfunc_39()
{
    sub_0050EFB0(0);
    m_Field141 = false;
}

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_40 (0x0050FA70, 671 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a configured value when latched or when object, random and stored-reference checks pass, saving target data on a new positive result.
// ============================================================================
// bin: pc
// va: 0x0050FA70
// what: Returns a configured value when latched or when object, random and stored-reference checks pass, saving target data on a new positive result.
// tool: floor-recovery
// how: read

extern "C" float DAT_00763ffc;
extern "C" float DAT_007c8bd4;
extern "C" float DAT_008236a8;
extern "C" char DAT_0073f5e0;
int sub_004920B0(char*, int);
extern "C" struct Obj* sub_00443A00(int);
extern "C" float sub_004C10F0();

struct Obj;
struct Tmp { int a, b, c, d, e; void sub_004F7D90(Obj*); };

struct Obj {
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
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual bool v79();
  char pad4[0x78]; float weight;
  Obj* sub_004FB7D0();
  Obj* sub_00575CE0();
  Obj* sub_00575F10();
  int sub_0060D710();
  bool sub_005292E0(int);
  bool sub_004FF030(Obj*);
  int sub_0050C1F0();
  int sub_0050FA70();
  void sub_0050F910(void*, float, float);
};


int Obj::sub_0050FA70() {
  char* S = (char*)this;
  static int DAT_008237E8 = sub_004920B0(&DAT_0073f5e0, 0);
  register Obj* A = sub_00443A00(*(int*)(S + 0x20));
  Obj* B = sub_00443A00(*(int*)(S + 0x24));
  if (*(int*)((char*)A + 0xac) < 4) return 0;
  Obj* c = B->sub_004FB7D0();
  if (!c || *(int*)((char*)c + 0xac) == 0) return 0;
  if (S[0x141]) return DAT_008237E8;
  register Obj* ebp = A->sub_00575CE0();
  if (!ebp) {
    Obj* t = A->sub_00575F10();
    if (t && *(short*)((char*)t + 0x38) > 0) return 0;
  }
  Obj* edi = c->sub_00575CE0();
  if (edi == 0) return 0;
  if (edi->v79()) {
    if (edi->sub_0060D710() != 5) return 0;
  }
  if (ebp) {
    if (!ebp->v79()) return 0;
    if (ebp->sub_0060D710() == 5) return 0;
  }
  int result = 0;
  float x = 1.0f - B->weight;
  float t = (DAT_007c8bd4 - DAT_008236a8) * x + DAT_008236a8;
  bool bl = sub_004C10F0() < t;
  if (!S[0x140]) {
    S[0x140] = 1;
    if (bl) result = DAT_008237E8;
  }
  if (((Obj*)(S + 0x68))->sub_005292E0(0x7d0)) {
    register int e = *(int*)((char*)c + 0x10);
    if (((Obj*)(S + 0x70))->sub_0050C1F0() == e && bl) {
      result = DAT_008237E8;
      S[0x142] = 1;
    }
    *(int*)(S + 0xc0) = 1;
  }
  if (((Obj*)(S + 0xd4))->sub_005292E0(0x7d0)) {
    Obj* p = sub_00443A00(((Obj*)(S + 0xdc))->sub_0050C1F0());
    if (p && *(int*)((char*)p + 0x184) == *(int*)((char*)c + 0x10)) {
      if (!B->sub_004FF030(p) && (int)bl) result = DAT_008237E8;
    }
    *(int*)(S + 0x12c) = 1;
  }
  if (!S[0x141] && result > 0) {
    Tmp t2;
    t2.sub_004F7D90(c);
    ((Obj*)S)->sub_0050F910(&t2, 1.0f, 10000.0f);
  }
  return result;
}

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_37 (0x0050FD10, 109 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0050FD10
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0050FD10.cpp --va 0x0050FD10 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@AITask_FleeWhenOutGunned@@|vfunc_37@AITask_FleeWhenOutGunned@' --size 109

// unit: same source as xb 0x001074B0 (AITask_FleeWhenOutGunned::vfunc_37): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Object {
    bool sub_004444E0(int);
    void sub_00501300();
    void sub_00577040(int, int);
};

extern "C" char DAT_0073A370[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_00492520(int, int, int);
extern "C" void __stdcall sub_0050EFB0(int);

class AITask_FleeWhenOutGunned {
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
    int sub_0050D6C0();
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    char m_pad24[0x11D];
    bool m_Field141; // +0x141
    bool m_Field142; // +0x142
};

void AITask_FleeWhenOutGunned::vfunc_37() {
    Object *ptr;

    sub_0050EFB0(1);
    ptr = (Object *)sub_00443A00(m_Field20);
    if (!m_Field141 && ptr->sub_004444E0(34)) {
        sub_00492520((int)this, 1, (int)DAT_0073A370);
    }
    m_Field141 = true;
    ptr->sub_00577040(6, 0);
    if (m_Field142) {
        ((Object *)sub_0050D6C0())->sub_00501300();
    }
}

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_00 (0x0050FEF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeWhenOutGunned::vfunc_00 (0x0050FEF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008245B0[];

class AITask_FleeWhenOutGunned
{
public:
    virtual void* vfunc_00();
};

void* AITask_FleeWhenOutGunned::vfunc_00()
{
    return DAT_008245B0;
}

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_01 (0x005100D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeWhenOutGunned::vfunc_01 (0x005100D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005100F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_FleeWhenOutGunned
{
public:
    virtual void vfunc_00();
    virtual AITask_FleeWhenOutGunned* vfunc_01(int a1);
};

AITask_FleeWhenOutGunned* AITask_FleeWhenOutGunned::vfunc_01(int a1)
{
    sub_005100F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

