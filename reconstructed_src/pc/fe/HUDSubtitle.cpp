// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDSubtitle.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDSubtitle::vfunc_29 (0x005D6DB0, 39 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D6DB0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D6DB0.cpp --va 0x005D6DB0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@HUDSubtitle@@|vfunc_29@HUDSubtitle@' --size 39

// Same machine code as HUDSubtitle::vfunc_29 (0x00190FA0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDSubtitle::vfunc_29 (0x005D6DB0, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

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
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(int);
};

extern "C" char DAT_007566E4[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_005A3870(void);

class HUDSubtitle {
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
    char m_pad04[0x64];
    int m_Field68; // +0x68
};

void HUDSubtitle::vfunc_29() {
    int value;

    sub_005A3870();
    value = sub_00438F20((int)DAT_007566E4);
    m_Field68 = value;
    if (value) {
        ((Object *)value)->vfunc_17(0);
    }
}

// ============================================================================
// [VERIFIED] HUDSubtitle::vfunc_32 (0x005D6DE0, 464 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates four active interface groups, hiding them during a shared blocking state and closing the element when all groups finish.
// ============================================================================
// bin: pc
// va: 0x005D6DE0
// what: Updates four active interface groups, hiding them during a shared blocking state and closing the element when all groups finish.
// tool: claude-haiku
// how: read

struct VI {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(int); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(int, int);
};

// one 0xd0-sized entry; the object at Obj+0x64 is an array of four of these
struct Unk_005D6DE0 {
  char pad_00[0x8];            /* off 0x0 */
  VI* unk8;                    /* off 0x8 */
  char pad_0C[0xb8 - 0xc];     /* off 0xc */
  unsigned char field_b8;      /* off 0xb8 */
  unsigned char field_b9;      /* off 0xb9 */
  char pad_BA[0xd0 - 0xba];    /* off 0xba */
  void sub_005D6CA0(void* p);
};
typedef Unk_005D6DE0 Group;

struct Obj : VI {
  char pad[0x60 - 4];
  unsigned char flags60;
  Group* g64;
  VI* p68;
};

extern "C" int sub_0049A980(int);
extern "C" unsigned char DAT_00829e8c;
struct Glob { char pad[0x44]; int f44; };
extern "C" Glob* DAT_0080ac04;

struct Fn { void sub_005D6DE0(int arg); };

void Fn::sub_005D6DE0(int arg) {
  Obj* self = reinterpret_cast<Obj*>(this);
  if (self->flags60 & 8) {
    Group* g = self->g64;
    if (!g[0].field_b8 && !g[0].field_b9 && !g[1].field_b8 && !g[1].field_b9 &&
        !g[2].field_b8 && !g[2].field_b9 && !g[3].field_b8 && !g[3].field_b9) {
      self->v36(0, 1);
      return;
    }
    if (DAT_0080ac04->f44 != 0x20 && (unsigned)sub_0049A980(1) > 0) {
      if (self->p68) {
        DAT_00829e8c = 1;
        self->p68->v17(0);
      } else {
        DAT_00829e8c = 1;
      }
      Group* g0 = self->g64;
      if (g0->unk8) g0->unk8->v17(0);
      Group* g1 = &self->g64[1];
      if (g1->unk8) g1->unk8->v17(0);
      Group* g2 = &self->g64[2];
      if (g2->unk8) g2->unk8->v17(0);
      Group* g3 = &self->g64[3];
      if (g3->unk8) g3->unk8->v17(0);
    } else {
      if (DAT_00829e8c) {
        if (self->p68) self->p68->v17(1);
        Group* h0 = self->g64;
        if (h0->unk8) h0->unk8->v17(1);
        Group* h1 = &self->g64[1];
        if (h1->unk8) h1->unk8->v17(1);
        Group* h2 = &self->g64[2];
        if (h2->unk8) h2->unk8->v17(1);
        Group* h3 = &self->g64[3];
        if (h3->unk8) h3->unk8->v17(1);
      }
      void* p = (void*)(arg + 0x18);
      self->g64[0].sub_005D6CA0(p);
      self->g64[1].sub_005D6CA0(p);
      self->g64[2].sub_005D6CA0(p);
      self->g64[3].sub_005D6CA0(p);
      DAT_00829e8c = 0;
    }
  }
}

// ============================================================================
// [VERIFIED] HUDSubtitle::vfunc_00 (0x005D7740, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDSubtitle::vfunc_00 (0x005D7740, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082A0BC[];

class HUDSubtitle
{
public:
    virtual void* vfunc_00();
};

void* HUDSubtitle::vfunc_00()
{
    return DAT_0082A0BC;
}

// ============================================================================
// [VERIFIED] HUDSubtitle::vfunc_01 (0x005D7E80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDSubtitle::vfunc_01 (0x005D7E80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D7750(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDSubtitle
{
public:
    virtual void vfunc_00();
    virtual HUDSubtitle* vfunc_01(int a1);
};

HUDSubtitle* HUDSubtitle::vfunc_01(int a1)
{
    sub_005D7750();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

