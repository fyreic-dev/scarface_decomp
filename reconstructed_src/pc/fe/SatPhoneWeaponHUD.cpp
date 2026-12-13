// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/SatPhoneWeaponHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SatPhoneWeaponHUD::vfunc_44 (0x005BC3D0, 119 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SatPhoneWeaponHUD::vfunc_44 (0x001B9590), which was matched first;
// its addresses and names were swapped for this function's.
// SatPhoneWeaponHUD::vfunc_44 (0x005BC3D0, 119 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field78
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
    virtual void vfunc_39(int, int, int);
};

struct FieldAC
{
    void sub_00438190(int);
};

struct Object
{
    void sub_004310C0();
};

extern "C" char DAT_00752040[];
extern "C" char DAT_0075204C[];
extern "C" void __cdecl sub_004A4500(int);
extern "C" int __stdcall sub_00430570(int, int, int);
extern "C" bool __stdcall sub_005BAA00(int);

class SatPhoneWeaponHUD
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
    virtual bool vfunc_44(int a1);
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    char m_pad04[0x74];
    Field78* m_Field78; // +0x78
    char m_pad7C[0x30];
    FieldAC* m_FieldAC; // +0xAC
    FieldAC* m_FieldB0; // +0xB0
};

bool SatPhoneWeaponHUD::vfunc_44(int a1)
{
    if (sub_005BAA00(a1)) {
        return true;
    }
    m_Field78->vfunc_39((int)DAT_0075204C, 0, 0);
    m_FieldAC->sub_00438190(2);
    m_FieldB0->sub_00438190(1);
    sub_004A4500((int)DAT_00752040);
    vfunc_62();
    ((Object*)sub_00430570(154, 0, 0))->sub_004310C0();
    return false;
}

// ============================================================================
// [VERIFIED] SatPhoneWeaponHUD::vfunc_62 (0x005BC7F0, 241 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably configures a pair of vtable-backed slots and a flag byte for one of two cases, after a count check.
// ============================================================================
// bin: pc
// va: 0x005BC7F0
// what: Probably configures a pair of vtable-backed slots and a flag byte for one of two cases, after a count check.
// how: read
// tool: claude-haiku
extern "C" void __fastcall sub_005BB420(void* self);
extern "C" int __fastcall sub_005DBF70(void* self);
extern "C" int DAT_00751f80;
extern "C" int DAT_00751f70;
extern "C" int DAT_0072fc64;

struct V {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(int a);
  virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
  virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
  virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
  virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(int a, int b);
  virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
  virtual void v38(); virtual void v39(void* a, int b, int c);
};

struct Ob { char p[0x3e]; unsigned char b3e; };

struct X {
  char p0[0x80];
  V* a80;
  V* a84;
  V* a88;
  char p8c[0x30];
  char parr0[0x10];
  Ob* pcc;
  char parr1[0x28];
  int idx;
  void sub_005BC7F0();
};

void X::sub_005BC7F0() {
  sub_005BB420(this);
  int n = sub_005DBF70(*(void**)((char*)this + 0xbc + idx * 4));
  if (n > 0) {
    if (idx == 0) {
      a80->v39(&DAT_00751f80, 0, 0);
      a80->v33(0x78, 0xe7);
      a80->v17(1);
      a84->v17(0);
      a88->v39(&DAT_0072fc64, 0, 0);
      a88->v17(0);
      pcc->b3e = 0;
    } else {
      a80->v39(&DAT_00751f70, 0, 0);
      a80->v33(0x78, 0x3d);
      a80->v17(1);
      a84->v17(0);
      a88->v17(0);
      pcc->b3e = 1;
    }
  }
}

// ============================================================================
// [VERIFIED] SatPhoneWeaponHUD::vfunc_63 (0x005BDA10, 88 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SatPhoneWeaponHUD::vfunc_63 (0x001BABF0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005BDA10
// what: Runs the sat phone weapon HUD action for the chosen menu option, returning the option itself for options without an action.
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

struct C_005ba020 { int sub_005BA020(); };
struct C_005bc450 { int sub_005BC450(); };

extern "C" int __fastcall sub_005BDA10(char* value, int unused, int value2)
{
    int result = value2;
    switch ((unsigned int)result) {
      case 2:
      case 3:
      case 5:
      case 7:
        return result;
      case 0:
        return ((VObject*)(int)value)->Unk_3B();
      case 1:
        return ((VObject2*)(int)value)->Unk_3C();
      case 4:
        return (int)((C_005bc450*)(int)value)->sub_005BC450();
      case 6:
        result = (int)((C_005ba020*)(int)value)->sub_005BA020();
      default:
        return result;
    }
}

// ============================================================================
// [VERIFIED] SatPhoneWeaponHUD::vfunc_00 (0x005BF480, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// SatPhoneWeaponHUD::vfunc_00 (0x005BF480, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827F00[];

class SatPhoneWeaponHUD
{
public:
    virtual void* vfunc_00();
};

void* SatPhoneWeaponHUD::vfunc_00()
{
    return DAT_00827F00;
}

// ============================================================================
// [VERIFIED] SatPhoneWeaponHUD::vfunc_35 (0x005BF490, 113 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a fixed-type helper object and starts or stops it depending on the flag.
// ============================================================================
// bin: pc
// va: 0x005BF490
// what: Creates a fixed-type helper object and starts or stops it depending on the flag.
// tool: claude-haiku
struct sub_005BF490_Node {
    void sub_00430920();
    void sub_004309D0();
};

extern "C" sub_005BF490_Node* __stdcall sub_00430570(int, int, int);

struct sub_005BF490_Obj {
    char pad[0x110];
    char sub_005A3AF0(bool, int, int);
    bool sub_005BF490(bool a1, int a2, int a3);
};

bool sub_005BF490_Obj::sub_005BF490(bool a1, int a2, int a3) {
    if (this->sub_005A3AF0(a1, 0, 0)) {
        return true;
    }
    if (a1) {
        int p = this ? (int)this + 0x110 : 0;
        sub_005BF490_Node* n = sub_00430570(0xdb, p, 0);
        n->sub_00430920();
    } else {
        int p = this ? (int)this + 0x110 : 0;
        sub_005BF490_Node* n = ((sub_005BF490_Node* (__stdcall*)(int, int))sub_00430570)(0xdb, p);
        n->sub_004309D0();
    }
    return false;
}

// ============================================================================
// [VERIFIED] SatPhoneWeaponHUD::vfunc_00 (0x005BF510, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SatPhoneWeaponHUD::vfunc_00 (0x001BC6D0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005BF510
// what: On event 219, tells the sat phone weapon HUD to update.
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

extern "C" void __fastcall sub_005BF510(char* value, int unused, int value2, int value3)
{
    if (value2 == 219) {
        value3 = 1;
        value2 = 1;
        ((VObject*)((int)value + -272))->Unk_24(value2, value3);
        return;
    }
    return;
}

// ============================================================================
// [VERIFIED] SatPhoneWeaponHUD::vfunc_01 (0x005BF590, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SatPhoneWeaponHUD::vfunc_01 (0x005BF590, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005BF460(void);
extern "C" void __cdecl sub_0043CE70(int);

class SatPhoneWeaponHUD
{
public:
    virtual void vfunc_00();
    virtual SatPhoneWeaponHUD* vfunc_01(int a1);
};

SatPhoneWeaponHUD* SatPhoneWeaponHUD::vfunc_01(int a1)
{
    sub_005BF460();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

