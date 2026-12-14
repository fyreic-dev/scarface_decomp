// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/LockerWeaponHUD.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LockerWeaponHUD::vfunc_00 (0x005A8AD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// LockerWeaponHUD::vfunc_00 (0x005A8AD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827F58[];

class LockerWeaponHUD
{
public:
    virtual void* vfunc_00();
};

void* LockerWeaponHUD::vfunc_00()
{
    return DAT_00827F58;
}

// ============================================================================
// [VERIFIED] LockerWeaponHUD::vfunc_35 (0x005A8AE0, 113 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably checks a condition and otherwise sends a state message to a related object, returning false.
// ============================================================================
// bin: pc
// va: 0x005A8AE0
// what: Probably checks a condition and otherwise sends a state message to a related object, returning false.
// tool: claude-haiku
extern "C" void sub_00430570();

struct Obj2 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj {
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005A8AE0(int a1, int a2, int a3);
};

bool Obj::sub_005A8AE0(int a1, int a2, int a3) {
  if (this->sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    char* x = (this != 0) ? ((char*)this + 0x110) : 0;
    Obj2* r = (Obj2*)((int (__stdcall*)(int, int, int))sub_00430570)(0xdc, (int)x, 0);
    r->sub_00430920();
    return false;
  }
  char* x = (this != 0) ? ((char*)this + 0x110) : 0;
  Obj2* r = (Obj2*)((int (__stdcall*)(int, int))sub_00430570)(0xdc, (int)x);
  r->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] LockerWeaponHUD::vfunc_00 (0x005A8B60, 67 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LockerWeaponHUD::vfunc_00 (0x001A5A10), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005A8B60
// what: On event 220, tells the locker weapon HUD to update unless the HUD manager reports a blocking state.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24(int, int);
};

extern "C" int DAT_00827508;
struct C_005A5190 { int sub_005A5190(); };

extern "C" void __fastcall sub_005A8B60(char* value, int unused, int value2, int value3)
{
    if (value2 == 220) {
        if ((unsigned char)(int)((C_005A5190*)DAT_00827508)->sub_005A5190() == 0) {
            value3 = 1;
            value2 = 1;
            ((VObject*)((int)value + -272))->Unk_24(value2, value3);
            return;
        }
    }
    return;
}

// ============================================================================
// [VERIFIED] LockerWeaponHUD::vfunc_01 (0x005A8C00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LockerWeaponHUD::vfunc_01 (0x005A8C00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A8AB0(void);
extern "C" void __cdecl sub_0043CE70(int);

class LockerWeaponHUD
{
public:
    virtual void vfunc_00();
    virtual LockerWeaponHUD* vfunc_01(int a1);
};

