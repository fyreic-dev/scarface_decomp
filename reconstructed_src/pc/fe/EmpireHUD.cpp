// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/EmpireHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 8 functions matched (87.50%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] EmpireHUD::vfunc_45 (0x005B6900, 172 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Unless an earlier check takes the input, releases its two held objects, clears several flags and returns false.
// ============================================================================
// bin: pc
// va: 0x005B6900
// what: Unless an earlier check takes the input, releases its two held objects, clears several flags and returns false.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B6900.cpp --va 0x005B6900 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@EmpireHUD@@|vfunc_45@EmpireHUD@' --size 172

// origin-what: Unless an earlier check takes the input, releases its two held objects, clears several flags and returns false.
// origin-how: twin
// origin-tool: the portal's Xbox-twin starter code (no AI): the matched Xbox code, addresses renamed for the PC
// EmpireHUD::vfunc_45 is already matched in the retail Xbox game (0x001B34F0); this is
// that code. This build's machine code is different, so expect to change a few things.
// Xbox addresses renamed for the PC: 20 name(s) now carry the PC address, found from the
// function pairing and the order of the calls and globals in the two functions' code.
// Usual PC differences: x87 floating point instead of SSE, an exception frame where objects with
// destructors are live, and functions the Xbox build inlined or didn't (docs/COMPILER_NOTES.md).

// EmpireHUD::vfunc_45 (0x001B34F0, 174 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
    void sub_005AAB50(int);
};

struct Unk_005B6900 {
    char pad_00[0x59];      /* off 0x0 */
    unsigned char field_59; /* off 0x59 */
};

struct Unk_005B6900_2 {
    char pad_00[0x164]; /* off 0x0 */
    bool field_164;     /* off 0x164 */
};

extern "C" char DAT_007503C8[];
extern "C" char DAT_0074FFC4[];
extern "C" char DAT_00751208[];
extern "C" int DAT_00827508;
extern "C" int DAT_00827514;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_004A44D0(int);

class EmpireHUD {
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
    bool sub_005A44F0(int);
    char m_pad04[0x68];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    char m_pad74[0x4];
    int m_Field78;           // +0x78
    unsigned char m_Field7C; // +0x7C
    unsigned char m_Field7D; // +0x7D
};

bool EmpireHUD::vfunc_45(int a1) {
    int value, old_value, old_value2;

    if (m_Field78 == -1) {
        ((Unk_005B6900 *)DAT_00827508)->field_59 &= 223;
    }
    if (sub_005A44F0(a1)) {
        return true;
    }
    value = 0;
    ((Object *)DAT_00827514)->sub_005AAB50(0);
    ((Unk_005B6900_2 *)DAT_00827514)->field_164 = false;
    old_value = m_Field6C;
    if (m_Field6C) {
        ((Object *)old_value)->vfunc_00(1);
        m_Field6C = 0;
    }
    old_value2 = m_Field70;
    if (m_Field70 != value) {
        ((Object *)old_value2)->vfunc_00(1);
        m_Field70 = value;
    }
    sub_004922D0((int)DAT_00751208, value, value, value, -1);
    if (m_Field78 == -1) {
        if (m_Field7C == ((unsigned char)value)) {
            sub_004A44D0((int)DAT_007503C8);
        }
        m_Field7C = (unsigned char)value;
        sub_004922D0((int)DAT_0074FFC4, value, value, value, -1);
    }
    m_Field7D = (unsigned char)value;
    return false;
}

// ============================================================================
// [VERIFIED] EmpireHUD::vfunc_00 (0x005B9590, 47 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Notifies the owned object when a flag is set, then closes its helper when a second flag is also set.
// ============================================================================
// bin: pc
// va: 0x005B9590
// what: Notifies the owned object when a flag is set, then closes its helper when a second flag is also set.
// tool: claude-haiku
extern "C" char DAT_00750F80[];
class VB_005B9590 { public: virtual void v0(); virtual void v1(); virtual void v2(int a, int b); };
class B_005B80F0 { public: void sub_005B80F0(); };

class Obj_005B9590 {
public:
    char pad00[4];
    int m_Field04;
    void sub_005B9590();
};

