// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/GameOverHUD.cpp (13 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 13 of 15 functions matched (86.67%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_46 (0x005A1410, 29 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Gets a value from the base routine, passes it with a fixed string to another routine, and returns it.
// ============================================================================
// bin: pc
// va: 0x005A1410
// what: Gets a value from the base routine, passes it with a fixed string to another routine, and returns it.
// tool: claude-haiku
// verify: python portal/verify.py reports/to_submit/pc_005A1410.cpp --va 0x005A1410 --bin pc --match 'sub_005A1410'
// bin: pc
// va: 0x005A1410

extern "C" char DAT_0074D6F0[];

class Base_005A1410
{
public:
    int sub_005A4400();
    void sub_005A3C40(int, int);
};

class Class_005A1410 : public Base_005A1410
{
public:
    int sub_005A1410();
};

int Class_005A1410::sub_005A1410()
{
    int t1 = sub_005A4400();
    sub_005A3C40(t1, (int)DAT_0074D6F0);
    return t1;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_47 (0x005A1430, 73 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameOverHUD::vfunc_47 (0x0018DFB0), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_47 (0x005A1430, 73 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00(int);
};

extern "C" int DAT_00827508;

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

int GameOverHUD::vfunc_47()
{
    int t1, t3, t6;

    t1 = m_Field90;
    if (m_Field90) {
        ((Object*)t1)->vfunc_00(1);
        m_Field90 = 0;
    }
    t3 = m_Field94;
    if (m_Field94) {
        ((Object*)t3)->vfunc_00(1);
        m_Field94 = 0;
    }
    sub_005A3C00();
    t6 = DAT_00827508;
    *(unsigned char*)(DAT_00827508 + 89) |= 128;
    return t6;
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_50 (0x005A1480, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameOverHUD::vfunc_50 (0x0018E000), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_50 (0x005A1480, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004F1CD0(int);
};

extern "C" char DAT_0074D718[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_0049BE20(int);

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

void GameOverHUD::vfunc_50()
{
    int t1;

    t1 = DAT_00822C18;
    ((Object*)t1)->sub_004F1CD0(sub_0049BE20((int)DAT_0074D718));
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_51 (0x005A14A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameOverHUD::vfunc_50 (0x0018E000), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_51 (0x005A14A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004F1CD0(int);
};

extern "C" char DAT_0073DB90[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_0049BE20(int);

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

void GameOverHUD::vfunc_51()
{
    int t1;

    t1 = DAT_00822C18;
    ((Object*)t1)->sub_004F1CD0(sub_0049BE20((int)DAT_0073DB90));
}

// ============================================================================
// [VERIFIED] GameOverHUD::vfunc_29 (0x005A14C0, 265 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A14C0
// tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_005A14C0 (PC 0x005A14C0, 265 bytes)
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

class Class_005A14C0
{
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

void Class_005A14C0::sub_005A14C0()
{
    int r_eax, r_edi;

    sub_005A3870();
    r_eax = sub_00438F20((int)DAT_0074D7AC);
    m_Field6C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D7A0);
    m_Field70 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D794);
    m_Field88 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D78C);
    m_Field8C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D77C);
    m_Field74 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D76C);
    m_Field78 = r_eax;
    r_eax = DAT_007D3F14;
    r_eax = sub_0043CC30(r_eax);
    r_edi = r_eax;
    r_eax = sub_0043CE20(96, r_edi);
    if (r_eax) {
        r_eax = ((Object*)r_eax)->sub_005A6CE0();
    } else {
        r_eax = 0;
    }
    m_Field90 = r_eax;
    ((Object*)r_eax)->vfunc_07((int)DAT_0074D75C, (int)DAT_0074C928, (int)DAT_0072FC64);
    r_eax = sub_0043CE20(96, r_edi);
    if (r_eax) {
        r_eax = ((Object*)r_eax)->sub_005A6CE0();
    } else {
        r_eax = 0;
    }
    m_Field94 = r_eax;
    ((Object*)r_eax)->vfunc_07((int)DAT_0074D748, (int)DAT_0072FC64, (int)DAT_0074D758);
    r_eax = sub_00438F20((int)DAT_0074D73C);
    m_Field84 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D730);
    m_Field7C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D724);
    m_Field80 = r_eax;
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
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably handles one message code by unpacking three flag bits and, when a query passes, logging the value.
// ============================================================================
// bin: pc
// va: 0x005A1690
// what: Probably handles one message code by unpacking three flag bits and, when a query passes, logging the value.
// tool: model not recorded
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
        register unsigned f = s->m8;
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
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameOverHUD::vfunc_04 (0x00193190), which was matched first;
// its addresses and names were swapped for this function's.
// GameOverHUD::vfunc_04 (0x005A38A0, 99 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_005A50D0(int);
    void sub_005A5AE0(int, int, int);
};

extern "C" int DAT_00827508;
extern "C" void __stdcall sub_004444D0(int);

class GameOverHUD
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

void GameOverHUD::vfunc_04(int a1)
{
    int t5, t9;

    sub_004444D0(a1);
    if (!vfunc_40()) {
        vfunc_29();
    }
    if ((unsigned char)a1) {
        t5 = DAT_00827508;
        m_Field48 = ((Object*)t5)->sub_005A50D0(sub_00673C00());
        t9 = DAT_00827508;
        ((Object*)t9)->sub_005A5AE0(m_Field48, (int)this, vfunc_39());
    }
}