LockerWeaponHUD* LockerWeaponHUD::vfunc_01(int a1)
{
    sub_005A8AB0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] LockerWeaponHUD::vfunc_04 (0x005B9EF0, 15 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably forwards a fixed mode value to a virtual handler on the enclosing object.
// ============================================================================
// bin: pc
// va: 0x005B9EF0
// what: Probably forwards a fixed mode value to a virtual handler on the enclosing object.
// tool: claude-haiku
class Base_005B9EF0
{
public:
    virtual void vf_00();
    virtual void vf_01();
    virtual void vf_02();
    virtual void vf_03();
    virtual void vf_04();
    virtual void vf_05();
    virtual void vf_06();
    virtual void vf_07();
    virtual void vf_08();
    virtual void vf_09();
    virtual void vf_10();
    virtual void vf_11();
    virtual void vf_12();
    virtual void vf_13();
    virtual void vf_14();
    virtual void vf_15();
    virtual void vf_16();
    virtual void vf_17();
    virtual void vf_18();
    virtual void vf_19();
    virtual void vf_20();
    virtual void vf_21();
    virtual void vf_22();
    virtual void vf_23();
    virtual void vf_24();
    virtual void vf_25();
    virtual void vf_26();
    virtual void vf_27();
    virtual void vf_28();
    virtual void vf_29();
    virtual void vf_30();
    virtual void vf_31();
    virtual void vf_32();
    virtual void vf_33();
    virtual void vf_34();
    virtual void vf_35();
    virtual void vf_36();
    virtual void vf_37();
    virtual void vf_38();
    virtual void vf_39();
    virtual void vf_40();
    virtual void vf_41();
    virtual void vf_42();
    virtual void vf_43();
    virtual void vf_44();
    virtual void vf_45();
    virtual void vf_46();
    virtual void vf_47();
    virtual void vf_48();
    virtual void vf_49();
    virtual void vf_50();
    virtual void vf_51();
    virtual void vf_52();
    virtual void vf_53();
    virtual void vf_54();
    virtual void vf_55();
    virtual void vf_56();
    virtual void vf_57();
    virtual void vf_58();
    virtual void vf_59();
    virtual void vf_60();
    virtual void vf_61();
    virtual void vf_62();
    virtual void vf_63(int);
};

class Class_005B9EF0
{
public:
    void sub_005B9EF0();
};

void Class_005B9EF0::sub_005B9EF0()
{
    ((Base_005B9EF0*)((char*)this - 0x64))->vf_63(4);
}

// ============================================================================
// [VERIFIED] LockerWeaponHUD::vfunc_44 (0x005BBB30, 154 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Attempts to activate a control and plays a sound and updates the display on the fallback path.
// ============================================================================
// bin: pc
// va: 0x005BBB30
// what: Attempts to activate a control and plays a sound and updates the display on the fallback path.
// how: read
// tool: claude-haiku
extern "C" int __cdecl sub_00491A70(int);
extern "C" int (__cdecl* DAT_0072F1F0)(int);
extern "C" void __cdecl FrontendPlaySound(int);
extern "C" char DAT_00751EEC[];
extern "C" char DAT_00751F90[];
extern "C" char DAT_00751D7C[];

#define R10(b) virtual void b##0(); virtual void b##1(); virtual void b##2(); virtual void b##3(); virtual void b##4(); virtual void b##5(); virtual void b##6(); virtual void b##7(); virtual void b##8(); virtual void b##9();

class VA {
public:
    R10(a) R10(b) R10(c)
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual int call39(int a, int b, int c);
};

class VB {
public:
    R10(a)
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4();
    virtual void b5(); virtual void b6();
    virtual void b7(int v);
};

class Sub438190 {
public:
    void sub_00438190(int v);
};

class GenericWeaponHUD {
public:
    R10(a) R10(b) R10(c) R10(d) R10(e) R10(f)
    virtual void g0(); virtual void g1();
    virtual void vf62();
    bool ActivateElement(int a);
    bool sub_005BBB30(int a1);
};

bool GenericWeaponHUD::sub_005BBB30(int a1)
{
    if (ActivateElement(a1)) {
        return true;
    }
    int n = DAT_0072F1F0(sub_00491A70((int)DAT_00751EEC));
    ((VA*)*(char**)((char*)this + 0x78))->call39((int)DAT_00751F90, 0, 0);
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            (*(VB**)((char*)this + 0xd0 + i * 4))->b7(1);
        }
    }
    ((Sub438190*)*(char**)((char*)this + 0xac))->sub_00438190(1);
    ((Sub438190*)*(char**)((char*)this + 0xb0))->sub_00438190(0);
    FrontendPlaySound((int)DAT_00751D7C);
    vf62();
    return false;
}

// ============================================================================
// [VERIFIED] LockerWeaponHUD::vfunc_62 (0x005BC2B0, 284 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005BC2B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005BC2B0.cpp --va 0x005BC2B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_62@LockerWeaponHUD@@|vfunc_62@LockerWeaponHUD@' --size 284

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005BC2B0 (PC 0x005BC2B0, 284 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005BC2B0_2 {
    char pad_00[0xC]; /* off 0x0 */
    int unkC;         /* off 0xC */
};

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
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
    virtual void vfunc_33(int, int);
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39(int, int, int);
    int sub_005DBF70();
};

