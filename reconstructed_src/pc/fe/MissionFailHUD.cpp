// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/MissionFailHUD.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_46 (0x005AF770, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// MissionFailHUD::vfunc_46 (0x005AF770, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A4400(void);

class MissionFailHUD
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
};

void MissionFailHUD::vfunc_46()
{
    sub_005A4400();
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_47 (0x005AF780, 53 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MissionFailHUD::vfunc_47 (0x001ACE80), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005AF780
// what: Destroys the mission-failed HUD's two child objects and then runs the base cleanup.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01(int);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01(int);
};

struct C_005A3C00 { void sub_005A3C00(); };

extern "C" void __fastcall sub_005AF780(char* value, int unused)
{
    int ptr = *(int*)((char*)(int)value + 0x78);
    if (ptr != 0) {
        ((VObject*)ptr)->Unk_01(1);
        *(int*)((char*)(int)value + 0x78) = 0;
    }
    int ptr2 = *(int*)((char*)(int)value + 0x7c);
    if (ptr2 != 0) {
        ((VObject2*)ptr2)->Unk_01(1);
        *(int*)((char*)(int)value + 0x7c) = 0;
    }
    ((C_005A3C00*)(int)value)->sub_005A3C00();
    return;
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_35 (0x005AF7C0, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably checks a condition and otherwise sends a state message to a related object, returning false.
// ============================================================================
// bin: pc
// va: 0x005AF7C0
// what: Probably checks a condition and otherwise sends a state message to a related object, returning false.
// tool: claude-haiku
extern "C" void sub_00430570(void);

struct R {
    void sub_00430920(void);
    void sub_004309D0(void);
};

struct Self {
    char pad00[0x64];
    bool sub_005A3AF0(int a, int b, int c);
    bool sub_005AF7C0(int a1, int a2, int a3);
};

bool Self::sub_005AF7C0(int a1, int a2, int a3) {
    if (sub_005A3AF0(a1, 0, 0)) {
        return true;
    }
    if ((unsigned char)a1 != 0) {
        void* q = this ? (void*)((char*)this + 0x64) : 0;
        R* r = (R*)((void* (__stdcall*)(int, int, int))sub_00430570)(0xd2, (int)q, 1);
        r->sub_00430920();
        return false;
    }
    void* q2 = this ? (void*)((char*)this + 0x64) : 0;
    R* r2 = (R*)((void* (__stdcall*)(int, int))sub_00430570)(0xd2, (int)q2);
    r2->sub_004309D0();
    return false;
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_54 (0x005AF830, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MissionFailHUD::vfunc_54 (0x001ACF30), which was matched first;
// its addresses and names were swapped for this function's.
// MissionFailHUD::vfunc_54 (0x005AF830, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_005A3990(int);

class MissionFailHUD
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
    char m_pad04[0x5C];
    int m_Field60; // +0x60
};

void MissionFailHUD::vfunc_54(int a1)
{
    if (m_Field60 & 1) {
        sub_005A3990(a1);
        return;
    }
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_42 (0x005AF840, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005AF840
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005AF840.cpp --va 0x005AF840 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_42@MissionFailHUD@@|vfunc_42@MissionFailHUD@' --size 25

struct Unk_005AF840 {
    bool sub_004E87C0();
};

extern "C" Unk_005AF840 *DAT_00822AF8;

class MissionFailHUD {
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
    virtual bool vfunc_42();
};

bool MissionFailHUD::vfunc_42() {
    if (DAT_00822AF8 && DAT_00822AF8->sub_004E87C0()) {
        return false;
    }
    return true;
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_00 (0x005AF860, 114 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: On event 210, copies five flags from the event data into the mission-failed HUD and tells it to update.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005AF860.cpp --va 0x005AF860 --bin pc --match 'vfunc_00@MissionFailHUD@@|vfunc_00@MissionFailHUD@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005AF860
// what: On event 210, copies five flags from the event data into the mission-failed HUD and tells it to update.
// how: twin
// unit: same source as xb 0x001ACF60 (MissionFailHUD::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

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

extern "C" void __fastcall sub_005AF860(char* value, int unused, int value2, int obj)
{
    int value3;
    if (value2 == 210) {
        value3 = *(int*)((char*)obj + 8);
        *(unsigned char*)((char*)(int)value + 0x3c) = (unsigned char)((unsigned char)((unsigned char)((unsigned char)((unsigned char)((unsigned char)((unsigned char)((unsigned char)((unsigned char)((unsigned char)((unsigned char)((unsigned char)(int)((unsigned int)value3 >> 4) & 1) << 1) | ((unsigned char)(int)((unsigned int)value3 >> 3) & 1)) << 1) | ((unsigned char)(int)((unsigned int)value3 >> 2) & 1)) << 1) | ((unsigned char)(int)((unsigned int)value3 >> 1) & 1)) << 1) | ((unsigned char)value3 & 1)) << 1) | (*(unsigned char*)((char*)(int)value + 0x3c) & 193));
        obj = 1;
        value2 = 1;
        ((VObject*)((int)value + -100))->Unk_24(value2, obj);
        return;
    }
    return;
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_00 (0x005AFB70, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// MissionFailHUD::vfunc_00 (0x005AFB70, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008284AC[];

class MissionFailHUD
{
public:
    virtual void* vfunc_00();
};

void* MissionFailHUD::vfunc_00()
{
    return DAT_008284AC;
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_29 (0x005AFC00, 177 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Loads eleven resource handles into this object's fields and then runs its follow-up setup.
// ============================================================================
// bin: pc
// va: 0x005AFC00
// what: Loads eleven resource handles into this object's fields and then runs its follow-up setup.
// tool: claude-haiku
extern "C" char DAT_0074FAF0[];
extern "C" char DAT_0074D7A0[];
extern "C" char DAT_0074D794[];
extern "C" char DAT_0074D78C[];
extern "C" char DAT_0074D77C[];
extern "C" char DAT_0074D76C[];
extern "C" char DAT_0074D75C[];
extern "C" char DAT_0074D748[];
extern "C" char DAT_0074D724[];
extern "C" char DAT_0074D730[];
extern "C" char DAT_0074D73C[];
extern "C" int __cdecl sub_00438F20(char* p);

class Ctx_T {
public:
    char pad_0[0x68];
    int f_68;
    int f_6c;
    int f_70;
    int f_74;
    int f_78;
    int f_7c;
    int f_80;
    int f_84;
    int f_88;
    int f_8c;
    int f_90;
    void sub_005A3870();
    void sub_005AFA00();
    void sub_005AFC00();
};

void Ctx_T::sub_005AFC00()
{
    this->sub_005A3870();
    this->f_68 = sub_00438F20(DAT_0074FAF0);
    this->f_6c = sub_00438F20(DAT_0074D7A0);
    this->f_8c = sub_00438F20(DAT_0074D794);
    this->f_90 = sub_00438F20(DAT_0074D78C);
    this->f_70 = sub_00438F20(DAT_0074D77C);
    this->f_74 = sub_00438F20(DAT_0074D76C);
    this->f_78 = sub_00438F20(DAT_0074D75C);
    this->f_7c = sub_00438F20(DAT_0074D748);
    this->f_80 = sub_00438F20(DAT_0074D724);
    this->f_84 = sub_00438F20(DAT_0074D730);
    this->f_88 = sub_00438F20(DAT_0074D73C);
    this->sub_005AFA00();
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_44 (0x005AFCC0, 252 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// MissionFailHUD::vfunc_44 (0x005AFCC0, 252 bytes, the PC game)
// Based on the matched Xbox version (0x001AD320), with the PC build's differences applied.
//
// What the code shows: the argument is first handed to sub_005A3D20; if that
// returns true this function returns true and does nothing else. Otherwise it
// runs a fixed sequence of calls, stores three values in the object, clears
// two flag bits and returns false.

// Stand-in for several unrelated objects that are only reached through pointers here.
struct Object
{
    void sub_004366C0(int, const char*);
    int sub_00430580();
    void sub_005D7DB0(int);
    void sub_005A5B60(int, int);
};

// Character data only ever passed by address; contents not visible here.
extern "C" char DAT_0074D9D4[];
extern "C" char DAT_0074FAFC[];
extern "C" char DAT_0074FB18[];
extern "C" char DAT_0074FB38[];

// Globals loaded into ecx as the 'this' of a member call, so they hold object pointers.
extern "C" Object* DAT_0080AC04;
extern "C" Object* DAT_00829E88;
extern "C" Object* DAT_00827508;

// Only tested against zero.
extern "C" int DAT_008251AC;

extern "C" void __cdecl sub_00491A70(const char*, int);
extern "C" void __cdecl sub_004922D0(const char*, int, int, int, int);
extern "C" int __cdecl sub_0049BE20(const char*);
extern "C" void __cdecl sub_0049BF00(int, int, int, int, int);
extern "C" Object* __stdcall sub_00430570(int, int); // result is used as 'this' for sub_00430580
extern "C" int __cdecl sub_00431600(void);
extern "C" bool __stdcall sub_005A3D20(int);
extern "C" void __cdecl sub_004F2510(int);

class MissionFailHUD
{
public:
    virtual void vfunc_00();
    // Slot 1: the matched body of this slot runs sub_005AFB80 and then frees
    // 'this' when bit 0 of its argument is set, i.e. the scalar deleting destructor.
    virtual void ScalarDeletingDtor();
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
    virtual bool vfunc_44(int forwardedArg);
    void sub_005AF920(int);

    char m_pad04[0x90];         // +0x04 (the matched vfunc_47 shows two owned object pointers at +0x78 and +0x7C)
    int m_Field94;              // +0x94  receives the return value of sub_00431600()
    int m_ResultFor18;          // +0x98  sub_00430570(18, 0)->sub_00430580(), named after the call that fills it
    int m_ResultFor22;          // +0x9C  sub_00430570(22, 0)->sub_00430580(), named after the call that fills it
    unsigned char m_Flags;      // +0xA0  bit 4 is read here, bits 3 and 6 are cleared here
};

// forwardedArg: its only use is being passed unchanged to sub_005A3D20.
bool MissionFailHUD::vfunc_44(int forwardedArg)
{
    int resultFor22;
    unsigned char flags;

    // Early out: sub_005A3D20 returning true means nothing below runs.
    if (sub_005A3D20(forwardedArg)) {
        return true;
    }

    DAT_00829E88->sub_005D7DB0(-1);
    DAT_00827508->sub_005A5B60(70, 0);
    sub_004922D0(DAT_0074FB38, 0, 0, 0, -1);
    DAT_0080AC04->sub_004366C0(1, DAT_0074FB18);

    // Store three values in the object.
    m_Field94 = sub_00431600();
    m_ResultFor18 = sub_00430570(18, 0)->sub_00430580();
    resultFor22 = sub_00430570(22, 0)->sub_00430580();
    flags = m_Flags;
    m_ResultFor22 = resultFor22;

    // Bit 4 of the flags goes out as a 0/1 value.
    sub_00491A70(DAT_0074FAFC, (flags >> 4) & 1);
    sub_0049BF00(sub_0049BE20(DAT_0074D9D4), 500, 0, 3, 0);

    if (DAT_008251AC) {
        m_Flags &= 0xF7; // clear bit 3
    }
    sub_004F2510(1);
    sub_005AF920(1);
    m_Flags &= 0xBF; // clear bit 6
    return false;
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_45 (0x005AFDC0, 295 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005AFDC0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005AFDC0 (PC 0x005AFDC0, 295 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00431160(int, int, int);
    void sub_004366C0(int, int);
    bool sub_0055F0B0();
    void sub_0055F490(int, int, int);
    void sub_005609C0(int, int, int, int);
    void sub_005A5B60(int, int);
};

extern "C" char DAT_0073DD80[];
extern "C" char DAT_0074D9D4[];
extern "C" char DAT_0074D9FC[];
extern "C" char DAT_0074FB58[];
extern "C" char DAT_0074FB6C[];
extern "C" char DAT_0074FB90[];
extern "C" int DAT_0080AC04;
extern "C" int DAT_008251A8;
extern "C" int DAT_008251AC;
extern "C" int DAT_00827508;
extern "C" int __cdecl sub_00430570(void);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_0049B6A0(int, int, int, int);
extern "C" int __cdecl sub_0049BE20(int);
extern "C" void __cdecl sub_004F3940(int, int, int, int);
extern "C" bool __stdcall sub_005A44F0(int);

class Class_005AFDC0
{
public:
    bool sub_005AFDC0(int a1);
    char m_pad00[0xA0];
    unsigned char m_FieldA0; // +0xA0
};

bool Class_005AFDC0::sub_005AFDC0(int a1)
{
    if (sub_005A44F0(a1)) {
        return true;
    }
    if (DAT_008251AC) {
        ((Object*)DAT_008251A8)->sub_0055F490(0, 0, 0);
    }
    if (((Object*)DAT_008251A8)->sub_0055F0B0()) {
        ((Object*)DAT_008251A8)->sub_005609C0(0, 0, 0, 0);
    }
    ((Object*)DAT_00827508)->sub_005A5B60(70, 1);
    sub_0049B6A0(sub_0049BE20((int)DAT_0074D9D4), 500, 0, 0);
    ((Object*)DAT_0080AC04)->sub_004366C0(0, (int)DAT_0074FB90);
    ((Object*)sub_00430570())->sub_00431160(207, 0, 0);
    sub_004922D0((int)DAT_0074FB6C, 0, 0, 0, -1);
    if (m_FieldA0 & 32) {
        sub_004922D0((int)DAT_0073DD80, 0, 0, 0, -1);
    }
    if (m_FieldA0 & 1) {
        sub_004F3940(0, 0, 0, 1);
        sub_004922D0((int)DAT_0074D9FC, 0, 0, 0, -1);
        return false;
    }
    sub_004922D0((int)DAT_0074FB58, 0, 0, 0, -1);
    return false;
}

// ============================================================================
// [VERIFIED] MissionFailHUD::vfunc_01 (0x005AFF40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MissionFailHUD::vfunc_01 (0x005AFF40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005AFB80(void);
extern "C" void __cdecl sub_0043CE70(int);

class MissionFailHUD
{
public:
    virtual void vfunc_00();
    virtual MissionFailHUD* vfunc_01(int a1);
};

MissionFailHUD* MissionFailHUD::vfunc_01(int a1)
{
    sub_005AFB80();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

