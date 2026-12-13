// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CameraManager.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CameraManager::vfunc_00 (0x0055EF70, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CameraManager::vfunc_00 (0x0055EF70, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008252A0[];

class CameraManager
{
public:
    virtual void* vfunc_00();
};

void* CameraManager::vfunc_00()
{
    return DAT_008252A0;
}

// ============================================================================
// [VERIFIED] CameraManager::vfunc_01 (0x0055F290, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CameraManager::vfunc_01 (0x0055F290, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0055EEE0(void);
extern "C" void __cdecl sub_0043CE70(int);

class CameraManager
{
public:
    virtual void vfunc_00();
    virtual CameraManager* vfunc_01(int a1);
};

CameraManager* CameraManager::vfunc_01(int a1)
{
    sub_0055EEE0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CameraManager::vfunc_04 (0x0055F2B0, 371 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up several named objects and stores the results of runtime type checks.
// ============================================================================
// bin: pc
// va: 0x0055F2B0
// what: Looks up several named objects and stores the results of runtime type checks.
// how: read
// tool: gpt-6.1-sol
extern "C" char DAT_00745E04[], DAT_007CE700[], DAT_007B8C70[], DAT_00746F14[], DAT_00746F08[], DAT_00746EFC[], DAT_00730B2C[];
extern "C" void* __cdecl sub_00444540(const char*,int);
extern "C" void* __cdecl sub_007027CC(void*,int,void*,void*,int);
struct Object {
 char pad[0xC4];
 void *c4,*c8,*cc,*d0,*d4,*d8,*dc,*e0,*e4;
 void sub_004444D0(int);
 void sub_0055F2B0(int);
};
void Object::sub_0055F2B0(int arg) {
 sub_004444D0(arg);
 { void* p=sub_00444540(DAT_00745E04,0); d0=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
 { void* p=sub_00444540(DAT_00745E04,0); c4=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
 { void* p=sub_00444540(DAT_00745E04,0); c8=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
 { void* p=sub_00444540(DAT_00745E04,0); cc=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
 { void* p=sub_00444540(DAT_00745E04,0); d4=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
 { void* p=sub_00444540(DAT_00746F14,0); d8=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
 { void* p=sub_00444540(DAT_00746F08,0); dc=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
 { void* p=sub_00444540(DAT_00746EFC,0); e0=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
 { void* p=sub_00444540(DAT_00730B2C,0); e4=sub_007027CC(p,0,DAT_007B8C70,DAT_007CE700,0); }
}

// ============================================================================
// [VERIFIED] CameraManager::vfunc_09 (0x00560210, 312 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00560210
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_00560210 (PC 0x00560210, 312 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09(int);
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
    virtual int vfunc_41();
    virtual int vfunc_42(int);
    void sub_004BF5B0(int);
    void sub_00561590();
    int sub_00636650();
};

extern "C" char sub_0046D130[];
extern "C" void __stdcall sub_00401A90(int, int, int, int);
extern "C" void __cdecl sub_00420830(int, int);
extern "C" int __cdecl sub_00443A00(int);

class Class_00560210
{
public:
    void sub_00560210(int a1);
    void sub_0055F5A0(int);
    void sub_0055F600(int);
    int sub_0055F7D0(int);
    void sub_0055F9B0(int, int, int);
    void sub_00560150();
    char m_pad00[0x30];
    int m_Field30; // +0x30
    char m_pad34[0x8C];
    int m_FieldC0; // +0xC0
    char m_padC4[0x24];
    int m_FieldE8; // +0xE8
    char m_padEC[0x12];
    unsigned char m_FieldFE; // +0xFE
};

void Class_00560210::sub_00560210(int a1)
{
    char local_18[24];
    int r_eax, r_ebp, r_ebx, r_edi;

    if (m_FieldFE) {
        r_edi = m_Field30;
    } else {
        r_eax = m_FieldE8;
        if (r_eax < 0) goto L_130;
        if (r_eax >= 9) goto L_130;
        r_edi = *(int*)((int)this + (r_eax * 4) + 196);
    }
    if (!r_edi) goto L_130;
    ((Object*)r_edi)->vfunc_09(a1);
    ((Object*)r_edi)->sub_00561590();
    sub_0055F5A0(*(int*)(r_edi + 132));
    r_eax = ((Object*)r_edi)->vfunc_41();
    if (!((unsigned char)r_eax)) goto L_124;
    r_ebp = (int)(&m_FieldC0);
    r_ebx = 0;
    r_eax = sub_00443A00(m_FieldC0);
    if (!r_eax) goto L_C8;
    r_eax = sub_00443A00(*(int*)r_ebp);
    if (r_eax) {
        r_eax = ((Object*)r_eax)->sub_00636650();
        if (!r_eax) goto L_BF;
        r_eax += 72;
        if (!r_eax) goto L_BF;
        r_ebx = *(int*)(r_eax + 32);
        if (!r_ebx) goto L_BF;
        sub_00420830(r_ebx, 0);
        goto L_C8;
    }
L_BF:
    ((Object*)r_ebp)->sub_004BF5B0(0);
L_C8:
    r_eax = (int)(&local_18);
    sub_00401A90(r_eax, 12, 2, (int)sub_0046D130);
    r_eax = (int)(&local_18);
    r_eax = ((Object*)r_edi)->vfunc_42(r_eax);
    if (r_eax <= 0) {
        r_eax = sub_0055F7D0((int)(&local_18));
    }
    sub_0055F9B0(r_eax, (int)(&local_18), a1);
    sub_00560150();
    if (r_ebx) {
        sub_00420830(r_ebx, 1);
    }
L_124:
    sub_0055F600(a1);
L_130:
    ;
}

// ============================================================================
// [VERIFIED] CameraManager::vfunc_08 (0x005610C0, 189 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably advances the current state's element with the given argument, clearing any pending wait first.
// ============================================================================
// bin: pc
// va: 0x005610C0
// what: Probably advances the current state's element with the given argument, clearing any pending wait first.
// how: read
// tool: claude-haiku
struct Sub30 { bool sub_0055DBA0(); void sub_0055DBC0(); };
struct Mgr { bool sub_005688B0(); };
struct Elem {
  virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
  virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
  virtual void v8(int) = 0;
  char pad[0x80];
  int f84;
  void sub_00561590();
};

struct Obj {
  char p0[0x30];
  Sub30* p30;
  char p1[0xc4 - 0x34];
  Elem* arr[9];
  int e8;
  char pad2[0xfd - 0xec];
  char f_fd;
  char f_fe;
  void sub_005609C0(int, int, int, int);
  void sub_0055F5A0(int);
  void sub_005610C0(int arg);
};

void Obj::sub_005610C0(int arg) {
  if (f_fe != 0) {
    if (p30->sub_0055DBA0()) {
      p30->sub_0055DBC0();
      f_fe = 0;
    }
  }
  if (f_fd != 0 && e8 == 7) {
    Mgr* m = (Mgr*)arr[7];
    if (m != 0 && m->sub_005688B0()) {
      sub_005609C0(0, 0, 0, 0);
      if (f_fe != 0) {
        p30->sub_0055DBC0();
        f_fe = 0;
      }
    }
  }
  if (f_fe == 0) {
    if (e8 >= 0 && e8 < 9) {
      Elem* el = arr[e8];
      if (el != 0) {
        el->v8(arg);
        el->sub_00561590();
        sub_0055F5A0(el->f84);
      }
    }
  }
}

