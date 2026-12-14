// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/IntimidationHUD.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 9 of 11 functions matched (81.82%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_00 (0x005A72E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// IntimidationHUD::vfunc_00 (0x005A72E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00828378[];

class IntimidationHUD
{
public:
    virtual void* vfunc_00();
};

void* IntimidationHUD::vfunc_00()
{
    return DAT_00828378;
}

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_41 (0x005A72F0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// IntimidationHUD::vfunc_41 (0x005A72F0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0074E838;

class IntimidationHUD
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
    virtual float vfunc_41();
};

float IntimidationHUD::vfunc_41()
{
    return DAT_0074E838;
}

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_46 (0x005A7300, 29 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A7300
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A7300.cpp --va 0x005A7300 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_46@IntimidationHUD@@|vfunc_46@IntimidationHUD@' --size 29

// Same machine code as GameOverHUD::vfunc_46 (PC 0x005A1410), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Gets a value from the base routine, passes it with a fixed string to another routine, and returns it.
// origin-tool: claude-haiku

extern "C" char DAT_0074E968[];

class Base_005A7300 {
  public:
    int sub_005A4400();
    void sub_005A3C40(int, int);
};

class Class_005A7300 : public Base_005A7300 {
  public:
    int sub_005A7300();
};

int Class_005A7300::sub_005A7300() {
    int value = sub_005A4400();
    sub_005A3C40(value, (int)DAT_0074E968);
    return value;
}

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_47 (0x005A7320, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// IntimidationHUD::vfunc_47 (0x005A7320, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A3C00(void);

class IntimidationHUD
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
};

void IntimidationHUD::vfunc_47()
{
    sub_005A3C00();
}

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_01 (0x005A8310, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// IntimidationHUD::vfunc_01 (0x005A8310, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A72D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class IntimidationHUD
{
public:
    virtual void vfunc_00();
    virtual IntimidationHUD* vfunc_01(int a1);
};

IntimidationHUD* IntimidationHUD::vfunc_01(int a1)
{
    sub_005A72D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_42 (0x005A8800, 227 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A8800
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A8800.cpp --va 0x005A8800 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match '?sub_005A41E0@IntimidationHUD@@' --size 227

// unit: same source as xb 0x001A4B80 (sub_001A4B80): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// sub_005A8800 (0x001A4B80, 226 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005A8800 {
    bool sub_00572880();
    bool sub_00572C30();
    bool sub_00572E30();
    char pad_00[0x165]; /* off 0x0 */
    bool unk165;        /* off 0x165 */
};

struct Unk_005A8800_2 {
    int unk00; /* off 0x0 */
};

extern "C" int __cdecl sub_00443A00(int);
extern "C" bool __cdecl sub_005A41E0(void);

class Class_005A8800 {
  public:
    bool sub_005A8800();
    char m_pad00[0x414];        /* off 0x0 */
    Unk_005A8800_2 *m_Field414; // +0x414
    char m_pad418[0xC];         /* off 0x418 */
    Unk_005A8800 *m_Field424;   // +0x424
    char m_pad428[0x90];        /* off 0x428 */
    int m_Field4B8;             // +0x4B8
};

bool Class_005A8800::sub_005A8800() {
    Unk_005A8800_2 *ptr;

    if (sub_005A41E0()) {
        if (sub_00443A00(m_Field4B8)) {
            if (((Unk_005A8800 *)sub_00443A00(m_Field4B8))->sub_00572C30())
                return false;
            if (((Unk_005A8800 *)sub_00443A00(m_Field4B8))->sub_00572880())
                return false;
            if (((Unk_005A8800 *)sub_00443A00(m_Field4B8))->sub_00572E30())
                return false;
        }
        if (m_Field424) {
            if (m_Field424->sub_00572C30())
                return false;
            if (m_Field424->sub_00572880())
                return false;
            if (m_Field424->unk165)
                return false;
            if (m_Field424->sub_00572E30())
                return false;
        }
        ptr = m_Field414;
        if (!m_Field414)
            return false;
        if (ptr->unk00 != 7 && ptr->unk00 != 6) {
            if (!sub_00443A00(m_Field4B8))
                return false;
        }
        return true;
    }
    return false;
}

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_44 (0x005A88F0, 230 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A88F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A88F0.cpp --va 0x005A88F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@IntimidationHUD@@|vfunc_44@IntimidationHUD@' --size 230

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005A88F0 (PC 0x005A88F0, 230 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field64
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
    virtual void vfunc_32(int);
};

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
    virtual void vfunc_32(int);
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
    virtual void vfunc_32(int);
};

struct Field70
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
    virtual void vfunc_32(int);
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
    virtual void vfunc_32(int);
};

struct Field84
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int);
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(float);
};

extern "C" char DAT_0074EDD0[];
extern "C" char DAT_0074EDE4[];
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_004A4500(int);
extern "C" bool __stdcall sub_005A3D20(int);