extern "C" int DAT_0072F1F0;
extern "C" char DAT_00751E2C[];
extern "C" char DAT_00751FC8[];
extern "C" char DAT_00751FFC[];
extern "C" char DAT_00752008[];
extern "C" char DAT_00752018[];
extern "C" char DAT_0075202C[];
extern "C" int __cdecl sub_00491A70(int, int, int, int);
extern "C" void __cdecl sub_005BB420(void);

class Class_005BC2B0 {
  public:
    void sub_005BC2B0();
    char m_pad00[0x80]; // +0x00
    int m_Field80;      // +0x80
    int m_Field84;      // +0x84
    int m_Field88;      // +0x88
    char m_pad8C[0x30]; // +0x8C
    int m_FieldBC[2];   // +0xBC (index 0 at +0xBC, index 1 at +0xC0)
    char m_padC4[0x34]; // +0xC4
    int m_FieldF8;      // +0xF8
};

void Class_005BC2B0::sub_005BC2B0() {
    Object *ptr;
    Unk_005BC2B0_2 *ptr2;
    int value;

    sub_005BB420();
    ptr = (Object *)m_FieldBC[m_FieldF8];
    if (((Object *)ptr)->sub_005DBF70() > 0) {
        ptr = (Object *)m_Field80;
        if (!m_FieldF8) {
            ((Object *)ptr)->vfunc_39((int)DAT_0075202C, 0, 0);
            ptr = (Object *)m_Field80;
            ((Object *)ptr)->vfunc_33(120, 231);
            ptr = (Object *)m_Field80;
            ((Object *)ptr)->vfunc_17(1);
            ptr = (Object *)m_Field84;
            ((Object *)ptr)->vfunc_17(0);
            ptr = (Object *)m_Field88;
            ((Object *)ptr)->vfunc_17(0);
            return;
        }
        ((Object *)ptr)->vfunc_39((int)DAT_00752018, 0, 0);
        ptr = (Object *)m_Field80;
        ((Object *)ptr)->vfunc_33(120, 61);
        ptr = (Object *)m_Field80;
        ((Object *)ptr)->vfunc_17(1);
        ptr = (Object *)m_Field84;
        ((Object *)ptr)->vfunc_17(0);
        ptr = (Object *)m_Field88;
        ((Object *)ptr)->vfunc_17(1);
        ptr = (Object *)m_FieldBC[1];
        ptr2 = (Unk_005BC2B0_2 *)((Object *)ptr)->vfunc_07();
        value = ((int(__cdecl *)(int))DAT_0072F1F0)(sub_00491A70((int)DAT_00751FC8, 0, ptr2->unkC, (int)DAT_00751E2C));
        ptr = (Object *)m_Field88;
        if (value > 0) {
            ((Object *)ptr)->vfunc_39((int)DAT_00752008, 0, 0);
            return;
        }
        ((Object *)ptr)->vfunc_39((int)DAT_00751FFC, 0, 0);
    }
}

// ============================================================================
// [VERIFIED] LockerWeaponHUD::vfunc_63 (0x005BD9B0, 96 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LockerWeaponHUD::vfunc_63 (0x001BAB90), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005BD9B0
// what: Runs the locker weapon HUD action for the chosen menu option, returning the option itself for options without an action.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual int Unk_3B();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual int Unk_3C();
};

struct C_005b9fe0 { int sub_005B9FE0(); };
struct C_005bbbd0 { int sub_005BBBD0(); };
struct C_005bc000 { int sub_005BC000(); };

extern "C" int __fastcall sub_005BD9B0(char* value, int unused, int value2)
{
    int result = value2;
    switch ((unsigned int)result) {
      case 2:
      case 3:
      case 5:
        return result;
      case 0:
        return ((VObject*)(int)value)->Unk_3B();
      case 1:
        return ((VObject2*)(int)value)->Unk_3C();
      case 4:
        return (int)((C_005bbbd0*)(int)value)->sub_005BBBD0();
      case 6:
        return (int)((C_005b9fe0*)(int)value)->sub_005B9FE0();
      case 7:
        result = (int)((C_005bc000*)(int)value)->sub_005BC000();
      default:
        return result;
    }
}

