// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/LaunderCashHUD.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LaunderCashHUD::vfunc_00 (0x005A4800, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// LaunderCashHUD::vfunc_00 (0x005A4800, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00828034[];

class LaunderCashHUD
{
public:
    virtual void* vfunc_00();
};

void* LaunderCashHUD::vfunc_00()
{
    return DAT_00828034;
}

// ============================================================================
// [VERIFIED] LaunderCashHUD::vfunc_29 (0x005A4820, 174 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Loads the HUD's resource handles and configures its sub-objects during setup.
// ============================================================================
// bin: pc
// va: 0x005A4820
// what: Loads the HUD's resource handles and configures its sub-objects during setup.
// tool: claude-haiku
extern "C" char DAT_0074DFF0[];
extern "C" char DAT_0074DFE0[];
extern "C" char DAT_0074DFD4[];
extern "C" char DAT_0074DFC0[];
extern "C" char DAT_0074DFB0[];
extern "C" char DAT_0074DFA0[];
extern "C" char DAT_0074DF94[];
extern "C" char DAT_0074DF88[];
extern "C" char DAT_00733A08[];
extern "C" char DAT_00733A04[];
extern "C" int DAT_007D4078;
extern "C" void* sub_00438F20(void*);
extern "C" void sub_0043CC30(int);

class Class_005A4820
{
public:
    void sub_005A3870() throw(...);
    void sub_005A4820() throw(...);
};

void Class_005A4820::sub_005A4820() throw(...)
{
    char* p = (char*)this;
    sub_005A3870();
    *(void**)(p + 0x68) = sub_00438F20(DAT_0074DFF0);
    *(void**)(p + 0x6c) = sub_00438F20(DAT_0074DFE0);
    sub_0043CC30(DAT_007D4078);
    *(void**)(p + 0x80) = sub_00438F20(DAT_0074DFD4);
    *(void**)(p + 0x74) = sub_00438F20(DAT_0074DFC0);
    *(void**)(p + 0x78) = sub_00438F20(DAT_0074DFB0);
    *(void**)(p + 0x7c) = sub_00438F20(DAT_0074DFA0);
    void* j = sub_00438F20(DAT_0074DF94);
    if (j) {
        ((void (__fastcall*)(void*, void*, int, int, int))(*(void***)j)[39])(j, *(void***)j, (int)DAT_00733A08, 0, 1);
    }
    void* k = sub_00438F20(DAT_0074DF88);
    if (k) {
        ((void (__fastcall*)(void*, void*, int, int, int))(*(void***)k)[39])(k, *(void***)k, (int)DAT_00733A04, 0, 1);
    }
}

// ============================================================================
// [VERIFIED] LaunderCashHUD::vfunc_00 (0x005A48D0, 158 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably handles one message code by storing a value and toggling a related HUD element.
// ============================================================================
// bin: pc
// va: 0x005A48D0
// what: Probably handles one message code by storing a value and toggling a related HUD element.
// tool: claude-haiku
struct Vt_005A48D0 {
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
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
  virtual void v36(int a, int b);
};

struct Obj_005A48D0 {
  unsigned char pad00[0x60];
  unsigned char m60;
};

struct Ptr_005A48D0 {
  void sub_005D7DB0(int a);
  void sub_005D8470(int a, int b);
};

struct Glob_005A48D0 {
  int sub_00575CE0();
};

struct Tex_005A48D0 {
  Obj_005A48D0* sub_005A52B0(int a);
};

struct Arg_005A48D0 {
  char pad00[8];
  float m08;
};

extern int DAT_00825a78;
extern int DAT_00829e88;
extern int DAT_00827508;
extern float DAT_0072f994;
extern char DAT_0074e004;

class Cls_005A48D0 {
public:
  char pad000[0x24];
  float m_24;
  void sub_005A48D0(int arg1, Arg_005A48D0* arg2);
};

