// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISSequenceCueAction.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISSequenceCueAction::vfunc_07 (0x0058FEC0, 249 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds a transform from the linked object's position and heading, applies its settings to the global object, and clears a flag.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0058FEC0.cpp --va 0x0058FEC0 --bin pc --match sub_0058FEC0@Owner
// bin: pc
// what: Builds a transform from the linked object's position and heading, applies its settings to the global object, and clears a flag.
// va: 0x0058FEC0
// tool: gpt-6.1-sol + OpenAI Codex GPT-6 (verified call targets)
// how: read

namespace choreo { void sub_004BEC90(float angle, float* v); }
namespace math {
  struct Vec3 { float x, y, z; Vec3(){} Vec3(const Vec3&o){*this=o;} };
  struct Matrix {
    float m[16];
    void sub_006608C0();
    void sub_00660C90(const Vec3* v);
    void sub_00660D10(float* v, float* w);
  };
}
struct ObjIface {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
  virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
  virtual float v23();
 char padding[24]; math::Vec3 position;float angle;
 math::Vec3 getPosition()const{return position;}
};
struct Gfx {
  void sub_0043E030(void* p);
  void sub_0043E0B0(float f);
  void sub_0043E060();
};
struct SubObj { void sub_00668370(void* p); };
extern float DAT_0072f3c8;
extern Gfx* DAT_0080ecf4;

struct Owner {
  int a;
  int b;
  ObjIface* obj;
  int flag;
  bool sub_0058FEC0(int);
};

bool Owner::sub_0058FEC0(int) {
  double angle=*(float*)((char*)obj + 0x28);
  float V[3];
  V[0] = 0.0f; V[1] = 0.0f; V[2] = 1.0f;
  choreo::sub_004BEC90(angle * DAT_0072f3c8, V);
  math::Matrix M;
  M.sub_006608C0();
  {
    float W[3];
    W[0] = 0.0f; W[1] = 1.0f; W[2] = 0.0f;
    M.sub_00660D10(V, W);
  }
  {
    math::Vec3 T = obj->getPosition();
    M.sub_00660C90(&T);
  }
  Gfx* g = DAT_0080ecf4;
  g->sub_0043E030(&M);
  g->sub_0043E0B0(obj->v23());
  ((SubObj*)((char*)g + 0x210))->sub_00668370((char*)obj + 0x18);
  ((SubObj*)((char*)g + 0x214))->sub_00668370((char*)obj + 0x14);
  g->sub_0043E060();
  flag = 0;
  return true;
}

// ============================================================================
// [VERIFIED] NISSequenceCueAction::vfunc_03 (0x005918E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISSequenceCueAction::vfunc_03 (0x005918E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0058FE60(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISSequenceCueAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISSequenceCueAction* vfunc_03(int a1);
};

NISSequenceCueAction* NISSequenceCueAction::vfunc_03(int a1)
{
    sub_0058FE60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NISSequenceCueAction::vfunc_12 (0x005932D0, 111 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably steps a small state machine that waits for a check, runs a follow-up, and reports whether it is still running.
// ============================================================================
// bin: pc
// va: 0x005932D0
// what: Probably steps a small state machine that waits for a check, runs a follow-up, and reports whether it is still running.
// tool: claude-haiku
struct Unk_005932D0 {
    char pad_00[0xc]; /* off 0x0 */
    int unk0C;        /* off 0xc */
};

struct Unk_005932D0_2 {
    unsigned char sub_0043E090();
};

struct Unk_005932D0_4 {
    unsigned char sub_005688B0();
};

struct Unk_005932D0_3 {
    Unk_005932D0_4 *sub_00655AA0();
};

extern "C" Unk_005932D0_2 *DAT_0080ECF4;
extern "C" Unk_005932D0_3 *DAT_008251A8;
extern "C" void sub_00592930(int arg0);
extern "C" unsigned char sub_004B4B70();

extern "C" unsigned char __fastcall sub_005932D0(unsigned char *self, int unused, int arg) {
    Unk_005932D0 *obj = (Unk_005932D0 *)self;
    Unk_005932D0_2 *ptr = DAT_0080ECF4;
    if (obj->unk0C == 0) {
        if (!ptr->sub_0043E090()) {
            obj->unk0C = 1;
        }
    }
    int value = obj->unk0C;
    if (value == 1) {
        Unk_005932D0_4 *ptr2 = DAT_008251A8->sub_00655AA0();
        if (ptr2->sub_005688B0()) {
            sub_00592930(0);
        }
        obj->unk0C = 2;
        return 1;
    }
    if (value == 2) {
        if (sub_004B4B70()) {
            obj->unk0C = 3;
            return 0;
        }
    }
    return 1;
}