class Class_005A88F0
{
public:
    bool sub_005A88F0(int a1);
    void sub_005A8330();
    char m_pad00[0x60];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x3];
    Field64* m_Field64; // +0x64
    Field68* m_Field68; // +0x68
    Field6C* m_Field6C; // +0x6C
    Field70* m_Field70; // +0x70
    Field74* m_Field74; // +0x74
    char m_pad78[0xC];
    Field84* m_Field84; // +0x84
    char m_pad88[0x44];
    int m_FieldCC; // +0xCC
    int m_FieldD0; // +0xD0
    char m_padD4[0x4];
    short m_FieldD8; // +0xD8
    char m_padDA[0x2];
    unsigned short m_FieldDC; // +0xDC
    char m_padDE[0xA];
    int m_FieldE8; // +0xE8
    char m_padEC[0x32C];
    int m_Field418; // +0x418
    int m_Field41C; // +0x41C
    int m_Field420; // +0x420
    char m_pad424[0x128];
    bool m_Field54C; // +0x54C
};

bool Class_005A88F0::sub_005A88F0(int arg0)
{
    Field84* obj;
    short value;

    if (sub_005A3D20(arg0)) {
        return true;
    }
    m_Field54C = false;
    sub_004922D0((int)DAT_0074EDE4, 0, 0, 0, -1);
    m_Field64->vfunc_32(0);
    m_Field68->vfunc_32(0);
    m_Field6C->vfunc_32(0);
    m_Field74->vfunc_32(0);
    m_Field70->vfunc_32(0);
    obj = m_Field84;
    value = m_FieldD8;
    m_Field60 |= 1;
    m_Field418 = 0;
    m_Field41C = 0x44610000;
    m_Field420 = 0;
    m_FieldCC = 0;
    m_FieldD0 = 0;
    m_FieldE8 = 0;
    m_FieldDC = 0;
    ((Object*)(int)obj)->vfunc_04((float)value);
    m_Field84->vfunc_02(0);
    sub_005A8330();
    sub_004A4500((int)DAT_0074EDD0);
    return false;
}

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_45 (0x005A89E0, 185 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Deactivates this HUD element, resetting its state and notifying related managers, returning true if already handled.
// ============================================================================
// bin: pc
// va: 0x005A89E0
// what: Deactivates this HUD element, resetting its state and notifying related managers, returning true if already handled.
// how: read
// tool: claude-haiku
extern "C" char DAT_0074ee04[];
extern "C" char* DAT_008251a8;
extern "C" void* __stdcall sub_00430570(int, float);
namespace Con {
  int __cdecl evaluate(char*, int, int, int, int);
}

struct Ent44 {
  virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
  virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
  virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
  virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
  virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
  virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
  virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
  virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
  virtual void v32(int) = 0;
};

struct Sub4b8 {
  void sub_004BF5B0(int);
};

struct Mgr {
  bool sub_0055F0C0();
  void sub_00560E90(int);
};

struct Obj431 {
  void sub_00431110();
};

struct HUDElement2 {
  char p0[0x44];
  Ent44* p44;
  char p48[0x60 - 0x48];
  unsigned char b60;
  char p61[0xc8 - 0x61];
  int fc8;
  int fcc;
  char pd0[0x414 - 0xd0];
  int* p414;
  char p418[0x424 - 0x418];
  int f424;
  char p428[0x4b8 - 0x428];
  Sub4b8 s4b8;
  bool DeactivateElement(int);
  float sub_005B7140(int, int);
  bool sub_005A89E0(int arg);
};

bool HUDElement2::sub_005A89E0(int arg) {
  if (DeactivateElement(arg)) return true;
  Ent44* e = p44;
  b60 &= 0xfe;
  fcc = 6;
  fc8 = -1;
  e->v32(0);
  f424 = 0;
  s4b8.sub_004BF5B0(0);
  Mgr* m = (Mgr*)DAT_008251a8;
  if (m) {
    if (m->sub_0055F0C0()) m->sub_00560E90(0);
  }
  Con::evaluate(DAT_0074ee04, 0, 0, 0, -1);
  if (*p414 == 8) {
    Obj431* o = (Obj431*)sub_00430570(0xdd, sub_005B7140(4, 0));
    o->sub_00431110();
  }
  return false;
}

// ============================================================================
// [VERIFIED] IntimidationHUD::vfunc_37 (0x005BDB80, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Asks 0x193DE0 of the same object with its first two arguments and returns its true/false answer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BDB80.cpp --va 0x005BDB80 --bin pc --match 'vfunc_37@IntimidationHUD@'
// bin: pc
// va: 0x005BDB80
// what: Asks 0x193DE0 of the same object with its first two arguments and returns its true/false answer.
// how: twin
// unit: byte twin of xb 0x001A37F0 (xb_001A37F0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class IntimidationHUD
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
    virtual bool vfunc_37(int a1, int a2);
    bool sub_005A4580(int a1, int a2);
};

bool IntimidationHUD::vfunc_37(int a1, int a2)
{
    if (sub_005A4580(a1, a2)) {
        return true;
    }
    return false;
}

