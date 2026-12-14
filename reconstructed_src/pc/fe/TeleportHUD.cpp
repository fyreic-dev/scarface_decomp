// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/TeleportHUD.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_45 (0x005B5800, 70 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B5800
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// TeleportHUD::vfunc_45 (PC 0x005B5800, 70 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_00822C1D;
extern "C" bool __stdcall sub_005A44F0(int);

class TeleportHUD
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
    virtual bool vfunc_45(int a1);
    void sub_005B2690();
    void sub_005B56F0();
    char m_pad04[0x84];
    int m_Field88; // +0x88
};

bool TeleportHUD::vfunc_45(int a1)
{
    if (sub_005A44F0(a1)) {
        return true;
    }
    DAT_00822C1D = false;
    vfunc_34();
    sub_005B2690();
    sub_005B56F0();
    m_Field88 = -1;
    return false;
}

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_00 (0x005C1CF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// TeleportHUD::vfunc_00 (0x005C1CF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008286BC[];

class TeleportHUD
{
public:
    virtual void* vfunc_00();
};

void* TeleportHUD::vfunc_00()
{
    return DAT_008286BC;
}

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_29 (0x005C1D00, 49 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a helper object from game data and runs its setup routine.
// ============================================================================
// bin: pc
// va: 0x005C1D00
// what: Creates a helper object from game data and runs its setup routine.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C1D00.cpp --va 0x005C1D00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@TeleportHUD@@|vfunc_29@TeleportHUD@' --size 49

// Same machine code as sub_001955F0 (0x001955F0), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005C1D00 (0x005C1D00, 49 bytes)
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
    virtual void vfunc_29(int);
};

extern "C" char DAT_00752B78[];
extern "C" char DAT_00752B88[];
extern "C" void __cdecl sub_005A3870(void);
extern "C" int __cdecl sub_00438F20(int);

class Class_005C1D00
{
public:
    void sub_005C1D00();
    char m_pad00[0x74];
    int m_Field74; // +0x74
    Field78* m_Field78; // +0x78
};

void Class_005C1D00::sub_005C1D00()
{
    Field78* ptr;

    sub_005A3870();
    m_Field78 = (Field78*)sub_00438F20((int)DAT_00752B88);
    m_Field74 = sub_00438F20((int)DAT_00752B78);
    ptr = m_Field78;
    m_Field78->vfunc_29(0);
}

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_00 (0x005C1D40, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as TeleportHUD::vfunc_00 (0x001C1C00), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C1D40
// what: On event 223, tells the teleport HUD to update.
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

extern "C" void __fastcall sub_005C1D40(char* value, int unused, int value2, int value3)
{
    if (value2 == 223) {
        value3 = 1;
        value2 = 1;
        ((VObject*)((int)value + -100))->Unk_24(value2, value3);
        return;
    }
    return;
}

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_35 (0x005C1D70, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Starts or stops a helper object of fixed type for this entity based on the flag, if the base check fails.
// ============================================================================
// bin: pc
// va: 0x005C1D70
// what: Starts or stops a helper object of fixed type for this entity based on the flag, if the base check fails.
// tool: claude-haiku
extern "C" void sub_00430570();

struct Obj2 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj {
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005C1D70(int a1, int a2, int a3);
};

bool Obj::sub_005C1D70(int a1, int a2, int a3) {
  if (this->sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    char* x = (this != 0) ? ((char*)this + 0x64) : 0;
    Obj2* r = (Obj2*)((int (__stdcall*)(int, int, int))sub_00430570)(0xdf, (int)x, 0);
    r->sub_00430920();
    return false;
  }
  char* x = (this != 0) ? ((char*)this + 0x64) : 0;
  Obj2* r = (Obj2*)((int (__stdcall*)(int, int))sub_00430570)(0xdf, (int)x);
  r->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_36 (0x005C1DE0, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Shows or hides the teleport screen.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C1DE0.cpp --va 0x005C1DE0 --bin pc --match '?sub_005C1DE0@'
// bin: pc
// va: 0x005C1DE0
// what: Shows or hides the teleport screen.
// how: clean room, written from docs/cleanroom/SPEC-051-hud-members-weapons-timer-trackables-and-dialogs.md section 4
// tool: claude-opus-5-5

struct Class_005C1DE0_Player
{
    char m_pad00[0x59];
    unsigned char m_Bits0 : 5;
    unsigned char m_Teleporting : 1;    // +0x59 bit 5
    unsigned char m_Bits6 : 2;
};
extern Class_005C1DE0_Player* DAT_00827508;

class CalloutHUD
{
public:
    void sub_005D7DB0(int a1);
    char m_pad00[0x60];
    unsigned char m_Bits0 : 3;
    unsigned char m_Shown : 1;          // +0x60 bit 3
};
extern CalloutHUD* DAT_00829E88;        // the callout HUD
extern bool DAT_00822C1D;

class HUDElement2
{
public:
    bool sub_005A42F0(bool show, int x);    // slot 36
};

class TeleportHUD : public HUDElement2
{
public:
    bool sub_005C1DE0(bool show, int x);
};

bool TeleportHUD::sub_005C1DE0(bool show, int x)
{
    if (show) {
        DAT_00827508->m_Teleporting = show;
        if (DAT_00829E88 && DAT_00829E88->m_Shown)
            DAT_00829E88->sub_005D7DB0(-1);
        DAT_00822C1D = true;
    }
    return HUDElement2::sub_005A42F0(show, x) ? true : false;
}

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_48 (0x005C1E40, 49 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C1E40
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C1E40.cpp --va 0x005C1E40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_48@TeleportHUD@@|vfunc_48@TeleportHUD@' --size 49

// Same machine code as TeleportHUD::vfunc_48 (0x001C1D00), which was matched first;
// its addresses and names were swapped for this function's.
// TeleportHUD::vfunc_48 (0x005C1E40, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00752B98[];
extern "C" int DAT_00827514;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_005A3C60(void);

class TeleportHUD {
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
    virtual int vfunc_48();
    char m_pad04[0x6C];
    int m_Field70; // +0x70
    char m_pad74[0x18];
    int m_Field8C; // +0x8C
};

int TeleportHUD::vfunc_48() {
    int result;

    sub_005A3C60();
    sub_004922D0((int)DAT_00752B98, 0, 0, 0, -1);
    result = DAT_00827514;
    m_Field8C = DAT_00827514;
    m_Field70 = 1;
    return result;
}

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_54 (0x005C1E80, 82 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C1E80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C1E80.cpp --va 0x005C1E80 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_54@TeleportHUD@@|vfunc_54@TeleportHUD@' --size 82

// unit: same source as xb 0x001C1D40 (TeleportHUD::vfunc_54): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// TeleportHUD::vfunc_54 (0x001C1D40, 83 bytes)

struct Field8C
{
    bool sub_005A9840(int);
};

struct FieldA4
{
    void sub_0043B870(int);
};

class TeleportHUD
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
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54(int a1);
    void sub_005B08F0();
    void sub_005B27F0();
    char m_pad04[0x6C];
    int m_Field70; // +0x70
    char m_pad74[0x18];
    Field8C* m_Field8C; // +0x8C
    char m_pad90[0x10];
    bool m_FieldA0; // +0xA0
    char m_padA1[0x3];
    FieldA4* m_FieldA4; // +0xA4
};

void TeleportHUD::vfunc_54(int a1)
{
    if (m_FieldA4) {
        m_FieldA4->sub_0043B870(0);
    }
    sub_005B08F0();
    if (m_Field8C && !m_Field8C->sub_005A9840(0)) {
        sub_005B27F0();
        if (m_FieldA0) {
            m_Field70 = 2;
            m_FieldA0 = false;
        }
    }
}

// ============================================================================
// [VERIFIED] TeleportHUD::vfunc_01 (0x005C1F80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TeleportHUD::vfunc_01 (0x005C1F80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C1C90(void);
extern "C" void __cdecl sub_0043CE70(int);

class TeleportHUD
{
public:
    virtual void vfunc_00();
    virtual TeleportHUD* vfunc_01(int a1);
};

TeleportHUD* TeleportHUD::vfunc_01(int a1)
{
    sub_005C1C90();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