void Cls_005A48D0::sub_005A48D0(int arg1, Arg_005A48D0* arg2) {
  if (arg1 != 0xdd || DAT_00825a78 == 0) {
    return;
  }
  if (((Glob_005A48D0*)DAT_00825a78)->sub_00575CE0() != 0) {
    Ptr_005A48D0* e = (Ptr_005A48D0*)DAT_00829e88;
    if (e != 0) {
      e->sub_005D7DB0(1);
      e->sub_005D8470(1, (int)&DAT_0074e004);
    }
    return;
  }
  m_24 = arg2->m08;
  if (m_24 < DAT_0072f994) {
    Tex_005A48D0* t = (Tex_005A48D0*)DAT_00827508;
    Obj_005A48D0* o = t->sub_005A52B0(0xb);
    if (o != 0) {
      if (o->m60 & 8) {
        ((Vt_005A48D0*)o)->v36(0, 1);
      }
    }
  }
  ((Vt_005A48D0*)((char*)this - 0x64))->v36(1, 1);
}

// ============================================================================
// [VERIFIED] LaunderCashHUD::vfunc_54 (0x005A4970, 1054 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the cash-laundering screen in steps: takes the dirty cash, works out the fee (a percentage, rounded up), shows the three amounts, hands over the rest.
// ============================================================================
// bin: pc
// va: 0x005A4970
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A4970.cpp --va 0x005A4970 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_54@LaunderCashHUD@@|vfunc_54@LaunderCashHUD@' --size 1054

// origin-what: Runs the cash-laundering screen in steps: takes the dirty cash, works out the fee (a percentage, rounded up), shows the three amounts, hands over the rest.
// origin-tool: Claude Opus 5.5

// LaunderCashHUD::vfunc_54 (PC 0x005A4970, 1054 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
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
    virtual void vfunc_39(int, int);
    int sub_00430580(int, int);
    void sub_004310C0(int, int, int);
    bool sub_004F0F80();
    bool sub_004F0FF0();
    void sub_004F1370(int, int);
    int sub_005A52B0(int);
    void sub_005DACC0(int);
};

extern "C" char DAT_0072FC64[];
extern "C" char DAT_007398E4[];
extern "C" char DAT_0073E32C[];
extern "C" char DAT_0074C928[];
extern "C" char DAT_0074E01C[];
extern "C" char DAT_0074E030[];
extern "C" char DAT_0074E044[];
extern "C" char DAT_0074E058[];
extern "C" char DAT_0074E078[];
#define _DLL
extern "C" __declspec(dllimport) double __cdecl ceil(double);
extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char*, const char*);
extern "C" char DAT_0074E07C[];
extern "C" char DAT_0074E098[];
extern "C" float DAT_00763FFC;
extern "C" float DAT_00768A68;
extern "C" int DAT_00827508;
extern "C" int DAT_0082A2A8;
extern "C" int __cdecl sub_00430570(void);
extern "C" void __cdecl sub_004315C0(int);
extern "C" void __cdecl sub_004315E0(int);
extern "C" int __cdecl sub_00437A40(int, int, int);
extern "C" int __cdecl sub_00438F20(int);
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);
extern "C" unsigned char __cdecl sub_004C05C0(int);
extern "C" int __cdecl sub_004C0D70(int, ...);
extern "C" int __cdecl sub_004F1010(void);
extern "C" int __cdecl sub_005D9BA0(void);

struct HudPart
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
    virtual void vfunc_02();
    virtual void vfunc_03(int);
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
    virtual void vfunc_39(int, int, int);
    void sub_005A6BF0(int);
};

class LaunderCashHUD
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
    virtual void vfunc_36(int, int);
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54(int a1);
    void sub_005A3D90(int, int);
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x7];
    HudPart* m_Field68; // +0x68
    HudPart* m_Field6C; // +0x6C
    HudPart* m_Field70; // +0x70
    HudPart* m_Field74; // +0x74
    HudPart* m_Field78; // +0x78
    HudPart* m_Field7C; // +0x7C
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    float m_Field88; // +0x88
    unsigned char m_Field8C; // +0x8C
    char m_pad8D[0x3];
    float m_Field90; // +0x90
    int m_Field94; // +0x94
};

struct Unk_005A4970_2
{
    char pad_00[0x60];        /* off 0x0 */
    unsigned char field_60;   /* off 0x60 */
};

