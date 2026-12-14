// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDLoadingScreen.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDLoadingScreen::vfunc_29 (0x005D5E00, 164 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably looks up named resources into a three-entry array, resets three named objects, then stores three more lookups.
// ============================================================================
// bin: pc
// va: 0x005D5E00
// what: Probably looks up named resources into a three-entry array, resets three named objects, then stores three more lookups.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" int __cdecl sub_004C0D70(const char* name, int idx);
extern "C" void* __cdecl sub_00438F20(int h);
extern "C" char DAT_007563B4[];
extern "C" char DAT_007563A4[];
extern "C" char DAT_00756398[];
extern "C" char DAT_00756388[];
extern "C" char DAT_0075637C[];

struct Obj_005D5E00
{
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
    virtual void v17(int a);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29(int a);
};

class Class_005D5E00
{
public:
    void sub_005D5E00();
    void sub_005A3870();
    char m_pad00[0x70];
    int m_Field70[3];
    int m_Field7C;
    int m_Field80;
    int m_Field84;
};

void Class_005D5E00::sub_005D5E00()
{
    sub_005A3870();
    int i;
    for (i = 0; i < 3; i++) {
        m_Field70[i] = (int)sub_00438F20(sub_004C0D70(DAT_007563B4, i + 1));
    }
    for (i = 1; i <= 3; i++) {
        Obj_005D5E00* o = (Obj_005D5E00*)sub_00438F20(sub_004C0D70(DAT_007563A4, i));
        o->v17(0);
        o->v29(0);
    }
    m_Field7C = (int)sub_00438F20((int)DAT_00756398);
    m_Field80 = (int)sub_00438F20((int)DAT_00756388);
    m_Field84 = (int)sub_00438F20((int)DAT_0075637C);
}

// ============================================================================
// [VERIFIED] HUDLoadingScreen::vfunc_35 (0x005D5EB0, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Starts or stops a helper object of fixed type for this entity, based on the flag, if the base check fails.
// ============================================================================
// bin: pc
// va: 0x005D5EB0
// what: Starts or stops a helper object of fixed type for this entity, based on the flag, if the base check fails.
// tool: claude-haiku
extern "C" void sub_00430570();

struct Obj2 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj {
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005D5EB0(int a1, int a2, int a3);
};

bool Obj::sub_005D5EB0(int a1, int a2, int a3) {
  if (this->sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    char* x = (this != 0) ? ((char*)this + 0x64) : 0;
    Obj2* r = (Obj2*)((int (__stdcall*)(int, int, int))sub_00430570)(0xd8, (int)x, 0);
    r->sub_00430920();
    return false;
  }
  char* x = (this != 0) ? ((char*)this + 0x64) : 0;
  Obj2* r = (Obj2*)((int (__stdcall*)(int, int))sub_00430570)(0xd8, (int)x);
  r->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] HUDLoadingScreen::vfunc_00 (0x005D5F60, 119 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles one command code by updating a menu entry, invoking a handler when a check passes, and setting a flag bit.
// ============================================================================
// bin: pc
// va: 0x005D5F60
// what: Handles one command code by updating a menu entry, invoking a handler when a check passes, and setting a flag bit.
// how: read
// tool: claude-haiku
extern "C" int DAT_0085CE58;

#define S(n) virtual void s##n(int, int);

struct VTObj
{
    S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9)
    S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
    S(20) S(21) S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29)
    S(30) S(31) S(32) S(33) S(34) S(35) S(36)
};

struct Arg
{
    char m_pad00[8];
    int m_Field08;
};

class Class_006E9EB0 { public: bool sub_006E9EB0(); };
class Class_004B4250 { public: void sub_004B4250(); };

class Class_005D5F60
{
public:
    void sub_005D5F60(int a1, int a2);
    char m_pad00[0x30];
    unsigned char m_Field30;
};

void Class_005D5F60::sub_005D5F60(int a1, int a2)
{
    if (a1 != 0xd8) return;
    if (a2 == 0) return;
    if (((Arg*)a2)->m_Field08 > 0) {
        ((VTObj*)((char*)this - 0x64))->s36(1, 1);
        return;
    }
    if (((Class_006E9EB0*)DAT_0085CE58)->sub_006E9EB0()) {
        ((Class_004B4250*)DAT_0085CE58)->sub_004B4250();
        m_Field30 |= 2;
        return;
    }
    ((VTObj*)((char*)this - 0x64))->s36(0, 1);
}

// ============================================================================
// [VERIFIED] HUDLoadingScreen::vfunc_00 (0x005D60B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDLoadingScreen::vfunc_00 (0x005D60B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829E5C[];

class HUDLoadingScreen
{
public:
    virtual void* vfunc_00();
};

void* HUDLoadingScreen::vfunc_00()
{
    return DAT_00829E5C;
}

// ============================================================================
// [VERIFIED] HUDLoadingScreen::vfunc_44 (0x005D65A0, 223 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D65A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D65A0.cpp --va 0x005D65A0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@HUDLoadingScreen@@|vfunc_44@HUDLoadingScreen@' --size 223

// origin-tool: Claude Opus 5.5

// sub_005D65A0 (PC 0x005D65A0, 223 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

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
    virtual void vfunc_30();
    virtual void vfunc_31(int, int, int);
};

struct Field80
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
    virtual void vfunc_31(int, int, int);
};

