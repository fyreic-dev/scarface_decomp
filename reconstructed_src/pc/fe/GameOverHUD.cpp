// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/GameOverHUD.cpp (15 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 15 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_46 (0x005A1410, 29 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Gets a value from the base routine, passes it with a fixed string to another routine, and returns it.
// ============================================================================
// bin: pc
// va: 0x005A1410
// what: Gets a value from the base routine, passes it with a fixed string to another routine, and returns it.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A1410.cpp --va 0x005A1410 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_46@GameOverHUD@@|vfunc_46@GameOverHUD@' --size 29

extern "C" char DAT_0074D6F0[];

class Base_005A1410 {
  public:
    int sub_005A4400();
    void sub_005A3C40(int, int);
};

class Class_005A1410 : public Base_005A1410 {
  public:
    int sub_005A1410();
};

int Class_005A1410::sub_005A1410() {
    int result = sub_005A4400();
    sub_005A3C40(result, (int)DAT_0074D6F0);
    return result;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_47 (0x005A1430, 73 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A1430
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A1430.cpp --va 0x005A1430 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_47@GameOverHUD@@|vfunc_47@GameOverHUD@' --size 73

// Same machine code as GameOverHUD::vfunc_47 (0x0018DFB0), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_47 (0x005A1430, 73 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
};

struct Unk_005A1430 {
    char pad_00[0x59];   /* off 0x0 */
    unsigned char unk59; /* off 0x59 */
};

extern "C" int DAT_00827508;

class GameOverHUD {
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
    virtual int vfunc_47();
    void sub_005A3C00();
    char m_pad04[0x8C];
    int m_Field90; // +0x90
    int m_Field94; // +0x94
};

int GameOverHUD::vfunc_47() {
    int value, ptr, result;

    value = m_Field90;
    if (m_Field90) {
        ((Object *)value)->vfunc_00(1);
        m_Field90 = 0;
    }
    ptr = m_Field94;
    if (m_Field94) {
        ((Object *)ptr)->vfunc_00(1);
        m_Field94 = 0;
    }
    sub_005A3C00();
    result = DAT_00827508;
    ((Unk_005A1430 *)result)->unk59 |= 128;
    return result;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_50 (0x005A1480, 30 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A1480
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A1480.cpp --va 0x005A1480 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_50@GameOverHUD@@|vfunc_50@GameOverHUD@' --size 30

// Same machine code as GameOverHUD::vfunc_50 (0x0018E000), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_50 (0x005A1480, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_004F1CD0(int);
};

extern "C" char DAT_0074D718[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_0049BE20(int);

class GameOverHUD {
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
};

void GameOverHUD::vfunc_50() {
    int value;

    value = DAT_00822C18;
    ((Object *)value)->sub_004F1CD0(sub_0049BE20((int)DAT_0074D718));
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_51 (0x005A14A0, 30 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A14A0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A14A0.cpp --va 0x005A14A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_51@GameOverHUD@@|vfunc_51@GameOverHUD@' --size 30

// Same machine code as GameOverHUD::vfunc_50 (0x0018E000), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_51 (0x005A14A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_004F1CD0(int);
};

extern "C" char DAT_0073DB90[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_0049BE20(int);

class GameOverHUD {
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
};

void GameOverHUD::vfunc_51() {
    int value;

    value = DAT_00822C18;
    ((Object *)value)->sub_004F1CD0(sub_0049BE20((int)DAT_0073DB90));
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_29 (0x005A14C0, 265 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A14C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A14C0.cpp --va 0x005A14C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@GameOverHUD@@|vfunc_29@GameOverHUD@' --size 265

// origin-tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_005A14C0 (PC 0x005A14C0, 265 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int, int, int);
    int sub_005A6CE0();
};

extern "C" char DAT_0072FC64[];
extern "C" char DAT_0074C928[];
extern "C" char DAT_0074D724[];
extern "C" char DAT_0074D730[];
extern "C" char DAT_0074D73C[];
extern "C" char DAT_0074D748[];
extern "C" char DAT_0074D758[];
extern "C" char DAT_0074D75C[];
extern "C" char DAT_0074D76C[];
extern "C" char DAT_0074D77C[];
extern "C" char DAT_0074D78C[];
extern "C" char DAT_0074D794[];
extern "C" char DAT_0074D7A0[];
extern "C" char DAT_0074D7AC[];
extern "C" int DAT_007D3F14;
extern "C" int __cdecl sub_00438F20(int);
extern "C" int __cdecl sub_0043CC30(int);
extern "C" int __cdecl sub_0043CE20(int, int);
extern "C" void __cdecl sub_005A3870(void);

class Class_005A14C0 {
  public:
    void sub_005A14C0();
    char m_pad00[0x6C];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
    int m_Field78; // +0x78
    int m_Field7C; // +0x7C
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
    int m_Field90; // +0x90
    int m_Field94; // +0x94
};

void Class_005A14C0::sub_005A14C0() {
    int value, ptr;

    sub_005A3870();
    value = sub_00438F20((int)DAT_0074D7AC);
    m_Field6C = value;
    value = sub_00438F20((int)DAT_0074D7A0);
    m_Field70 = value;
    value = sub_00438F20((int)DAT_0074D794);
    m_Field88 = value;
    value = sub_00438F20((int)DAT_0074D78C);
    m_Field8C = value;
    value = sub_00438F20((int)DAT_0074D77C);
    m_Field74 = value;
    value = sub_00438F20((int)DAT_0074D76C);
    m_Field78 = value;
    value = DAT_007D3F14;
    value = sub_0043CC30(value);
    ptr = value;
    value = sub_0043CE20(96, ptr);
    if (value) {
        value = ((Object *)value)->sub_005A6CE0();
    } else {
        value = 0;
    }
    m_Field90 = value;
    ((Object *)value)->vfunc_07((int)DAT_0074D75C, (int)DAT_0074C928, (int)DAT_0072FC64);
    value = sub_0043CE20(96, ptr);
    if (value) {
        value = ((Object *)value)->sub_005A6CE0();
    } else {
        value = 0;
    }
    m_Field94 = value;
    ((Object *)value)->vfunc_07((int)DAT_0074D748, (int)DAT_0072FC64, (int)DAT_0074D758);
    value = sub_00438F20((int)DAT_0074D73C);
    m_Field84 = value;
    value = sub_00438F20((int)DAT_0074D730);
    m_Field7C = value;
    value = sub_00438F20((int)DAT_0074D724);
    m_Field80 = value;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_35 (0x005A15D0, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably checks a condition and otherwise sends a state message to a related object, returning false.
// ============================================================================
// bin: pc
// va: 0x005A15D0
// what: Probably checks a condition and otherwise sends a state message to a related object, returning false.
// tool: claude-haiku
extern "C" void sub_00430570();

struct P {
    void sub_00430920();
    void sub_004309D0();
};

class Class_005A15D0
{
public:
    bool sub_005A15D0(int a1, int a2, int a3);
    bool sub_005A3AF0(int a, int b, int c);
};

bool Class_005A15D0::sub_005A15D0(int a1, int a2, int a3)
{
    if (sub_005A3AF0(a1, 0, 0)) return true;
    if ((unsigned char)a1) {
        char* p = this ? (char*)this + 0x64 : 0;
        void* o = ((void* (__stdcall*)(int, int, int))sub_00430570)(0xd3, (int)p, 1);
        ((P*)o)->sub_00430920();
        return false;
    }
    char* p = this ? (char*)this + 0x64 : 0;
    void* o = ((void* (__stdcall*)(int, int))sub_00430570)(0xd3, (int)p);
    ((P*)o)->sub_004309D0();
    return false;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_37 (0x005A1640, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameOverHUD::vfunc_37 (0x0018E1C0), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_37 (0x005A1640, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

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

class GameOverHUD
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
    bool sub_005A4580(int, int);
    char m_pad04[0x68];
    Field6C* m_Field6C; // +0x6C
};

bool GameOverHUD::vfunc_37(int a1, int a2)
{
    if (sub_005A4580(a1, a2)) {
        return true;
    }
    m_Field6C->vfunc_17(0);
    return false;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_42 (0x005A1670, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the negated boolean result of sub_0022D790 on the global object DAT_0049201C.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A1670.cpp --va 0x005A1670 --bin pc --match 'vfunc_42@GameOverHUD@@|vfunc_42@GameOverHUD@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005A1670
// what: Returns the negated boolean result of sub_0022D790 on the global object DAT_0049201C.
// how: twin
// unit: same source as xb 0x0018E1F0 (GameOverHUD::vfunc_42): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Gemini 4 Neon (the xb match), carried over by port_twins.py

struct GlobalObj_00822C18
{
    bool sub_004F1CA0();
};

extern "C" GlobalObj_00822C18* DAT_00822C18;

class GameOverHUD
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
    virtual unsigned char vfunc_42();
};

unsigned char GameOverHUD::vfunc_42()
{
    return !DAT_00822C18->sub_004F1CA0();
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_00 (0x005A1690, 103 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably handles one message code by unpacking three flag bits and, when a query passes, logging the value.
// ============================================================================
// bin: pc
// va: 0x005A1690
// what: Probably handles one message code by unpacking three flag bits and, when a query passes, logging the value.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A1690.cpp --va 0x005A1690 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@GameOverHUD@@|vfunc_00@GameOverHUD@' --size 103

extern "C" void* DAT_0072f200;
extern "C" char DAT_007fcbc8[];
extern "C" char DAT_0074d7bc[];
extern "C" int sub_00489B70(int a, int b, int c, int d);

struct Src_005A1690 {
    char pad0[8];
    volatile int m8;
};

struct Q_005A1690 {
    bool sub_005A42F0(int a, int b);
};

class Obj_005A1690 {
public:
    void sub_005A1690(int code, Src_005A1690* s);
    char pad0[0x44];
    unsigned char m44;
    char pad1[1];
    unsigned char m46;
    unsigned char m47;
};

void Obj_005A1690::sub_005A1690(int code, Src_005A1690* s) {
    if (code == (unsigned short)0xd3) {
        unsigned f = s->m8;
        m44 = (unsigned char)(f & 1);
        m46 = (unsigned char)((f >> 1) & 1);
        m47 = (unsigned char)((f >> 2) & 1);
        if (((Q_005A1690*)((char*)this - 0x64))->sub_005A42F0(1, 1)) {
            ((int (__cdecl*)(char*, const char*, int))DAT_0072f200)((char*)DAT_007fcbc8, (const char*)DAT_0074d7bc, (s->m8));
            sub_00489B70(0x32, (int)DAT_007fcbc8, 0, 0);
        }
    }
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_00 (0x005A1C20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_00 (0x005A1C20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827E24[];

class GameOverHUD
{
public:
    virtual void* vfunc_00();
};

void* GameOverHUD::vfunc_00()
{
    return DAT_00827E24;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_54 (0x005A1CC0, 780 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances an active sequence through camera setup, timed waits, child updates, notifications, and a final manager flag reset.
// ============================================================================
// bin: pc
// va: 0x005A1CC0
// what: Advances an active sequence through camera setup, timed waits, child updates, notifications, and a final manager flag reset.
// tool: gpt-6.1-sol
// how: read

struct Upd { char pad[0xc]; float dt; };

struct IFace {
    virtual void v0(); virtual void v1(void*); virtual bool v2(); virtual void v3();
    virtual void v4(void*); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(int); virtual void v18(); virtual void v19();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(int, int);
};

struct Mgr  { bool sub_00572C90(); };
struct Mgr2 { void* sub_0055EFB0(); };
struct Mgr3 { bool sub_00562440(); };
struct Mgr4 { void sub_004366C0(int, int); };
struct Mgr5 { int sub_00430580(); };
struct Con { static void evaluate(int, int, int, int, int); };

extern "C" void __stdcall sub_005A3990(void*);
extern "C" bool sub_00492080(int, int);
extern "C" int __stdcall sub_00430570(int, int);
extern "C" void* DAT_00827508;
extern float DAT_00763e28;
extern float DAT_0072f990;
extern void* DAT_00825a78;
extern void* DAT_008251a8;
extern void* DAT_0080ac04;
extern int DAT_0074d954;
extern int DAT_0074d920;
extern int DAT_007396a8;
extern int DAT_0074d938;

struct Self {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(int, int);

    char p4[0x5c];
    unsigned char f60;
    char p61[7];
    int f68;
    IFace* f6c;
    char p70[0x20];
    IFace* f90;
    IFace* f94;
    float f98;
    char p9c[0xe];
    unsigned char faa;

    void sub_005A19E0();
    void sub_005A1730();
    void sub_005A1A20();
    void sub_005A1AC0();
    void sub_005A1B00();
    void sub_005A1B40();
    void sub_005A1940(int);
    void sub_005A1CC0(Upd* u);
};

void Self::sub_005A1CC0(Upd* u)
{
    if (!(f60 & 1)) return;
    sub_005A3990(u);
    if (f90) f90->v1(u);
    if (f94) f94->v1(u);
    void* g = DAT_008251a8;
    if (f68 >= 2 && g) {
        void* o = ((Mgr2*)g)->sub_0055EFB0();
        if (((Mgr3*)o)->sub_00562440()) {
            ((Mgr4*)DAT_0080ac04)->sub_004366C0(1, (int)&DAT_0074d954);
        }
    }
    switch (f68) {
    case 0:
        if (faa) { f98 = 9.0f; } else { sub_005A1730(); }
        f68 = 1;
        return;
    case 1:
        f98 = f98 + u->dt;
        if (!(((Mgr*)DAT_00825a78)->sub_00572C90() || f98 > DAT_00763e28)) return;
        f68 = 2;
        f98 = 0.0f;
        Con::evaluate((int)&DAT_007396a8, 0, 0, 0, -1);
        Con::evaluate((int)&DAT_0074d938, 0, 0, 0, -1);
        return;
    case 2:
        f6c->v17(1);
        f68 = sub_00492080((int)&DAT_0074d920, 0) ? 9 : 3;
        f90->v4(0);
        f94->v4(0);
        return;
    case 3: {
        int r = ((Mgr5*)sub_00430570(0x18, 0))->sub_00430580();
        if (r != -1) { sub_005A1940(r); f68 = 4; return; }
        else {f68 = 6; return;}
    }
    case 4:
        if (f90->v2()) return;
        if (f94->v2()) return;
        f68 = 5;
        return;
    case 5:
        f98 = f98 + u->dt;
        if (!(f98 > DAT_0072f990)) return;
        sub_005A19E0();
        f68 = 6;
        f98 = 0.0f;
        f90->v4(0);
        f94->v4(0);
        return;
    case 6:
        sub_005A1A20();
        f68 = 7;
        return;
    case 7:
        if (f90->v2()) return;
        if (f94->v2()) return;
        f68 = 8;
        return;
    case 8:
        f98 = f98 + u->dt;
        if (!(f98 > DAT_0072f990)) return;
        sub_005A1AC0();
        f68 = 9;
        f98 = 0.0f;
        return;
    case 9:
        sub_005A1B00();
        f68 = 10;
        return;
    case 10:return;
    case 11:
        ((unsigned char*)DAT_00827508)[0x59] &= 0x7f;
        sub_005A1B40();
        s36(0, 1);
        return;
    default:
        return;
    }
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_44 (0x005A1FD0, 534 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes an activated interface by hiding controls, recording counters, updating shared state, and starting its display sequence.
// ============================================================================
// bin: pc
// va: 0x005A1FD0
// what: Initializes an activated interface by hiding controls, recording counters, updating shared state, and starting its display sequence.
// tool: gpt-6.1-sol
// how: read

struct VA { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(bool a); };
struct VB { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(int a, int b); };
struct VC { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(const char* s, int a, int b); };

struct Field04_005A6BF0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(bool a); };
struct Class_005A6BF0 { char m_pad00[4]; Field04_005A6BF0* m_Field04; void sub_005A6BF0(int a1); };

struct Obj { int sub_00430580(int, int); void sub_004310C0(int, int, int); };
struct Mgr { void sub_005D7DB0(int); void sub_005A5B60(int, int); };
struct Mgr2 { void sub_004366C0(int, const char*); };
struct Con { static int evaluate(const char*, int, int, int, int); };

extern "C" Mgr* DAT_00829E88;
extern "C" Mgr* DAT_00827508;
extern "C" Mgr2* DAT_0080AC04;
extern "C" int DAT_008251AC;
extern "C" const char DAT_0074D9D4[];
extern "C" const char DAT_0074D9E0[];
extern "C" const char DAT_0074D9BC[];
extern "C" const char DAT_0074D9AC[];
extern "C" const char DAT_0074D98C[];
extern "C" Obj* __cdecl sub_00430570();
extern "C" int __cdecl sub_0049BE20(const char*);
extern "C" int __cdecl sub_0049BF00(int, int, int, int, int);
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int);
extern "C" void __cdecl sub_004F2510(unsigned char a);

struct HUDElement2 {
    bool ActivateElement(int a);
    char pad_04[0x60];
    unsigned char m60;
    char pad_61[7];
    int m68;
    VA* m6c;
    VA* m70;
    VA* m74;
    VA* m78;
    VA* m7c;
    VA* m80;
    VC* m84;
    VA* m88;
    VA* m8c;
    Class_005A6BF0* m90;
    Class_005A6BF0* m94;
    char pad_98[4];
    int m9c;
    int ma0;
    int ma4;
    bool ma8;
    unsigned char ma9;
    unsigned char maa;
    void sub_005A1860(bool a);
    bool sub_005A1FD0(int a);
};

bool HUDElement2::sub_005A1FD0(int a)
{
    if (this->ActivateElement(a)) return true;
    if (m6c) m6c->v17(0);
    m74->v17(0);
    m90->sub_005A6BF0(0);
    m78->v17(0);
    m94->sub_005A6BF0(0);
    m70->v17(0);
    m74->v17(0);
    m90->sub_005A6BF0(0);
    m78->v17(0);
    m94->sub_005A6BF0(0);
    m88->v17(0);
    m8c->v17(0);
    m7c->v17(0);
    m80->v17(0);
    DAT_00829E88->sub_005D7DB0(-1);
    DAT_00827508->sub_005A5B60(0x46, 0);
    Obj* edi = sub_00430570();
    int r = edi->sub_00430580(0xe, 0);
    m9c = r;
    r = edi->sub_00430580(0x12, 0);
    ma0 = r;
    r = edi->sub_00430580(0x16, 0);
    ma4 = r;
    edi->sub_004310C0(0x24, edi->sub_00430580(0x24, 0) + 1, 0);
    ma9 = 0;
    m68 = 0;
    Con::evaluate(DAT_0074D9E0, 0, 0, 0, -1);
    sub_0049BF00(sub_0049BE20(DAT_0074D9D4), 0x1f4, 0, 3, 0);
    if (m7c) m7c->v17(ma8);
    if (ma8) {
        if (IsNonEmptyNonExcludedName(Con::evaluate(DAT_0074D9BC, 0, 0, 0, -1)))
            m84->v39(DAT_0074D9AC, 0, 0);
    }
    if (!maa) DAT_0080AC04->sub_004366C0(0, DAT_0074D98C);
    m60 |= 1;
    if (DAT_008251AC != 0) maa = 0;
    sub_004F2510(1);
    this->sub_005A1860(true);
    sub_004F2510(1);
    return false;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_45 (0x005A21F0, 289 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably closes a HUD mode with cleanup and console commands, returning early if a HUD element handles the request first.
// ============================================================================
// bin: pc
// va: 0x005A21F0
// what: Probably closes a HUD mode with cleanup and console commands, returning early if a HUD element handles the request first.
// how: read
// tool: gpt-6.1-sol
struct HUDElement2 {bool DeactivateElement(int);};
struct Controller {void sub_0055F490(int,int,int);bool sub_0055F0C0();void sub_00560E90(int);};
struct Manager {void sub_004366C0(int,const char*);};
struct HUD {void sub_005A5B60(int,int);};
struct Item {void sub_00431160();};
extern "C" int DAT_008251AC;
extern "C" Controller* DAT_008251A8;
extern "C" Manager* DAT_0080AC04;
extern "C" HUD* DAT_00827508;
extern "C" char DAT_0074DA50[],DAT_0074D9D4[],DAT_0074DA30[],DAT_0073DD80[],DAT_0074DA10[],DAT_0074D9FC[];
extern "C" int __cdecl sub_0049BE20(const char*);
extern "C" void __cdecl sub_0049B6A0(int,int,int,int);
extern "C" Item* __stdcall sub_00430570(int,int,int);
extern "C" void __cdecl sub_004F3940(int,int,int,int);
namespace Con {void __cdecl evaluate(const char*,int,int,int,int);}
struct Owner {char pad[0x60];unsigned char flags;char pad2[0x48];bool a9;char pad3;bool ab;bool sub_005A21F0(int);};
bool Owner::sub_005A21F0(int a) {
if(((HUDElement2*)this)->DeactivateElement(a))return true;
if(DAT_008251AC)DAT_008251A8->sub_0055F490(0,0,0);
flags&=0xfe;
DAT_0080AC04->sub_004366C0(0,DAT_0074DA50);
Controller* ctl=DAT_008251A8;
if(ctl && ctl->sub_0055F0C0())ctl->sub_00560E90(0);
sub_0049B6A0(sub_0049BE20(DAT_0074D9D4),500,0,0);
DAT_00827508->sub_005A5B60(0x46,1);
sub_00430570(0xcf,0,0)->sub_00431160();
sub_004F3940(0,0,0,1);
Con::evaluate(DAT_0074DA30,0,0,0,-1);
if(ab)Con::evaluate(DAT_0073DD80,0,0,0,-1);
if(a9)Con::evaluate(DAT_0074DA10,0,0,0,-1);
else Con::evaluate(DAT_0074D9FC,0,0,0,-1);
return false;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_01 (0x005A2320, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_01 (0x005A2320, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A1C30(void);
extern "C" void __cdecl sub_0043CE70(int);

class GameOverHUD
{
public:
    virtual void vfunc_00();
    virtual GameOverHUD* vfunc_01(int a1);
};

GameOverHUD* GameOverHUD::vfunc_01(int a1)
{
    sub_005A1C30();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_04 (0x005A38A0, 99 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A38A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A38A0.cpp --va 0x005A38A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@GameOverHUD@@|vfunc_04@GameOverHUD@' --size 99

// Same machine code as GameOverHUD::vfunc_04 (0x00193190), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_04 (0x005A38A0, 99 bytes)
struct Object {
    int sub_005A50D0(int);
    void sub_005A5AE0(int, int, int);
};

extern "C" int DAT_00827508;
extern "C" void __stdcall sub_004444D0(int);

class GameOverHUD {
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
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual int vfunc_39();
    virtual bool vfunc_40();
    int sub_00673C00();
    char m_pad04[0x44];
    int m_Field48; // +0x48
};

void GameOverHUD::vfunc_04(int arg0) {
    int obj;
    int obj2;

    sub_004444D0(arg0);
    if (!vfunc_40()) {
        vfunc_29();
    }
    if ((unsigned char)arg0) {
        obj = DAT_00827508;
        m_Field48 = ((Object *)obj)->sub_005A50D0(sub_00673C00());
        obj2 = DAT_00827508;
        ((Object *)obj2)->sub_005A5AE0(m_Field48, (int)this, vfunc_39());
    }
}