struct Unk_005A4970_3
{
    char pad_00[0x71];        /* off 0x0 */
    unsigned char field_71;   /* off 0x71 */
};

struct Unk_005A4970_4
{
    char pad_00[0x32];        /* off 0x0 */
    unsigned char field_32;   /* off 0x32 */
};

struct Unk_005A4970_5
{
    char pad_00[0x60];        /* off 0x0 */
    unsigned char field_60;   /* off 0x60 */
};

struct Unk_005A4970_6
{
    char pad_00[0x8];         /* off 0x0 */
    float field_08;           /* off 0x8 */
};

void LaunderCashHUD::vfunc_54(int a1)
{
    if (!(m_Field60 & 1))
        return;
    Unk_005A4970_2* player = (Unk_005A4970_2*)DAT_0082A2A8;
    int screen = ((Object*)DAT_00827508)->sub_005A52B0(79);
    if (player && (player->field_60 & 8))
        return;
    if (screen && ((Unk_005A4970_3*)screen)->field_71)
        return;
    if (m_Field70)
        ((Object*)m_Field70)->vfunc_01(a1);
    m_Field90 += ((Unk_005A4970_6*)a1)->field_08;
    float elapsed = m_Field90 * DAT_00768A68;
    int manager = sub_00430570();
    int state = m_Field94;
    if (state == 0) {
        int total = ((Object*)manager)->sub_00430580(14, state);
        int fee = (int)ceil(total * (m_Field88 * 0.01f));
        m_Field84 = total - fee;
        ((HudPart*)m_Field80)->vfunc_39(sub_004C0D70((int)DAT_0074E098, (double)m_Field88), 0, 0);
        m_Field74->vfunc_39(sub_00437A40(total, (int)DAT_0074C928, (int)DAT_0072FC64), 0, 1);
        m_Field78->vfunc_39(sub_00437A40(fee, (int)DAT_0074C928, (int)DAT_0072FC64), 0, 1);
        m_Field7C->vfunc_39(sub_00437A40(m_Field84, (int)DAT_0074C928, (int)DAT_0072FC64), 0, 1);
        m_Field74->vfunc_17(1);
        m_Field78->vfunc_17(1);
        m_Field7C->vfunc_17(1);
        sub_004315C0(-total);
        m_Field94 = 1;
        sub_004922D0((int)DAT_0074E07C, 0, 0, 0, -1);
        return;
    }
    if (state == 1) {
        if (m_Field8C) {
            m_Field8C = 0;
        } else if (!(elapsed >= DAT_00763FFC)) {
            return;
        }
        m_Field94 = 2;
        m_Field90 = 0.0f;
        return;
    }
    if (state == 2) {
        m_Field68->vfunc_17(1);
        m_Field6C->vfunc_17(1);
        if (m_Field70)
            m_Field70->sub_005A6BF0(1);
        int bonus = ((Object*)sub_00430570())->sub_00430580(13, 0);
        int amount = m_Field84 + bonus;
        m_Field70->vfunc_03(amount);
        int result = _strcmpi((const char*)sub_004922D0((int)DAT_0073E32C, 0, 0, 0, -1), DAT_0074E078);
        if (result == 0) {
            ((Object*)manager)->sub_004310C0(16, m_Field84, result);
            m_Field94 = 3;
            return;
        }
        sub_004315E0(m_Field84);
        m_Field94 = 3;
        return;
    }
    if (state == 3) {
        if (!m_Field8C)
            return;
        m_Field8C = 0;
        sub_004922D0((int)DAT_0074E058, 0, 0, 0, -1);
        unsigned char first = sub_004C05C0(sub_004922D0((int)DAT_0074E044, 0, 0, 0, -1));
        unsigned char second = sub_004C05C0(sub_004922D0((int)DAT_0074E030, 0, 0, 0, -1));
        if (((Object*)sub_004F1010())->sub_004F0F80() || ((Unk_005A4970_4*)sub_004F1010())->field_32 || first || second != first) {
            m_Field94 = 5;
            return;
        }
        int message = sub_00438F20((int)DAT_0074E01C);
        sub_005A3D90(message, 0);
        sub_004922D0((int)DAT_007398E4, 0, 0, 0, -1);
        ((Object*)sub_004F1010())->sub_004F1370(9, -1);
        m_Field94 = 4;
        return;
    }
    if (state == 4) {
        if (((Unk_005A4970_5*)sub_005D9BA0())->field_60 & 8)
            return;
        ((Object*)sub_005D9BA0())->sub_005DACC0(1);
        m_Field94 = 5;
        return;
    }
    if (state == 5) {
        int input = sub_004F1010();
        if (((Object*)input)->sub_004F0F80() || ((Unk_005A4970_4*)input)->field_32 || ((Object*)input)->sub_004F0FF0()) {
            if (!(((Unk_005A4970_5*)sub_005D9BA0())->field_60 & 8))
                vfunc_36(0, 1);
        }
    }
}