struct Field84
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
    virtual void vfunc_29(int);
    virtual void vfunc_30();
    virtual void vfunc_31(int, int, int);
    void sub_005A5B60(int, int);
    void sub_005D7DB0(int);
};

extern "C" int DAT_00827508;
extern "C" int DAT_00829E88;
extern "C" void __cdecl sub_0042CBB0(void);
extern "C" bool __stdcall sub_005A3D20(int);

class Class_005D65A0
{
public:
    bool sub_005D65A0(int a1);
    void sub_005D62E0(int);
    char m_pad00[0x70];
    int m_Field70; // +0x70
    char m_pad74[0x8];
    Field7C* m_Field7C; // +0x7C
    Field80* m_Field80; // +0x80
    Field84* m_Field84; // +0x84
    char m_pad88[0x4];
    int m_Field8C; // +0x8C
    int m_Field90; // +0x90
};

bool Class_005D65A0::sub_005D65A0(int a1)
{
    int count;
    int* slot;
    Field80* field80;

    if (sub_005A3D20(a1)) {
        return true;
    }
    m_Field7C->vfunc_29(0);
    m_Field7C->vfunc_31(118, 13, 13);
    m_Field84->vfunc_29(0);
    field80 = m_Field80;
    m_Field8C = 0;
    m_Field90 = 0;
    if (m_Field80) {
        ((Object*)field80)->vfunc_29(0);
        m_Field80->vfunc_31(98, 13, 13);
    }
    slot = &m_Field70;
    count = 3;
    while (count != 0) {
        ((Object*)*slot)->vfunc_29(0);
        ((Object*)*slot)->vfunc_31(98, 13, 13);
        slot++;
        count--;
    }
    sub_0042CBB0();
    ((Object*)DAT_00829E88)->sub_005D7DB0(-1);
    ((Object*)DAT_00827508)->sub_005A5B60(70, 0);
    ((Object*)DAT_00827508)->sub_005A5B60(71, 0);
    sub_005D62E0(0);
    return false;
}

// ============================================================================
// [VERIFIED] HUDLoadingScreen::vfunc_45 (0x005D6680, 223 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles HUD deactivation and restores two other elements when required.
// ============================================================================
// bin: pc
// va: 0x005D6680
// what: Handles HUD deactivation and restores two other elements when required.
// how: read
// tool: gpt-6.1-sol
struct VB {
    virtual void v0(int); virtual void v1(int); virtual void v2(int); virtual void v3(int); virtual void v4(int);
    virtual void v5(int); virtual void v6(int); virtual void v7(int); virtual void v8(int); virtual void v9(int);
    virtual void v10(int); virtual void v11(int); virtual void v12(int); virtual void v13(int); virtual void v14(int);
    virtual void v15(int); virtual void v16(int); virtual void v17(int); virtual void v18(int); virtual void v19(int);
    virtual void v20(int); virtual void v21(int); virtual void v22(int); virtual void v23(int); virtual void v24(int);
    virtual void v25(int); virtual void v26(int); virtual void v27(int); virtual void v28(int); virtual void v29(int);
    virtual void v30(int); virtual void v31(int); virtual void v32(int); virtual void v33(int); virtual void v34(int);
    virtual void v35(int); virtual void v36(int); virtual void v37(int); virtual void v38(int); virtual void v39(int, int, int);
};

struct HUDElement2 {
    bool DeactivateElement(int);
};

struct HUDLoadingScreen {
    void sub_005D62E0(int);
    char pad_00[0x60];
    unsigned char m_flags60;     // +0x60
    char pad_61[0x0f];
    VB* m_p70;                   // +0x70
    VB* m_p74;                   // +0x74
    VB* m_p78;                   // +0x78
    VB* m_p7c;                   // +0x7c
    VB* m_p80;                   // +0x80
    VB* m_p84;                   // +0x84
    char pad_88[4];
    int m_8c;                    // +0x8c
    int m_90;                    // +0x90
};

extern "C" char DAT_00822C02;
extern "C" char DAT_00829E58;
struct Manager {void sub_005A5B60(int,int);};
extern "C" Manager* DAT_00827508;
extern "C" char DAT_0074FD60[];
extern "C" void __cdecl sub_0042CBC0(void);
extern "C" void __fastcall sub_005A5B60(void* self, void* dummy, int a, int b);
extern "C" void __fastcall sub_005D62E0(void* self, void* dummy, int a);

extern "C" unsigned char __fastcall sub_005D6680(HUDLoadingScreen* self, void* dummy, int a1)
{
    VB** p;
    int n;
    if (!DAT_00822C02 && !DAT_00829E58) {
        self->m_flags60 |= 2;
        return 1;
    }
    if (((HUDElement2*)self)->DeactivateElement(a1)) return 1;
    self->m_8c = 0;
    self->m_90 = 0;
    p = (VB**)&self->m_p70;
    for (n = 3; n != 0; n--) {
        (*p)->v29(0);
        p++;
    }
    self->m_p7c->v29(0);
    if (self->m_p80) self->m_p80->v29(0);
    if (self->m_p84) {
        self->m_p84->v39((int)DAT_0074FD60, 0, 0);
        self->m_p84->v29(0);
    }
    sub_0042CBC0();
    DAT_00827508->sub_005A5B60(0x46,1);
    DAT_00827508->sub_005A5B60(0x47,1);
    DAT_00829E58 = 0;
    self->sub_005D62E0(1);
    return 0;
}

