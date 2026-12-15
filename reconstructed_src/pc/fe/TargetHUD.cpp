// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/TargetHUD.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TargetHUD::vfunc_00 (0x005D3F90, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// TargetHUD::vfunc_00 (0x005D3F90, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829D9C[];

class TargetHUD
{
public:
    virtual void* vfunc_00();
};

void* TargetHUD::vfunc_00()
{
    return DAT_00829D9C;
}

// ============================================================================
// [VERIFIED] TargetHUD::vfunc_29 (0x005D3FA0, 344 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up named controls and loads a resource for the display.
// ============================================================================
// bin: pc
// va: 0x005D3FA0
// what: Looks up named controls and loads a resource for the display.
// how: read
// tool: gpt-6.1-sol
struct Item {
virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void f6();
virtual void f7();
virtual void f8();
virtual void f9();
virtual void f10();
virtual void f11();
virtual void load(const char*,int);
virtual void f13();
virtual void f14();
virtual void f15();
virtual void f16();
virtual void f17();
virtual void f18();
virtual void f19();
virtual void f20();
virtual void f21();
virtual void f22();
virtual void f23();
virtual void f24();
virtual void f25();
virtual void f26();
virtual void f27();
virtual void f28();
virtual void alpha(int);
 Item* sub_005A24A0();
 void sub_00703300(int);
};
extern "C" Item* __cdecl sub_00438F20(const char*);
extern "C" const char* __cdecl sub_004C0D70(const char*,...);
extern "C" void* __cdecl sub_0043CE20(int,int);
extern "C" {
extern char DAT_007560D8[],DAT_007560C8[],DAT_007560BC[],DAT_007560AC[],DAT_007560A0[],DAT_00756090[],DAT_00756084[],DAT_00756078[],DAT_00756064[],DAT_00756058[],DAT_00756048[],DAT_00756038[];
}
struct Pair { Item* p; int other; };
struct Self {
 char pad[0x68];
 Item *a68,*a6c,*a70,*a74,*a78,*a7c;
 Item* a80[2];
 Item *a88,*a8c;
 Item* a90[4];
 Item* aa0;
 char padA4[0x1c];
 Pair ac0[8];
 void sub_005A3870();
 void sub_005D3FA0();
};
void Self::sub_005D3FA0() {
 sub_005A3870();
 a68=sub_00438F20(DAT_007560D8);
 a6c=sub_00438F20(DAT_007560C8);
 a74=sub_00438F20(DAT_007560BC);
 a78=sub_00438F20(DAT_007560AC);
 a7c=sub_00438F20(DAT_007560A0);
 a70=sub_00438F20(DAT_00756090);
 a8c=sub_00438F20(DAT_00756084);
 a88=sub_00438F20(DAT_00756078);
 for(int i=0;i<2;i++) a80[i]=sub_00438F20(sub_004C0D70(DAT_00756064,i+1));
 for(int j=0;j<4;j++) a90[j]=sub_00438F20(sub_004C0D70(DAT_00756058,j));
 for(int k=0;k<8;k++) {
  ac0[k].p=sub_00438F20(sub_004C0D70(DAT_00756048,k+1));
  ac0[k].p->alpha(170);
 }
 if(!aa0) {
  Item* p=(Item*)sub_0043CE20(44,22);
  if(p) p=p->sub_005A24A0(); else p=0;
  aa0=p;
  p->load(DAT_00756038,0);
  aa0->sub_00703300(1);
 }
}

// ============================================================================
// [VERIFIED] TargetHUD::vfunc_01 (0x005D4C60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TargetHUD::vfunc_01 (0x005D4C60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D3F20(void);
extern "C" void __cdecl sub_0043CE70(int);

class TargetHUD
{
public:
    virtual void vfunc_00();
    virtual TargetHUD* vfunc_01(int a1);
};