// ============================================================================
// [VERIFIED] LaunderCashHUD::vfunc_35 (0x005A4D90, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably checks a condition and otherwise sends a state message to a related object, returning false.
// ============================================================================
// bin: pc
// va: 0x005A4D90
// what: Probably checks a condition and otherwise sends a state message to a related object, returning false.
// tool: claude-haiku
extern "C" void* __stdcall sub_00430570(int a, void* b, int c);

struct Res_005A4D90 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj_005A4D90 {
  char m_pad00[0x64];
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005A4D90(int a1, int a2, int a3);
};

bool Obj_005A4D90::sub_005A4D90(int a1, int a2, int a3) {
  if (sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    void* p = this != 0 ? (void*)((char*)this + 0x64) : (void*)0;
    Res_005A4D90* r = (Res_005A4D90*)((void*(__stdcall*)(int, void*, int))sub_00430570)(0xdd, p, 0);
    r->sub_00430920();
    return false;
  }
  void* p2 = this != 0 ? (void*)((char*)this + 0x64) : (void*)0;
  Res_005A4D90* r2 = (Res_005A4D90*)((void*(__stdcall*)(int, void*))sub_00430570)(0xdd, p2);
  r2->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] LaunderCashHUD::vfunc_44 (0x005A4E00, 442 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes HUD state and controls, conditionally removes manager entries, and displays a message according to settings and status checks.
// ============================================================================
// bin: pc
// va: 0x005A4E00
// what: Initializes HUD state and controls, conditionally removes manager entries, and displays a message according to settings and status checks.
// tool: gpt-6.2-sol
// how: read

extern "C" float DAT_0072F994;
extern "C" char DAT_0074E01C[];
extern "C" char DAT_0074E0DC[];
extern "C" char DAT_0074C928[];
extern "C" char DAT_0072FC64[];
extern "C" char DAT_0074E0CC[];
extern "C" char DAT_0073E32C[];
extern "C" char DAT_0073940C[];
extern "C" char DAT_0074E078[];
extern "C" char DAT_0074E0B4[];
extern "C" char DAT_0073D620[];
struct VObj;
extern "C" VObj* DAT_00827508;

extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char* a, const char* b);
extern "C" void* __cdecl sub_00438F20(const char* s);
extern "C" void* __cdecl sub_0043CE20(int size, int tag);
extern "C" void* __stdcall sub_00430570(int a, int b);
extern "C" void* __cdecl sub_005D9BA0();
extern "C" const char* __cdecl sub_004922D0(const char* s, int a, int b, int c, int d);
extern "C" void* __stdcall sub_00484EA0(int a);

struct VObj {
  virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
  virtual void f4(int a);
  virtual void f5(); virtual void f6();
  virtual void f7(const char* a, const char* b, const char* c);
  virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
  virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16();
  virtual void f17(int a);
  virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22();
  virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27();
  virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32();
  virtual void f33(); virtual void f34(); virtual void f35(); virtual void f36(); virtual void f37();
  virtual void f38();
  virtual void f39(const char* a, int b, int c);
  void* sub_005A6CE0();
  void sub_005A3D90(void* a, int b);
  void sub_005A6BF0(int a);
  void* sub_00430580();
  void sub_005A5940(int a);
  bool sub_00485140();
};

