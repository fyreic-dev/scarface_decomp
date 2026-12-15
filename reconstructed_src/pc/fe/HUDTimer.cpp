// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDTimer.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 12 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_29 (0x005CEA20, 65 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up four named values from game data and stores them into fields of this object.
// ============================================================================
// bin: pc
// va: 0x005CEA20
// what: Looks up four named values from game data and stores them into fields of this object.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001A5C30 (0x001A5C30), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005CEA20 (0x005CEA20, 65 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00755130[];
extern "C" char DAT_0075513C[];
extern "C" char DAT_00755148[];
extern "C" char DAT_00755158[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_005A3870(void);

class Class_005CEA20
{
public:
    void sub_005CEA20();
    char m_pad00[0x68];
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
};

void Class_005CEA20::sub_005CEA20()
{
    sub_005A3870();
    m_Field68 = sub_00438F20((int)DAT_00755158);
    m_Field6C = sub_00438F20((int)DAT_00755148);
    m_Field70 = sub_00438F20((int)DAT_0075513C);
    m_Field74 = sub_00438F20((int)DAT_00755130);
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_04 (0x005CEA70, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTimer::vfunc_04 (0x001A2110), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTimer::vfunc_04 (0x005CEA70, 47 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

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

extern "C" void __stdcall sub_005A38A0(int);

class HUDTimer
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
    char m_pad04[0x6C];
    Field70* m_Field70; // +0x70
    Field74* m_Field74; // +0x74
};

void HUDTimer::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    vfunc_29();
    m_Field70->vfunc_17(0);
    a1 = 0;
    m_Field74->vfunc_17(a1);
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_30 (0x005CEAA0, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CEAA0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CEAA0.cpp --va 0x005CEAA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@HUDTimer@@|vfunc_30@HUDTimer@' --size 25

// Same machine code as HUDTimer::vfunc_30 (0x001A2140), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTimer::vfunc_30 (0x005CEAA0, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_005A3A80(int);

class HUDTimer {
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
    virtual void vfunc_30(int a1);
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

void HUDTimer::vfunc_30(int a1) {
    m_Field80 = *(int *)(*(int *)(a1 + 4) + 8);
    sub_005A3A80(a1);
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_31 (0x005CEAC0, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably looks up an object, writes a stored field into it, and saves the pointer before a follow-up call.
// ============================================================================
// bin: pc
// va: 0x005CEAC0
// what: Probably looks up an object, writes a stored field into it, and saves the pointer before a follow-up call.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
extern "C" int __cdecl sub_0043CE20(int, int);

struct Obj_005CEAC0
{
    int sub_005CE9F0();
};

class Class_005CEAC0
{
public:
    void sub_005CEAC0();
    void sub_005A40D0();
    char m_pad00[0x4C];
    int m_Field4C;
    char m_pad50[0x30];
    int m_Field80;
};

void Class_005CEAC0::sub_005CEAC0()
{
    int r = sub_0043CE20(12, 7);
    int* p;
    if (r) {
        p = (int*)((Obj_005CEAC0*)r)->sub_005CE9F0();
    } else {
        p = (int*)0;
    }
    p[2] = m_Field80;
    m_Field4C = (int)p;
    sub_005A40D0();
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_35 (0x005CEB10, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Starts or stops a helper object on this entity based on the flag, returning early if the base check passes.
// ============================================================================
// bin: pc
// va: 0x005CEB10
// what: Starts or stops a helper object on this entity based on the flag, returning early if the base check passes.
// tool: claude-haiku
extern "C" void sub_00430570(void);

struct R {
    void sub_00430920(void);
    void sub_004309D0(void);
};

struct Self {
    char pad00[0x64];
    bool sub_005A3AF0(int a, int b, int c);
    bool sub_005CEB10(int a1, int a2, int a3);
};

bool Self::sub_005CEB10(int a1, int a2, int a3) {
    if (sub_005A3AF0(a1, 0, 0)) {
        return true;
    }
    if ((unsigned char)a1 != 0) {
        void* q = this ? (void*)((char*)this + 0x64) : 0;
        R* r = (R*)((void* (__stdcall*)(int, int, int))sub_00430570)(0x9c, (int)q, 1);
        r->sub_00430920();
        return false;
    }
    void* q2 = this ? (void*)((char*)this + 0x64) : 0;
    R* r2 = (R*)((void* (__stdcall*)(int, int))sub_00430570)(0x9c, (int)q2);
    r2->sub_004309D0();
    return false;
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_37 (0x005CEB80, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTimer::vfunc_37 (0x001A2220), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTimer::vfunc_37 (0x005CEB80, 55 bytes)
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

extern "C" bool __stdcall sub_005A4580(int, int);

class HUDTimer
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
    void sub_005A3D90(int, int);
    char m_pad04[0x64];
    int m_Field68; // +0x68
    Field6C* m_Field6C; // +0x6C
};

bool HUDTimer::vfunc_37(int a1, int a2)
{
    if (sub_005A4580(a1, 0)) {
        return true;
    }
    sub_005A3D90(m_Field68, a1);
    m_Field6C->vfunc_17(a1);
    return false;
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_45 (0x005CEBC0, 178 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CEBC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CEBC0.cpp --va 0x005CEBC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@HUDTimer@@|vfunc_45@HUDTimer@' --size 178

// Same machine code as HUDTimer::vfunc_45 (0x001A2260), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTimer::vfunc_45 (0x005CEBC0, 178 bytes)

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
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35(int, int);
};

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
    virtual void vfunc_33(int, int);
    void sub_0055C110();
};

extern "C" char DAT_00755168[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_004A4500(int);
extern "C" bool __stdcall sub_005A44F0(int);

class HUDTimer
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
    char m_pad04[0x68];
    Field6C* m_Field6C; // +0x6C
    char m_pad70[0xC];
    int m_Field7C; // +0x7C
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
    int m_Field90; // +0x90
};

bool HUDTimer::vfunc_45(int a1)
{
    int zero;
    Field6C* obj;
    int value;
    Object* item;

    if (sub_005A44F0(a1)) {
        return true;
    }
    zero = 0;
    obj = m_Field6C;
    m_Field7C = 0;
    m_Field80 = 0;
    m_Field90 = 0;
    ((Object*)obj)->vfunc_33(265, 120);
    m_Field6C->vfunc_35(100, 64);
    value = m_Field8C;
    if (value) {
        sub_0043CE70(value);
        m_Field8C = 0;
    }
    value = m_Field88;
    if (value != zero) {
        sub_0043CE70(value);
        m_Field88 = zero;
    }
    item = (Object*)m_Field84;
    if (m_Field84 != zero) {
        item->sub_0055C110();
        sub_0043CE70((int)item);
        m_Field84 = zero;
    }
    sub_004A4500((int)DAT_00755168);
    return false;
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_00 (0x005CEF40, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTimer::vfunc_00 (0x005CEF40, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008296E8[];

class HUDTimer
{
public:
    virtual void* vfunc_00();
};

void* HUDTimer::vfunc_00()
{
    return DAT_008296E8;
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_44 (0x005CF000, 299 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTimer::vfunc_44 (0x001A2670), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005CF000
// what: Activates the timer HUD: reads the timer's type and settings from the HUD value store and sets up its elements and starting time.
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
    virtual void Unk_1F(int, int, int);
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
    virtual void Unk_1D(int);
};
struct VObject3 {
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
    virtual void Unk_11(int);
};
struct VObject4 {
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
    virtual void Unk_11(int);
};

struct C_00430570 { int sub_00430570(); int sub_00430570(unsigned int, unsigned int); };
extern "C" int __stdcall sub_00430570(unsigned int, unsigned int);
struct C_00430580 { int sub_00430580(); int sub_00430580(unsigned int, unsigned int); };
struct C_005A3D20 { int sub_005A3D20(unsigned int); };
struct C_005ced60 { void sub_005CED60(unsigned int); };
struct C_005cede0 { int sub_005CEDE0(); };

extern "C" bool __fastcall sub_005CF000(char* value, int unused, int value2)
{
    int ptr2;
    int value4;
    int value5;
    int value6;
    int ptr = (int)((C_00430570*)(int)value)->sub_00430570();
    int value3 = (int)((C_00430580*)ptr)->sub_00430580((unsigned int)156, (unsigned int)0);
    *(int*)((char*)(int)value + 0x90) = value3;
    if (value3 != 0) {
        if ((unsigned char)(int)((C_005A3D20*)(int)value)->sub_005A3D20((unsigned int)value2) != 0) {
            return (bool)true;
        }
        ((VObject*)*(int*)((char*)(int)value + 0x70))->Unk_1F(0, 0, 0);
        ((VObject2*)*(int*)((char*)(int)value + 0x70))->Unk_1D(200);
        ((VObject3*)*(int*)((char*)(int)value + 0x70))->Unk_11(0);
        ((VObject4*)*(int*)((char*)(int)value + 0x74))->Unk_11(0);
        value3 = (int)((C_00430580*)ptr)->sub_00430580((unsigned int)157, (unsigned int)0);
        ptr2 = *(int*)((char*)(int)value + 0x90);
        *(int*)((char*)(int)value + 0x94) = value3;
        if (ptr2 == 2 || ptr2 == 1) {
            if (value3 == 1) {
                value4 = (int)((C_00430580*)(int)((C_00430570*)ptr2)->sub_00430570((unsigned int)159, (unsigned int)0))->sub_00430580();
                *(int*)((char*)(int)value + 0x7c) = value4;
                if (value4 == 0) {
                    *(int*)((char*)(int)value + 0x7c) = (int)((C_00430580*)(int)sub_00430570(158, value4))->sub_00430580();
                    *(int*)((char*)(int)value + 0x80) = 0;
                }
            } else if (value3 == 0) {
                value5 = (int)((C_00430580*)(int)((C_00430570*)ptr2)->sub_00430570((unsigned int)159, (unsigned int)value3))->sub_00430580();
                *(int*)((char*)(int)value + 0x7c) = value5;
                if (value5 == 0) {
                    *(int*)((char*)(int)value + 0x80) = (int)((C_00430580*)(int)sub_00430570(158, value5))->sub_00430580();
                }
            }
            value6 = *(int*)((char*)(int)value + 0x7c);
            *(unsigned char*)((char*)(int)value + 0x79) = 0;
            *(unsigned char*)((char*)(int)value + 0x7a) = 0;
            ((C_005ced60*)(int)value)->sub_005CED60((unsigned int)value6);
            value3 = (int)((C_005cede0*)(int)value)->sub_005CEDE0();
        }
    }
    return (bool)false;
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_00 (0x005CF130, 29 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTimer::vfunc_00 (0x001A27A0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTimer::vfunc_00 (0x005CF130, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005CEC80(int);
};

class HUDTimer
{
public:
    virtual void vfunc_00(int a1, int a2);
};

void HUDTimer::vfunc_00(int a1, int a2)
{
    if (a1 == 156) {
        ((Object*)(int)this + -100)->sub_005CEC80(*(int*)(a2 + 8));
    }
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_54 (0x005CF150, 537 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances an active count-up or countdown display, triggers threshold warnings and completion, and restores widgets after transitions.
// ============================================================================
// bin: pc
// va: 0x005CF150
// what: Advances an active count-up or countdown display, triggers threshold warnings and completion, and restores widgets after transitions.
// tool: gpt-6.1-sol
// how: read

struct G { char pad[0x177]; unsigned char b177; };
extern "C" G* DAT_0080ac04;
extern "C" char DAT_00755168[];
extern "C" char DAT_007552b0[];
extern "C" char DAT_00755280[];
extern "C" char DAT_00755298[];
extern "C" void* __cdecl sub_00430570(void);
extern "C" void __cdecl sub_004A4500(const char*);
struct Con { static int evaluate(const char*, int, int, int, int); };

struct VT {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
    virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9();
    virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14();
    virtual void p15(); virtual void p16();
    virtual void s17(int);
    virtual void p23(); virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27();
    virtual void p18(); virtual void p19(); virtual void p20(); virtual void p21(); virtual void p22();
    virtual void p28();
    virtual void s29(int);
    virtual void p30();
    virtual void s31(int, int, int);
    virtual void p32(); virtual void p33(); virtual void p34(); virtual void p35();
    virtual void s36(int, int);
};

struct C {
    void* sub_00430580(int, int);
    void sub_004310C0(int, int, int);
};
struct Ob { bool sub_005DAE30(); void sub_005DB370(); };
struct Arg { int a0; int delta; };

struct Self {
    char a[0x60];
    unsigned char m_60;
    char b[0x0f];
    void* m_70;
    void* m_74;
    char c78;
    unsigned char m_79;
    unsigned char m_7a;
    char c7b;
    int m_7c;
    int m_80;
    char c84[4];
    void* m_88;
    void* m_8c;
    int m_90;
    int m_94;

    void sub_005CF150(Arg* arg);
    void sub_005CEC80(void* p);
    void sub_005CED60(void* p);
};

void Self::sub_005CF150(Arg* arg)
{
    if (!(m_60 & 1)) return;
    if (DAT_0080ac04->b177) return;
    C* obj = (C*)sub_00430570();
    void* value = obj->sub_00430580(0x9c, 0);
    sub_005CEC80(value);
    obj->sub_004310C0(0x9f, m_7c, 0);
    if (m_90 == 2) {
        if ((m_94 == 1 && m_7c <= 0) || (m_94 == 0 && m_7c >= m_80)) {
            sub_004A4500(DAT_00755168);
            Con::evaluate(DAT_007552b0, 0, 0, 0, -1);
            if (m_90 != 0) {
                m_90 = 0;
                C* obj2 = (C*)sub_00430570();
                obj2->sub_004310C0(0x9e, 0, 0);
                obj2->sub_004310C0(0x9f, 0, 0);
                ((VT*)this)->s36(0, 1);
            }
            return;
        }
        if(m_94 == 1) m_7c -= arg->delta;
        else if(m_94 == 0) m_7c += arg->delta;
        obj->sub_004310C0(0x9f, m_7c, 0);
        if(m_7c <= 0xea60 && m_7c > 0x2710) {
            if(!m_79) { sub_004A4500(DAT_00755298); m_79=1; }
            ((VT*)m_70)->s31(0x32, 0, 0);
            ((VT*)m_70)->s29(0xff);
        } else if(m_7c <= 0x2710) {
            if(!m_7a) { sub_004A4500(DAT_00755280); m_7a=1; }
            ((VT*)m_70)->s31(0x32, 0, 0);
            ((VT*)m_70)->s29(0xff);
        }
    }
    if (m_90 != 0) {
        void* value2 = obj->sub_00430580(0x9f, 0);
        sub_005CED60(value2);
    }
    if (m_8c == 0) return;
    if (m_88 == 0) return;
    ((Ob*)m_88)->sub_005DB370();
    ((Ob*)m_8c)->sub_005DB370();
    ((VT*)m_88)->p0();
    ((VT*)m_8c)->p0();
    if (((Ob*)m_88)->sub_005DAE30()) return;
    if (((Ob*)m_8c)->sub_005DAE30()) return;
    ((VT*)m_70)->s17(1);
    ((VT*)m_74)->s17(1);
}

// ============================================================================
// [VERIFIED] HUDTimer::vfunc_01 (0x005CF370, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTimer::vfunc_01 (0x005CF370, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005CEF50(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDTimer
{
public:
    virtual void vfunc_00();
    virtual HUDTimer* vfunc_01(int a1);
};

HUDTimer* HUDTimer::vfunc_01(int a1)
{
    sub_005CEF50();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