TargetHUD* TargetHUD::vfunc_01(int a1)
{
    sub_005D3F20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TargetHUD::vfunc_54 (0x005D4C80, 528 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Centers two interface widgets, refreshes detailed values when required, and advances a temporary visibility timer.
// ============================================================================
// bin: pc
// va: 0x005D4C80
// what: Centers two interface widgets, refreshes detailed values when required, and advances a temporary visibility timer.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_00755f30;

class Node {
public:
  virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5();
  virtual void s6(void* a);
  virtual bool s7();
  virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16();
  virtual void s17(bool b);
  virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25();
  virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32();
  virtual void s33(int a, int b);
  virtual void d34(); virtual void d35();
  virtual void s36(int* a, int* b);
  void sub_00438220();
  void sub_004381C0(float x, float y);
};

class Ent {
public:
  void sub_005D4C80(void* a);
  void sub_005D4100(int a, void* p, void* q);
};

struct Unk_005D4C80 {
  char pad_00[0x60];          /* off 0x0 */
  unsigned char unk60;        /* off 0x60 */
  char pad_61[0x7];           /* off 0x61 */
  int unk68;                  /* off 0x68 */
  int unk6c;                  /* off 0x6c */
  int unk70;                  /* off 0x70 */
  int unk74;                  /* off 0x74 */
  char pad_78[0x8];           /* off 0x78 */
  Node* unk80[2];             /* off 0x80 */
  Node* unk88;                /* off 0x88 */
  char pad_8c[0x4];           /* off 0x8c */
  int unk90[4];               /* off 0x90 */
  Node* unka0;                /* off 0xa0 */
  float unka4;                /* off 0xa4 */
  float unka8;                /* off 0xa8 */
  float unkac;                /* off 0xac */
  float unkb0;                /* off 0xb0 */
  char pad_b4[0x4];           /* off 0xb4 */
  int unkb8;                  /* off 0xb8 */
  int unkbc;                  /* off 0xbc */
  char pad_c0[0x40];          /* off 0xc0 */
  int unk100[4];              /* off 0x100 */
  int unk110[4];              /* off 0x110 */
  float unk120;               /* off 0x120 */
  unsigned char unk124;       /* off 0x124 */
};

struct Unk_005D4C80_A {
  char pad_00[0x18];          /* off 0x0 */
  float unk18;                /* off 0x18 */
};

struct Unk_005D4C80_P {
  char pad_00[0x88];          /* off 0x0 */
  unsigned short unk88;       /* off 0x88 */
};

struct Unk_005D4C80_N {
  char pad_00[0x28];          /* off 0x0 */
  Unk_005D4C80_P *unk28; /* off 0x28 */
};

void Ent::sub_005D4C80(void* a) {
  if (!(((Unk_005D4C80 *)this)->unk60 & 1)) return;
  if (((Unk_005D4C80 *)this)->unk68 == 0 || ((Unk_005D4C80 *)this)->unk6c == 0 || ((Unk_005D4C80 *)this)->unk70 == 0 || ((Unk_005D4C80 *)this)->unk74 == 0) return;
  if (((Unk_005D4C80 *)this)->unk124 & 0x10) {
    Node* n = ((Unk_005D4C80 *)this)->unka0;
    if (n->s7()) {
      ((Unk_005D4C80 *)this)->unka0->s6(a);
      ((Unk_005D4C80 *)this)->unk60 |= 1;
    }
  }
  int L1=0,L2=0;
  Node** pp = ((Unk_005D4C80 *)this)->unk80;
  for (int i = 2; i != 0; --i, ++pp) {
    (*pp)->s36(&L1,&L2);
    Node* n=*pp;
    Unk_005D4C80_N *nd = (Unk_005D4C80_N *)n;
    Unk_005D4C80_P *pd = nd->unk28;
    short dx = (short)(pd->unk88 << 3);
    int cur;
    if(dx>=0x18) {cur=0x40; L1=cur;} else cur=L1;
    float x, y;
    if (((Unk_005D4C80 *)this)->unkb8 == 3) {
      x = ((Unk_005D4C80 *)this)->unkac - (float)((short)cur/2);
      y = ((Unk_005D4C80 *)this)->unkb0 - (float)((short)L2/2);
    } else {
      x = ((Unk_005D4C80 *)this)->unka4 - (float)((short)cur/2);
      y = ((Unk_005D4C80 *)this)->unka8 - (float)((short)L2/2);
    }
    n->sub_00438220();
    n->s33(0, 0);
    n->sub_004381C0(x, y);
  }
  if(((Unk_005D4C80 *)this)->unkb8!=2) {
  if(((Unk_005D4C80 *)this)->unkb8==3 && ((Unk_005D4C80 *)this)->unkbc!=8) {
    for (int k = 0; k < 4; ++k)
      sub_005D4100(((Unk_005D4C80 *)this)->unk90[k], (void*)&((Unk_005D4C80 *)this)->unk100[k], (void*)&((Unk_005D4C80 *)this)->unk110[k]);
  }
  }
  if (((Unk_005D4C80 *)this)->unk124 & 1) {
    float s = ((Unk_005D4C80_A *)a)->unk18 + ((Unk_005D4C80 *)this)->unk120;
    ((Unk_005D4C80 *)this)->unk120 = s;
    if (s >= DAT_00755f30) {
      ((Unk_005D4C80 *)this)->unk120 = 0.0f;
      ((Unk_005D4C80 *)this)->unk124 &= 0xfe;
    }
  } else {
    ((Unk_005D4C80 *)this)->unk60 &= 0xfe;
    return;
  }
  Node* n88 = ((Unk_005D4C80 *)this)->unk88;
  n88->s17(((Unk_005D4C80 *)this)->unk124 & 1);
  ((Unk_005D4C80 *)this)->unk60 = (unsigned char)((((Unk_005D4C80 *)this)->unk60 & 0xfe) | (((Unk_005D4C80 *)this)->unk124 & 1));
}

// ============================================================================
// [VERIFIED] TargetHUD::vfunc_45 (0x005D4E90, 113 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as TargetHUD::vfunc_45 (0x001C15D0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005D4E90
// what: Deactivates the target HUD, stops it listening for three game events and resets it.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_00430570(...);
struct C_004309d0 { void sub_004309D0(unsigned int, unsigned int); };
struct C_005a44f0 { int sub_005A44F0(unsigned int); };
struct C_005d4930 { int sub_005D4930(unsigned int); };

extern "C" bool __fastcall sub_005D4E90(char* value, int unused, int value2)
{
    int value3;
    int value4;
    int value5;
    if ((unsigned char)(int)((C_005a44f0*)(int)value)->sub_005A44F0((unsigned int)value2) != 0) {
        return (bool)true;
    }
    int ptr = (int)sub_00430570();
    if ((int)value != 0) {
        value3 = (int)value + 100;
    } else {
        value3 = 0;
    }
    ((C_004309d0*)ptr)->sub_004309D0((unsigned int)222, (unsigned int)value3);
    if ((int)value != 0) {
        value4 = (int)value + 100;
    } else {
        value4 = 0;
    }
    ((C_004309d0*)ptr)->sub_004309D0((unsigned int)122, (unsigned int)value4);
    if ((int)value != 0) {
        value5 = (int)value + 100;
    } else {
        value5 = 0;
    }
    ((C_004309d0*)ptr)->sub_004309D0((unsigned int)124, (unsigned int)value5);
    ((C_005d4930*)(int)value)->sub_005D4930((unsigned int)0);
    return (bool)false;
}

// ============================================================================
// [VERIFIED] TargetHUD::vfunc_37 (0x005D4F10, 97 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks a flag, updates its linked object with a state bit, and marks this object as changed.
// ============================================================================
// bin: pc
// va: 0x005D4F10
// what: Checks a flag, updates its linked object with a state bit, and marks this object as changed.
// tool: claude-haiku
extern "C" int __stdcall sub_00430570(int a, int b);

class Obj {
public:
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
    virtual void v17(unsigned char a);
};

class Num {
public:
    int sub_00430580();
};

class Self {
public:
    char m_pad00[0x60];
    unsigned char m_60;
    char m_pad61[0x6C - 0x61];
    Obj* m_6C;

    bool sub_005A4580(int a, int b);
    void sub_005D4930(bool a);
    void sub_005D41E0();
    bool sub_005D4F10(int a, int b);
};

bool Self::sub_005D4F10(int a, int b) {
    if (sub_005A4580(a, b)) {
        return true;
    }
    if (m_6C != 0) {
        unsigned char f = (unsigned char)((m_60 >> 4) & 1);
        m_6C->v17(f);
        int r = sub_00430570(0x7a, 0);
        int n = ((Num*)r)->sub_00430580();
        sub_005D4930(n > 0);
        sub_005D41E0();
        m_60 |= 1;
    }
    return false;
}

// ============================================================================
// [VERIFIED] TargetHUD::vfunc_04 (0x005D4FF0, 118 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005D4FF0.cpp --va 0x005D4FF0 --bin pc --match 'vfunc_04@TargetHUD@@|vfunc_04@TargetHUD@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005D4FF0
// unit: same source as xb 0x001C18B0 (TargetHUD::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// TargetHUD::vfunc_04 (0x001C18B0, 120 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field68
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
    virtual void vfunc_17(int);
};

struct Field6C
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
    virtual void vfunc_17(int);
};

