// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/VehicleSelectionHUD.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_47 (0x005B1700, 56 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs a follow-up routine with two stored values when a flag is set and both values are non-negative.
// ============================================================================
// bin: pc
// va: 0x005B1700
// what: Runs a follow-up routine with two stored values when a flag is set and both values are non-negative.
// tool: claude-haiku
// sub_005B1700 (56 bytes): thiscall, no args.
extern "C" char DAT_00750040[];
extern "C" void __cdecl sub_00491A70(int, int, int);

class Class_005B1700
{
public:
    void sub_005B1700();
    void sub_005A3C00();
    char m_pad00[0x9D];
    bool m_Field9D;
    char m_pad9E[0xAE];
    int m_Field14C;
    int m_Field150;
};

void Class_005B1700::sub_005B1700()
{
    sub_005A3C00();
    if (m_Field9D) {
        int a = m_Field14C;
        if (a > -1) {
            int b = m_Field150;
            if (b > -1) {
                sub_00491A70((int)DAT_00750040, a, b);
            }
        }
    }
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_44 (0x005B3910, 1211 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets up the vehicle selection screen: reads which vehicles are unlocked, fills the list with one entry per available vehicle, and builds its buttons and labels.
// ============================================================================
// bin: pc
// va: 0x005B3910
// what: Sets up the vehicle selection screen: reads which vehicles are unlocked, fills the list with one entry per available vehicle, and builds its buttons and labels.
// tool: Claude Opus 5.5

// VehicleSelectionHUD::vfunc_44 (PC 0x005B3910, 1211 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

#define _DLL
#include <stdlib.h>

struct Field6C
{
    void sub_005C51E0(int);
    void sub_005C5320();
    int sub_005DBF70();
};

struct Field70
{
    void sub_005C4CE0(int, int, int, int, int);
};

struct Field98
{
    void sub_005C4700(int);
};

struct Label
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(float);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12(char*, char*);
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int, int, int);
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12(int, int);
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(bool);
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
    virtual void vfunc_47(int);
    int sub_00430580(int, int);
    void sub_004310C0(int, int, int);
    void sub_004F7630(int, int);
    int sub_0058E810(int);
    int sub_005A24A0();
    int sub_005A6CE0();
    int sub_005B1C50(int, int, int, int);
    int sub_005B1DC0(int, int);
    int sub_005C45F0();
    void sub_005C4670(int, int, int);
    void sub_005C4980();
    void sub_005C50B0(int);
    void sub_005C5ED0();
    int sub_005C60A0(int);
};

extern "C" int DAT_0072F1F0;
extern "C" char DAT_0072FC64[];
extern "C" char DAT_0074C928[];
extern "C" char DAT_0074E030[];
extern "C" char DAT_00750098[];
extern "C" char DAT_00750920[];
extern "C" char DAT_00750948[];
extern "C" char DAT_00750960[];
extern "C" char DAT_00750974[];
extern "C" char DAT_00750990[];
extern "C" char DAT_007509AC[];
extern "C" char DAT_007509C8[];
extern "C" char DAT_007509E0[];
extern "C" char DAT_007509F8[];
extern "C" char DAT_00750A14[];
extern "C" char DAT_00750A34[];
extern "C" char DAT_00750A50[];
extern "C" int DAT_007D4514;
extern "C" int DAT_00823508;
extern "C" int DAT_00827BF8;
extern "C" int __cdecl sub_00430570(void);
extern "C" int __cdecl sub_00431600(void);
extern "C" int __cdecl sub_00438F20(...);
extern "C" int __cdecl sub_0043CC30(int);
extern "C" int __cdecl sub_0043CE20(int, int);
extern "C" int __cdecl sub_00491A70(...);
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __cdecl sub_004C05C0(int);
extern "C" int __cdecl sub_004C0D70(const char*, ...);
extern "C" bool __stdcall sub_005A3D20(int);
extern "C" int __cdecl sub_006DE930(char*, int, const char*, ...);

class VehicleSelectionHUD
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
    void sub_005B1740(int);
    void sub_005B1A50();
    char m_pad04[0x64];
    int m_Field68; // +0x68
    Field6C* m_Field6C; // +0x6C
    Field70 m_Field70; // +0x70
    char m_pad71[0x27];
    Field98* m_Field98; // +0x98
    bool m_Field9C; // +0x9C
    bool m_Field9D; // +0x9D
    unsigned char m_Field9E; // +0x9E
    char m_pad9F[0x1];
    int m_Slots[32]; // +0xA0
    char m_pad120[0x8];
    Object* m_Field128; // +0x128
    char m_pad12C[0xC];
    Label* m_Field138[5]; // +0x138

    int m_Field14C; // +0x14C
    int m_Field150; // +0x150
};