void Obj_005B9590::sub_005B9590() {
    char* t = (char*)this - 0x68;
    if (m_Field04) {
        if (*(unsigned char*)(t + 0x60) & 0x10) {
            ((VB_005B9590*)*(int*)(t + 0x6c))->v2(0, (int)DAT_00750F80);
            if (*(unsigned char*)(t + 0x7d)) {
                ((B_005B80F0*)t)->sub_005B80F0();
                return;
            }
        }
    }
}

// ============================================================================
// [VERIFIED] EmpireHUD::vfunc_01 (0x005B95C0, 47 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Notifies the owned object when a flag is set, then closes its helper when a second flag is also set.
// ============================================================================
// bin: pc
// va: 0x005B95C0
// what: Notifies the owned object when a flag is set, then closes its helper when a second flag is also set.
// tool: claude-haiku
struct Obj_005B95C0 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3(int a, int b);
};

struct Outer_005B95C0 {
  char pad000[0x60];
  unsigned char m60;
  char pad061[0x0b];
  Obj_005B95C0* m6c;
  char pad070[0x0d];
  unsigned char m7d;
  void sub_005B80F0();
};

extern char DAT_00750f80;

class Cls_005B95C0 {
public:
  char pad000[4];
  int m_04;
  void sub_005B95C0();
};

void Cls_005B95C0::sub_005B95C0() {
  Outer_005B95C0* o = (Outer_005B95C0*)((char*)this - 0x68);
  if (m_04 != 0) {
    if ((o->m60 & 0x10) != 0) {
      o->m6c->v3(0, (int)&DAT_00750f80);
      if (o->m7d != 0) {
        o->sub_005B80F0();
        return;
      }
    }
  }
}

// ============================================================================
// [VERIFIED] EmpireHUD::vfunc_35 (0x005C36D0, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a helper object of a fixed type and starts or stops it depending on the flag, after a base check.
// ============================================================================
// bin: pc
// va: 0x005C36D0
// what: Creates a helper object of a fixed type and starts or stops it depending on the flag, after a base check.
// tool: claude-haiku
extern "C" void sub_00430570();

struct Obj2 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj {
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005C36D0(int a1, int a2, int a3);
};

bool Obj::sub_005C36D0(int a1, int a2, int a3) {
  if (this->sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    char* x = (this != 0) ? ((char*)this + 0x64) : 0;
    Obj2* r = (Obj2*)((int (__stdcall*)(int, int, int))sub_00430570)(0xc7, (int)x, 0);
    r->sub_00430920();
    return false;
  }
  char* x = (this != 0) ? ((char*)this + 0x64) : 0;
  Obj2* r = (Obj2*)((int (__stdcall*)(int, int))sub_00430570)(0xc7, (int)x);
  r->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] EmpireHUD::vfunc_36 (0x005C3740, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Asks 0x193B40 of the same object with its first two arguments and returns its true/false answer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C3740.cpp --va 0x005C3740 --bin pc --match 'vfunc_36@EmpireHUD@'
// bin: pc
// va: 0x005C3740
// what: Asks 0x193B40 of the same object with its first two arguments and returns its true/false answer.
// how: twin
// unit: byte twin of xb 0x00194050 (xb_00194050): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class EmpireHUD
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
    virtual bool vfunc_36(int a1, int a2);
    bool sub_005A42F0(int a1, int a2);
};

bool EmpireHUD::vfunc_36(int a1, int a2)
{
    if (sub_005A42F0(a1, a2)) {
        return true;
    }
    return false;
}

// ============================================================================
// [VERIFIED] EmpireHUD::vfunc_00 (0x005C3760, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as EmpireHUD::vfunc_00 (0x00194070), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C3760
// what: Empire HUD: shows itself on message 199.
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

extern "C" void __fastcall sub_005C3760(char* value, int unused, int value2, int value3)
{
    if (value2 == 199) {
        value3 = 1;
        value2 = 1;
        ((VObject*)((int)value + -100))->Unk_24(value2, value3);
        return;
    }
    return;
}

// ============================================================================
// [VERIFIED] EmpireHUD::vfunc_00 (0x005C37F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// EmpireHUD::vfunc_00 (0x005C37F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082908C[];

class EmpireHUD
{
public:
    virtual void* vfunc_00();
};

void* EmpireHUD::vfunc_00()
{
    return DAT_0082908C;
}