struct Field74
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
    virtual void vfunc_17(int);
};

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
    virtual void vfunc_17(int);
};

struct Field7C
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
    virtual void vfunc_17(int);
};

struct Field88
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
    virtual void vfunc_17(int);
};

extern "C" void __stdcall sub_005A38A0(int);

class TargetHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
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
    void sub_005D48C0(int);
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x7];
    Field68* m_Field68; // +0x68
    Field6C* m_Field6C; // +0x6C
    char m_pad70[0x4];
    Field74* m_Field74; // +0x74
    Field78* m_Field78; // +0x78
    Field7C* m_Field7C; // +0x7C
    char m_pad80[0x8];
    Field88* m_Field88; // +0x88
    char m_pad8C[0x30];
    int m_FieldBC; // +0xBC
};

void TargetHUD::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    vfunc_29();
    m_Field68->vfunc_17(0);
    m_Field6C->vfunc_17(1);
    m_Field74->vfunc_17(0);
    m_Field78->vfunc_17(0);
    m_Field7C->vfunc_17(0);
    m_Field88->vfunc_17(0);
    if (m_FieldBC != 8) {
        m_FieldBC = 8;
        sub_005D48C0(8);
        m_Field60 |= 1;
    }
}

// ============================================================================
// [VERIFIED] TargetHUD::vfunc_44 (0x005D5220, 174 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Activates a HUD element and subscribes it to manager events.
// ============================================================================
// bin: pc
// va: 0x005D5220
// what: Activates a HUD element and subscribes it to manager events.
// how: read
// tool: gpt-6.1-sol
struct HUDElement2
{
    bool ActivateElement(int);
};

struct Ifc
{
    int sub_00430580(int, int);
    void sub_00430920(int, int, int);
};

extern "C" void* __cdecl sub_00430570(void);
extern "C" void __stdcall sub_005D48C0(int);

struct Prefix {char pad[0x60]; unsigned char m_60; char rest[3];};
struct Listener {int m_64;char rest[0x54];int m_BC;};
class HUDThing : public Prefix, public Listener
{
public:
    bool sub_005D5220(int a);
    int sub_005D44A0(int);

};

bool HUDThing::sub_005D5220(int a)
{
    if (((HUDElement2*)this)->ActivateElement(a)) return true;
    Ifc* m = (Ifc*)sub_00430570();
    int r = m->sub_00430580(0x7c, 0);
    int v = sub_005D44A0(r);
    if (v > -1 && v != m_BC) {
        m_BC = v;
        sub_005D48C0(v);
        m_60 |= 1;
    }
    m->sub_00430920(0xde, (int)(Listener*)this, 0);
    m->sub_00430920(0x7a, (int)(Listener*)this, 0);
    m->sub_00430920(0x7c, (int)(Listener*)this, 0);
    return false;
}