bool VehicleSelectionHUD::vfunc_44(int a1)
{
    if (sub_005A3D20(a1)) {
        return true;
    }
    int pool = sub_0043CC30(DAT_007D4514);
    ((Object*)DAT_00823508)->sub_004F7630(5, DAT_00827BF8);
    Object* stats = (Object*)sub_00430570();
    m_Field9E = stats->sub_00430580(150, 0) > 0;
    m_Field9D = stats->sub_00430580(152, 0) > 0;
    m_Field14C = -1;
    m_Field150 = -1;
    int vehicles = stats->sub_00430580(151, 0);
    Object* part = (Object*)sub_00438F20(DAT_00750A50);
    if (part) {
        part->vfunc_47(vehicles);
    }
    part = (Object*)sub_00438F20(DAT_00750A34);
    if (part) {
        part->vfunc_17(!m_Field9E);
    }
    int kind = m_Field9C ? 1 : 2;
    int count = atoi((const char*)sub_00491A70(DAT_00750A14, kind));
    int mem1 = sub_0043CE20(68, pool);
    m_Field6C = (Field6C*)(mem1 ? ((Object*)mem1)->sub_005C60A0(pool) : 0);
    Object* buttons = (Object*)((int)m_Field6C + 20);
    for (int n = 0; n < 32; n++) {
        m_Slots[n] = 0;
    }
    for (int i = 0; i < 8; i++) {
        if (buttons) {
            int mem2 = sub_0043CE20(64, pool);
            buttons->sub_005C50B0(mem2 ? ((Object*)mem2)->sub_005B1C50(sub_00438F20(sub_004C0D70(DAT_007509E0, i + 1)), sub_00438F20(sub_004C0D70(DAT_007509F8, i + 1)), 0, i) : 0);
        }
    }
    bool hasVehicles = vehicles != 0;
    bool secondSet = sub_004C05C0(sub_004922D0((int)DAT_0074E030, 0, 0, 0, -1));
    int found = 0;
    for (int j = 0; j < count; j++) {
        bool unlocked = sub_004C05C0(sub_00491A70(DAT_00750098, kind, j));
        if (hasVehicles && ((kind == 1 && (j == 3 || j == 25 || j == 28)) || (kind == 2 && (j == 4 || j == 11)))) {
            continue;
        }
        if (secondSet && ((kind == 1 && j == 3) || (kind == 2 && j == 4))) {
            continue;
        }
        if (unlocked) {
            m_Slots[found] = j + 1;
            found++;
            int mem3 = sub_0043CE20(16, pool);
            m_Field6C->sub_005C51E0(mem3 ? ((Object*)mem3)->sub_005B1DC0(j, kind) : 0);
        }
    }
    sub_005B1740(count);
    Object* list = (Object*)((int)m_Field6C + 20);
    ((Object*)list->sub_0058E810(sub_00438F20(DAT_007509C8)))->sub_005C4980();
    buttons->sub_005C5ED0();
    m_Field6C->sub_005C5320();
    m_Field70.sub_005C4CE0(sub_00438F20(DAT_00750990), sub_00438F20(DAT_007509AC), m_Field6C->sub_005DBF70(), 8, 0);
    int mem4 = sub_0043CE20(96, pool);
    m_Field128 = (Object*)(mem4 ? ((Object*)mem4)->sub_005A6CE0() : 0);
    m_Field128->vfunc_07((int)DAT_00750974, (int)DAT_0074C928, (int)DAT_0072FC64);
    m_Field128->vfunc_04(sub_00431600());
    for (int k = 0; k < 5; k++) {
        int mem5 = sub_0043CE20(44, pool);
        m_Field138[k] = (Label*)(mem5 ? ((Object*)mem5)->sub_005A24A0() : 0);
        char label[128];
        char value[128];
        sub_006DE930(label, 128, DAT_00750960, k + 1);
        sub_006DE930(value, 128, DAT_00750948, k + 1);
        m_Field138[k]->vfunc_12(label, value);
        m_Field138[k]->vfunc_04(10.0f);
        m_Field138[k]->vfunc_01(0);
    }
    sub_005B1A50();
    sub_004922D0((int)DAT_00750920, 0, 0, 0, -1);
    int mem6 = sub_0043CE20(76, pool);
    m_Field98 = (Field98*)(mem6 ? ((Object*)mem6)->sub_005C45F0() : 0);
    ((Object*)m_Field98)->sub_005C4670(1, 1, 0);
    m_Field98->sub_005C4700((int)&m_Field68);
    ((Object*)sub_00430570())->sub_004310C0(154, 0, 0);
    return false;
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_45 (0x005B3DD0, 223 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B3DD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B3DD0.cpp --va 0x005B3DD0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@VehicleSelectionHUD@@|vfunc_45@VehicleSelectionHUD@' --size 223

// unit: same source as xb 0x001B10D0 (VehicleSelectionHUD::vfunc_45): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// VehicleSelectionHUD::vfunc_45 (0x001B10D0, 221 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
    void sub_0043BDD0();
    void sub_004310C0(int, int, int);
};

extern "C" char DAT_00750A68[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" int __cdecl sub_00430570(void);
extern "C" bool __stdcall sub_005A44F0(int);

struct Unk_005B3DD0 {
    int unk00; /* off 0x0 */
};

class VehicleSelectionHUD {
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
    char m_pad04[0x58];
    int m_Field5C; // +0x5C
    char m_pad60[0xC];
    int m_Field6C; // +0x6C
    char m_pad70[0x28];
    int m_Field98; // +0x98
    char m_pad9C[0x8C];
    int m_Field128; // +0x128
    char m_pad12C[0xC];
    int m_Field138; // +0x138
};

bool VehicleSelectionHUD::vfunc_45(int a1) {
    Unk_005B3DD0 *slot;
    int count;
    int value;
    int ptr;
    int item;

    if (sub_005A44F0(a1)) {
        return true;
    }
    slot = (Unk_005B3DD0 *)&m_Field138;
    count = 5;
    value = 0;
    do {
        item = slot->unk00;
        if (slot->unk00 != value) {
            ((Object *)item)->vfunc_00(1);
            slot->unk00 = value;
        }
        slot = &slot[1];
        count -= 1;
    } while (count);
    item = m_Field98;
    if (m_Field98 != value) {
        ((Object *)item)->vfunc_00(1);
        m_Field98 = value;
    }
    item = m_Field6C;
    if (m_Field6C != value) {
        ((Object *)item)->vfunc_00(1);
        m_Field6C = value;
    }
    item = m_Field128;
    if (m_Field128 != value) {
        ((Object *)item)->vfunc_00(1);
        m_Field128 = value;
    }
    ptr = m_Field5C;
    if (ptr != value) {
        ((Object *)ptr)->sub_0043BDD0();
        sub_0043CE70(ptr);
        m_Field5C = value;
    }
    ptr = sub_00430570();
    ((Object *)ptr)->sub_004310C0(150, value, value);
    ((Object *)ptr)->sub_004310C0(152, value, value);
    ((Object *)ptr)->sub_004310C0(151, value, value);
    sub_004922D0((int)DAT_00750A68, value, value, value, -1);
    return false;
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_00 (0x005B3EB0, 96 B)
// By: xRostro | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When the vehicle selection screen's checks pass, plays its effect, updates its progress values and notifies the screen it belongs to.
// ============================================================================
// bin: pc
// va: 0x005B3EB0
// what: When the vehicle selection screen's checks pass, plays its effect, updates its progress values and notifies the screen it belongs to.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B3EB0.cpp --va 0x005B3EB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@VehicleSelectionHUD@@|vfunc_00@VehicleSelectionHUD@' --size 96

extern "C" char DAT_0074FDA4[];

struct Unk_005B3EB0_obj {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a, void *b);
    void *sub_005DBF70();
    char pad_04[0x24];  /* off 0x4 */
    int unk28;          /* off 0x28 */
    char pad_2c[0xc];   /* off 0x2c */
    volatile int unk38; /* off 0x38 */
};

struct Unk_005B3EB0_v {
    unsigned char sub_0043AED0();
    void sub_0043BBB0(int p1, int p2);
};

struct Unk_005B3EB0_d {
    void sub_005C4D90(int a);
};

struct Unk_005B3EB0 {
    char pad_00[0x4];        /* off 0x0 */
    Unk_005B3EB0_obj *unk04; /* off 0x4 */
    char pad_08[0x14];       /* off 0x8 */
    int unk1c;               /* off 0x1c */
    char pad_20[0x3c];       /* off 0x20 */
    void *unk5c;             /* off 0x5c */
    char pad_60[0x8];        /* off 0x60 */
    void sub_005B1A50();
};

extern "C" void __fastcall sub_005B3EB0(Unk_005B3EB0 *self, int unused) {
    Unk_005B3EB0_obj *obj = self->unk04;
    if (obj == 0) {
        return;
    }
    if (obj->sub_005DBF70() == 0) {
        return;
    }
    void *v = self[-1].unk5c;
    if (!((Unk_005B3EB0_v *)v)->sub_0043AED0()) {
        return;
    }
    ((Unk_005B3EB0_v *)self[-1].unk5c)->sub_0043BBB0(0xff, 0xf);
    self->unk04->vfunc_02(0, DAT_0074FDA4);
    Unk_005B3EB0_obj *o2 = self->unk04;
    self->unk1c = o2->unk38;
    ((Unk_005B3EB0_d *)&self->pad_08)->sub_005C4D90(o2->unk38 + o2->unk28);
    self[-1].sub_005B1A50();
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_01 (0x005B3F10, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably advances this object's state and progress when its checks pass, playing its effect and notifying the owner.
// ============================================================================
// bin: pc
// va: 0x005B3F10
// what: Probably advances this object's state and progress when its checks pass, playing its effect and notifying the owner.
// tool: model not recorded
extern "C" char DAT_0074fda4[];

struct Unk_005B3F10_4 {
    bool sub_0043AED0();
    void sub_0043BB20(int, int);
};

struct Unk_005B3F10_3 {
    void sub_005C4D90(int);
};

struct Unk_005B3F10_2 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int, int);
    int sub_005DBF70();
    char pad_04[0x24];  /* off 0x4 */
    int unk28;          /* off 0x28 */
    char pad_2C[0xc];   /* off 0x2C */
    volatile int unk38; /* off 0x38 */
};

struct Unk_005B3F10 {
    char pad_00[0x4];  /* off 0x0 */
    void *field_04;    /* off 0x4 */
    char pad_08[0x14]; /* off 0x8 */
    int field_1C;      /* off 0x1C */
};

/* The 0x68-byte object that ends right before self. Its field at 0x5C
   is the pointer at self - 0xC. */
struct Unk_005B3F10_prev {
    char pad_00[0x5C]; /* off 0x0 */
    void *field_5C;    /* off 0x5C */
    char pad_60[0x8];  /* off 0x60 */
    void sub_005B1A50();
};

extern "C" void __fastcall sub_005B3F10(void *self, int unused) {
    Unk_005B3F10 *obj = (Unk_005B3F10 *)self;
    Unk_005B3F10_2 *big = (Unk_005B3F10_2 *)obj->field_04;
    if (big == 0)
        return;
    if (big->sub_005DBF70() == 0)
        return;
    if (!((Unk_005B3F10_4 *)(&((Unk_005B3F10_prev *)self)[-1])->field_5C)->sub_0043AED0())
        return;
    ((Unk_005B3F10_4 *)(&((Unk_005B3F10_prev *)self)[-1])->field_5C)->sub_0043BB20(0xff, 0xf);
    ((Unk_005B3F10_2 *)obj->field_04)->vfunc_03(0, (int)DAT_0074fda4);
    Unk_005B3F10_2 *b3 = (Unk_005B3F10_2 *)obj->field_04;
    obj->field_1C = b3->unk38;
    ((Unk_005B3F10_3 *)&obj->pad_08)->sub_005C4D90(b3->unk38 + b3->unk28);
    (&((Unk_005B3F10_prev *)self)[-1])->sub_005B1A50();
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_29 (0x005CFFD0, 93 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up five stored game values at startup and keeps them in fields.
// ============================================================================
// bin: pc
// va: 0x005CFFD0
// what: Looks up five stored game values at startup and keeps them in fields.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001A29A0 (0x001A29A0), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005CFFD0 (0x005CFFD0, 93 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00755708[];
extern "C" char DAT_00755724[];
extern "C" char DAT_00755744[];
extern "C" char DAT_00755764[];
extern "C" char DAT_00755774[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_005A3870(void);

class Class_005CFFD0
{
public:
    void sub_005CFFD0();
    char m_pad00[0x120];
    int m_Field120; // +0x120
    int m_Field124; // +0x124
    char m_pad128[0x4];
    int m_Field12C; // +0x12C
    int m_Field130; // +0x130
    int m_Field134; // +0x134
};

void Class_005CFFD0::sub_005CFFD0()
{
    sub_005A3870();
    m_Field120 = sub_00438F20((int)DAT_00755774);
    m_Field124 = sub_00438F20((int)DAT_00755764);
    m_Field12C = sub_00438F20((int)DAT_00755744);
    m_Field130 = sub_00438F20((int)DAT_00755724);
    m_Field134 = sub_00438F20((int)DAT_00755708);
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_54 (0x005D0030, 123 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the base update, then notifies linked objects, including five array entries, when enabled.
// ============================================================================
// bin: pc
// va: 0x005D0030
// what: Runs the base update, then notifies linked objects, including five array entries, when enabled.
// tool: claude-haiku
class Base_005A3990 { public: void sub_005A3990(int a); };
class VA_005D0030 { public: virtual void v0(); virtual void v1(int a); };
class VB_005D0030 { public: virtual void v0(); virtual void v1(int a, int b); };
class VC_005D0030 { public: virtual void v0(); virtual void v1(int a); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(int a); };

class Obj_005D0030 {
public:
    char pad00[0x60];
    unsigned char m_Field60;
    char pad61[0x0b];
    int m_Field6C;
    char pad70[0x28];
    int m_Field98;
    char pad9c[0x8c];
    int m_Field128;
    char pad12c[0x0c];
    int m_Field138[5];
    void sub_005D0030(int a1);
};

void Obj_005D0030::sub_005D0030(int a1) {
    ((Base_005A3990*)this)->sub_005A3990(a1);
    if (m_Field60 & 1) {
        if (m_Field6C) ((VA_005D0030*)m_Field6C)->v1(a1);
        if (m_Field98) ((VB_005D0030*)m_Field98)->v1(a1, 0);
        if (m_Field128) ((VA_005D0030*)m_Field128)->v1(a1);
        for (int i = 0; i < 5; i++)
            if (m_Field138[i]) ((VC_005D0030*)m_Field138[i])->v6(a1);
    }
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_35 (0x005D00B0, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a fixed-type helper object and starts or stops it based on the flag, after a base check.
// ============================================================================
// bin: pc
// va: 0x005D00B0
// what: Creates a fixed-type helper object and starts or stops it based on the flag, after a base check.
// tool: claude-haiku
extern "C" void sub_00430570();

struct Obj2 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj {
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005D00B0(int a1, int a2, int a3);
};

bool Obj::sub_005D00B0(int a1, int a2, int a3) {
  if (this->sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    char* x = (this != 0) ? ((char*)this + 0x64) : 0;
    Obj2* r = (Obj2*)((int (__stdcall*)(int, int, int))sub_00430570)(0xcc, (int)x, 0);
    r->sub_00430920();
    return false;
  }
  char* x = (this != 0) ? ((char*)this + 0x64) : 0;
  Obj2* r = (Obj2*)((int (__stdcall*)(int, int))sub_00430570)(0xcc, (int)x);
  r->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_00 (0x005D0120, 59 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: On message 204, sets a flag from a count and notifies the owning object.
// ============================================================================
// bin: pc
// va: 0x005D0120
// what: On message 204, sets a flag from a count and notifies the owning object.
// tool: claude-haiku
struct Target_005D0120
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
    virtual void vfunc_36(int, int);
};

class Class_005D0120
{
public:
    void sub_005D0120(int a1, int a2);
    char m_pad00[0x38];
    bool m_Field38; // +0x38
};

void Class_005D0120::sub_005D0120(int a1, int a2)
{
    if (a1 == 204) {
        m_Field38 = true;
        if (*(int*)(a2 + 8) > 0) {
            m_Field38 = false;
        }
        ((Target_005D0120*)((char*)this - 100))->vfunc_36(1, 1);
    }
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_00 (0x005D0240, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSelectionHUD::vfunc_00 (0x005D0240, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008297F0[];

class VehicleSelectionHUD
{
public:
    virtual void* vfunc_00();
};

void* VehicleSelectionHUD::vfunc_00()
{
    return DAT_008297F0;
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::vfunc_01 (0x005D0250, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSelectionHUD::vfunc_01 (0x005D0250, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D0270(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleSelectionHUD
{
public:
    virtual void vfunc_00();
    virtual VehicleSelectionHUD* vfunc_01(int a1);
};

VehicleSelectionHUD* VehicleSelectionHUD::vfunc_01(int a1)
{
    sub_005D0270();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