struct HUDElement2 {
  bool ActivateElement(void* arg);
};

struct Class_005A4E00 : HUDElement2 {
  char pad0[0x68];
  VObj* p68;
  VObj* p6c;
  VObj* p70;
  VObj* p74;
  VObj* p78;
  VObj* p7c;
  char pad80[8];
  float f88;
  unsigned char b8c;
  char pad8d[3];
  int i90;
  int i94;

  bool sub_005A4E00(void* arg);
};

bool Class_005A4E00::sub_005A4E00(void* arg) {
  if (ActivateElement(arg)) return true;
  if (f88 < DAT_0072F994) {
    void* o = sub_00438F20(DAT_0074E01C);
    ((VObj*)this)->sub_005A3D90(o, 0);
    i94 = 3;
    b8c = 1;
  } else {
    if (p70 == 0) {
      void* o = sub_0043CE20(0x60, 0x17);
      VObj* setting = (VObj*)(o ? ((VObj*)o)->sub_005A6CE0() : 0);
      p70 = setting;
      setting->f7(DAT_0074E0DC, DAT_0074C928, DAT_0072FC64);
    }
    p74->f17(0);
    p78->f17(0);
    p7c->f17(0);
    p68->f17(0);
    p6c->f17(0);
    if (p70) {
      p70->sub_005A6BF0(0);
      void* a = sub_00430570(0xd, 0);
      int id = (int)((VObj*)a)->sub_00430580();
      p70->f4(id);
    }
    i94 = 0;
    b8c = 0;
    i90 = 0;
    if (!(((unsigned char*)sub_005D9BA0())[0x60] & 8)) {
      sub_004922D0(DAT_0073940C, 0, 0, 0, -1);
    }
  }
  VObj* o2 = (VObj*)sub_00438F20(DAT_0074E0CC);
  if (_strcmpi(sub_004922D0(DAT_0073E32C, 0, 0, 0, -1), DAT_0074E078) != 0) {
    VObj* manager = DAT_00827508;
    manager->sub_005A5940(0xf);
    manager->sub_005A5940(0x10);
    void* q = sub_00484EA0(2);
    if (((VObj*)q)->sub_00485140()) {
      o2->f39(DAT_0074E0B4, 0, 0);
      return false;
    }
  }
  o2->f39(DAT_0073D620, 0, 0);
  return false;
}

// ============================================================================
// [VERIFIED] LaunderCashHUD::vfunc_45 (0x005A4FC0, 83 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A4FC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A4FC0.cpp --va 0x005A4FC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@LaunderCashHUD@@|vfunc_45@LaunderCashHUD@' --size 83

// Same machine code as LaunderCashHUD::vfunc_45 (0x001950C0), which was matched first;
// its addresses and names were swapped for this function's.
// LaunderCashHUD::vfunc_45 (0x005A4FC0, 83 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
    void sub_004F1C40(int);
};

extern "C" char DAT_007396A8[];
extern "C" int DAT_00822C18;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A44F0(int);

class LaunderCashHUD {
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
    virtual bool vfunc_45(int a1);
    char m_pad04[0x6C];
    int m_Field70; // +0x70
};

bool LaunderCashHUD::vfunc_45(int a1) {
    int value;

    if (sub_005A44F0(a1)) {
        return true;
    }
    ((Object *)DAT_00822C18)->sub_004F1C40(0);
    value = m_Field70;
    if (value) {
        ((Object *)value)->vfunc_00(1);
        m_Field70 = 0;
    }
    sub_004922D0((int)DAT_007396A8, 0, 0, 0, -1);
    return false;
}

// ============================================================================
// [VERIFIED] LaunderCashHUD::vfunc_01 (0x005A50B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LaunderCashHUD::vfunc_01 (0x005A50B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A4790(void);
extern "C" void __cdecl sub_0043CE70(int);

class LaunderCashHUD
{
public:
    virtual void vfunc_00();
    virtual LaunderCashHUD* vfunc_01(int a1);
};

LaunderCashHUD* LaunderCashHUD::vfunc_01(int a1)
{
    sub_005A4790();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

