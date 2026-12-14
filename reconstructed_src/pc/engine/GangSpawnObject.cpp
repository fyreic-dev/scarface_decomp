// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GangSpawnObject.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_00 (0x005F9340, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GangSpawnObject::vfunc_00 (0x005F9340, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BF18[];

class GangSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* GangSpawnObject::vfunc_00()
{
    return DAT_0082BF18;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_37 (0x005F9350, 82 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F9350
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F9350.cpp --va 0x005F9350 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@GangSpawnObject@@|vfunc_37@GangSpawnObject@' --size 82

// unit: same source as xb 0x001E0130 (GangSpawnObject::vfunc_37): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GangSpawnObject::vfunc_37 (0x001E0130, 79 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field8C
{
    void sub_005F76A0(int);
};

struct Object
{
    void sub_005F76A0(int);
};

struct Unk_005F9350
{
    char pad_00[0x81]; /* off 0x0 */
    bool unk81[2];     /* off 0x81 */
};

class GangSpawnObject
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
    char m_pad04[0x74];
    int m_Field78; // +0x78
    char m_pad7C[0x10];
    Field8C* m_Field8C; // +0x8C
    bool m_Field90; // +0x90
};

void GangSpawnObject::vfunc_37()
{
    Unk_005F9350 *self;
    int index;

    self = (Unk_005F9350 *)this;
    index = 0;
    do {
        if (self->unk81[index]) {
            ((Object *)(&m_Field78)[index])->sub_005F76A0(16);
            self->unk81[index] = false;
        }
        index += 1;
    } while (index < 2);
    if (m_Field90) {
        m_Field8C->sub_005F76A0(16);
        m_Field90 = false;
    }
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_40 (0x005F93B0, 67 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Decrements one of two counters based on the argument, and when the main counter reaches zero, resets a flag and sets a state to 3.
// ============================================================================
// bin: pc
// va: 0x005F93B0
// what: Decrements one of two counters based on the argument, and when the main counter reaches zero, resets a flag and sets a state to 3.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F93B0.cpp --va 0x005F93B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_40@GangSpawnObject@@|vfunc_40@GangSpawnObject@' --size 67

// unit: byte twin of xb 0x001E0400 (sub_001E0400): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

class Class_005F93B0 {
  public:
    int sub_005F93B0(int arg0, int arg1);
    char m_pad00[0x9C]; // +0x0
    int m_Field9C;      // +0x9C
    int m_FieldA0;      // +0xA0
    char m_padA4[0x4];  // +0xA4
    bool m_FieldA8;     // +0xA8
    char m_padA9[0x3];  // +0xA9
    int m_FieldAC;      // +0xAC
};

int Class_005F93B0::sub_005F93B0(int arg0, int arg1) {
    if (arg1 == 0) {
        --m_Field9C;
    } else if (arg1 == 1) {
        --m_FieldA0;
    }
    if (m_Field9C == 0 && m_FieldA8) {
        m_FieldA8 = false;
        m_FieldAC = 3;
    }
    return arg1;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_41 (0x005F9400, 82 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F9400
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F9400.cpp --va 0x005F9400 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_41@GangSpawnObject@@|vfunc_41@GangSpawnObject@' --size 82

// unit: same source as xb 0x001E01D0 (GangSpawnObject::vfunc_41): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GangSpawnObject::vfunc_41 (0x001E01D0, 82 bytes)

struct Object {
    void sub_0065AE30(int);
};

class GangSpawnObject {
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
    virtual void vfunc_41(int a1, int a2);
    char m_pad04[0x98];
    int m_Field9C; // +0x9C
    int m_FieldA0; // +0xA0
    char m_padA4[0x4];
    bool m_FieldA8; // +0xA8
    char m_padA9[0x3];
    int m_FieldAC; // +0xAC
};

void GangSpawnObject::vfunc_41(int arg0, int arg1) {
    if (arg1 == 0) {
        m_Field9C -= 1;
        ((Object *)arg0)->sub_0065AE30(0);
    } else if (arg1 == 1) {
        m_FieldA0 -= 1;
        ((Object *)arg0)->sub_0065AE30(0);
    }
    if (m_Field9C == 0 && m_FieldA8) {
        m_FieldA8 = false;
        m_FieldAC = 3;
    }
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_42 (0x005F9460, 100 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when any of the gang spawner's three enabled entries points to an object whose status bits are set.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005F9460.cpp --va 0x005F9460 --bin pc --match 'vfunc_42@GangSpawnObject@@|vfunc_42@GangSpawnObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005F9460
// what: Returns true when any of the gang spawner's three enabled entries points to an object whose status bits are set.
// how: twin
// unit: same source as xb 0x001E0230 (GangSpawnObject::vfunc_42): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

extern "C" bool __fastcall sub_005F9460(char* value, int unused)
{
    int index2;
    int cursor2;
    bool result = false;
    int index = 0;
    int cursor = (int)value + 120;
    do {
        if (*(unsigned char*)((char*)(int)value + index + 129) != 0) {
            result = (*(unsigned char*)((char*)*(int*)cursor + 0x16) & 127) != 0;
            if (result != 0) {
                return result;
            }
        }
        ++index;
        cursor += 4;
    } while (index < 2);
    if (result == 0) {
        index2 = 0;
        cursor2 = (int)value + 140;
        do {
            if (*(unsigned char*)((char*)(int)value + index2 + 144) != 0) {
                result = (*(unsigned char*)((char*)*(int*)cursor2 + 0x16) & 127) != 0;
                if (result != 0) {
                    return result;
                }
            }
            ++index2;
            cursor2 += 4;
        } while (index2 < 1);
    }
    return result;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_39 (0x005F9860, 66 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Selects one of two scalar constants according to whether the selected object's state is at least four.
// ============================================================================
// bin: pc
// va: 0x005F9860
// what: Selects one of two scalar constants according to whether the selected object's state is at least four.
// tool: claude-haiku
// how: read

extern "C" float DAT_00746128;
extern "C" float DAT_0072FA40;

struct Obj_005F9860;

struct Inner_005F9860
{
    Obj_005F9860* sub_00637370();
};

struct Obj_005F9860
{
    char m_pad00[0xAC];
    int m_FieldAC;
    Inner_005F9860* sub_00636650(int a);
};

extern "C" float __stdcall sub_005F9860(Obj_005F9860* a1, int a2)
{
    if (a2 == 0) {
        if (a1->m_FieldAC >= 4) {
            return DAT_00746128;
        }
    } else if (a2 == 1) {
        Obj_005F9860* o = a1->sub_00636650(0)->sub_00637370();
        if (o && o->m_FieldAC >= 4) {
            return DAT_00746128;
        }
    }
    return DAT_0072FA40;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_01 (0x005F98B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GangSpawnObject::vfunc_01 (0x005F98B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F94D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GangSpawnObject
{
public:
    virtual void vfunc_00();
    virtual GangSpawnObject* vfunc_01(int a1);
};

GangSpawnObject* GangSpawnObject::vfunc_01(int a1)
{
    sub_005F94D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_38 (0x005F9AA0, 734 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates timed mode and script choices, resolves three resources, and issues up to three requests while maintaining counts and flags.
// ============================================================================
// bin: pc
// va: 0x005F9AA0
// what: Updates timed mode and script choices, resolves three resources, and issues up to three requests while maintaining counts and flags.
// tool: claude-haiku
// how: read

struct Mgr {
  int sub_006027F0(const char* name, int n);
};
struct Timer {
  float sub_00430590();
};

struct Obj {
  virtual void v0(void); virtual void v1(void); virtual void v2(void); virtual void v3(void);
  virtual void v4(void); virtual void v5(void); virtual void v6(void); virtual void v7(void);
  virtual void v8(void); virtual void v9(void); virtual void v10(void); virtual void v11(void);
  virtual void v12(void); virtual void v13(void); virtual void v14(void); virtual void v15(void);
  virtual void v16(void); virtual void v17(void); virtual void v18(void); virtual void v19(void);
  virtual void v20(void); virtual void v21(void); virtual void v22(void); virtual void v23(void);
  virtual void v24(void); virtual void v25(void); virtual void v26(void); virtual void v27(void);
  virtual void v28(void); virtual void v29(void); virtual void v30(void); virtual void v31(void);
  virtual void v32(void); virtual void v33(void); virtual void v34(void); virtual void v35(void);
  virtual void v36(void); virtual void v37(void); virtual void v38(void); virtual void v39(void);
  virtual void v40(void); virtual void v41(void);
  virtual bool v42(void);
  char p4[0x74];
  int f78;
  int f7c;
  unsigned char f80;
  char p81[0xb];
  int f8c;
  char p90[0xc];
  int f9c;
  int fa0;
  int fa4;
  unsigned char fa8;
  char pa9[3];
  int fac;
  unsigned char fb0;
  void sub_005F9520(int v);
  void sub_005F9670(int v);
  bool sub_005F98D0(int v);
  void sub_005F9AA0(int arg);
};

extern "C" {
bool sub_0063ED90(void);
bool sub_0063F050(void);
bool sub_0063EF70(void);
int sub_006043C0(void);
bool sub_006043D0(int* p, float f);
int sub_00401330(int a, int b);
int sub_004C0610(int v);
const char* sub_00491BF0(int level, const char* fmt, ...);
bool sub_00492080(const char* s, int n);
bool IsNonEmptyNonExcludedName(const char* s);
Timer* __stdcall sub_00430570(int a, int b);
extern Mgr* DAT_0082c020;
extern char DAT_0075c194[];
extern char DAT_0075c17c[];
extern char DAT_0075c168[];
extern char DAT_0075c158[];
extern char DAT_0075c144[];
extern char DAT_0075c12c[];
extern char DAT_0075c118[];
extern char DAT_0075c100[];
}

void Obj::sub_005F9AA0(int arg) {
  Obj* self = this;
  if (sub_0063ED90() || sub_0063F050()) {
    self->fa4 = sub_006043C0();
    self->fac = 3;
    return;
  }
  if (!self->f80) {
    self->f78 = DAT_0082c020->sub_006027F0(DAT_0075c194, 2);
    self->f7c = DAT_0082c020->sub_006027F0(DAT_0075c17c, 2);
    self->f8c = DAT_0082c020->sub_006027F0(DAT_0075c168, 2);
    if (self->f78 && self->f7c && self->f8c) self->f80 = 1;
  }
  int t = (int)sub_00430570(0x22, 0)->sub_00430590();
  if (t >= 10000) {
    if (self->fa4 == -1 && self->fac != 0) {
      self->fa4 = sub_006043C0();
      if (!self->fb0) {
        int r = sub_00401330(0, 2);
        if (r == 1) {
          sub_00491BF0(2, DAT_0075c158, sub_004C0610(r));
          self->fac = 1;
        }
      }
    }
    self->fb0 = 1;
  } else {
    self->fb0 = 0;
  }
  int* pa4 = &self->fa4;
  if (sub_006043D0(pa4, 10.0f) && t >= 10000) {
    if (sub_0063ED90() || sub_0063F050() || !sub_0063EF70()) {
      *pa4 = sub_006043C0();
    } else if (!sub_00492080(DAT_0075c144, 0)) {
      int edi = sub_00401330(0, 2);
      if (edi == 2 && IsNonEmptyNonExcludedName(sub_00491BF0(1, DAT_0075c12c))) {
        sub_00491BF0(1, DAT_0075c118);
      } else {
        if (edi == 2) edi = sub_00401330(0, 1);
        if (edi == 0) sub_00491BF0(1, DAT_0075c100);
      }
      if (self->fac == 1) {
        if (edi == 1) sub_00491BF0(2, DAT_0075c158, sub_004C0610(1));
        else sub_00491BF0(2, DAT_0075c158, sub_004C0610(0));
      } else if (edi == 1) {
        sub_00491BF0(2, DAT_0075c158, sub_004C0610(1));
      }
      self->fac = edi;
    }
  }
  if (self->fac == 0 && !self->fa8) {
    self->sub_005F9520(2);
    self->sub_005F9670(1);
    if (!self->v42()) {
      int n = 3;
      do {
        if (self->fa0 < 3 && self->sub_005F98D0(arg)) {
          self->f9c += 2;
          self->fa0 += 1;
        }
      } while (--n);
      if (self->fa0 >= 3) self->fa8 = 1;
    }
    return;
  }
  if (self->fa0 == 0) self->sub_005F9670(0);
  if (self->f9c == 0) self->sub_005F9520(0);
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_45 (0x006E4150, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: GangSpawnObject: Always returns 16.
// ============================================================================
// Same machine code as GangSpawnObject::vfunc_43 (Proto 0x00213E60), which was matched first;
// its addresses and names were swapped for this function's.
// GangSpawnObject::vfunc_45 (Proto 0x006E4150, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GangSpawnObject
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
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual int vfunc_45();
};

int GangSpawnObject::vfunc_45()
{
    return 16;
}

