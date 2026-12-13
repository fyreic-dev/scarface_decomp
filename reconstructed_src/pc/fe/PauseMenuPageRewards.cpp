// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageRewards.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 11 of 12 functions matched (91.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_00 (0x005E4810, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageRewards::vfunc_00 (0x005E4810, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AAF4[];

class PauseMenuPageRewards
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageRewards::vfunc_00()
{
    return DAT_0082AAF4;
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_45 (0x005E4890, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseMenuPageRewards::vfunc_45 (0x001CC780), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageRewards::vfunc_45 (0x005E4890, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00(int);
};

extern "C" bool __stdcall sub_005E1CE0(int);

class PauseMenuPageRewards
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
    char m_pad04[0x78];
    int m_Field7C; // +0x7C
};

bool PauseMenuPageRewards::vfunc_45(int a1)
{
    int t2;

    if (sub_005E1CE0(a1)) {
        return true;
    }
    t2 = m_Field7C;
    if (m_Field7C) {
        ((Object*)t2)->vfunc_00(1);
        m_Field7C = 0;
    }
    return false;
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_63 (0x005E4C10, 90 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Plays a sound when the state is one and the looked-up name for the current item is empty or excluded.
// ============================================================================
// bin: pc
// va: 0x005E4C10
// what: Plays a sound when the state is one and the looked-up name for the current item is empty or excluded.
// how: read
// tool: claude-haiku
struct Field68
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
};

extern "C" char DAT_007503C8[];
extern "C" char DAT_00759218[];
extern "C" char DAT_00759238[];
extern "C" void __cdecl FrontendPlaySound(int);
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int);
extern "C" int __cdecl sub_00491A70(int, int);
extern "C" int __fastcall sub_005DBF70(void*);

class Class_005E4C10
{
public:
    void sub_005E4C10();
    char m_pad00[0x68];
    Field68* m_Field68; // +0x68
    char m_pad6C[0x14];
    int m_Field80; // +0x80
};

void Class_005E4C10::sub_005E4C10()
{
    if (m_Field80 == 1) {
        if (sub_005DBF70(m_Field68) > 0) {
            int t2 = m_Field68->vfunc_07();
            if (!IsNonEmptyNonExcludedName(sub_00491A70((int)DAT_00759238, *(int*)(t2 + 8)))) {
                sub_00491A70((int)DAT_00759218, *(int*)(t2 + 8));
                FrontendPlaySound((int)DAT_007503C8);
            }
        }
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_64 (0x005E4C70, 268 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E4C70
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005E4C70 (PC 0x005E4C70, 268 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field68
{
    void sub_005C5320();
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
    virtual void vfunc_17(int);
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int);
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
    void sub_005C50E0(int, int);
    void sub_005C5ED0();
};

extern "C" char DAT_007503C8[];
extern "C" char DAT_00759254[];
extern "C" int __cdecl sub_00491A70(int, int);
extern "C" int __cdecl sub_004A44D0(int);
extern "C" int __cdecl sub_004C05C0(int);

class Class_005E4C70
{
public:
    int sub_005E4C70();
    void sub_005E48D0();
    void sub_005E4980(int);
    void sub_005E4A50(int);
    void sub_005E4B20(int);
    char m_pad00[0x68];
    Field68* m_Field68; // +0x68
    char m_pad6C[0x10];
    int m_Field7C; // +0x7C
    int m_Field80; // +0x80
    Field84* m_Field84; // +0x84
    int m_Field88; // +0x88
};

int Class_005E4C70::sub_005E4C70()
{
    char local_20[32];
    int r_eax, t6;

    r_eax = m_Field80;
    if (r_eax == 1) {
        m_Field80 = 2;
        if (!m_Field7C) goto L_FA;
        r_eax = (int)m_Field68;
        if (!r_eax) goto L_FA;
        ((Object*)(r_eax + 20))->vfunc_06(0);
        sub_005E4980(32);
        ((Object*)(m_Field7C + 20))->sub_005C50E0(0, 0);
        r_eax = m_Field7C;
        ((Object*)(r_eax + 20))->vfunc_06(1);
        t6 = m_Field88;
        if (!m_Field88) goto L_FA;
        if (!m_Field84) goto L_FA;
        ((Object*)t6)->vfunc_17(1);
        m_Field84->vfunc_17(0);
        r_eax = sub_004A44D0((int)DAT_007503C8);
        return r_eax;
    }
    if (r_eax != 2) goto L_107;
    r_eax = (int)(&local_20);
    sub_005E4A50(r_eax);
    r_eax = sub_00491A70((int)DAT_00759254, (int)(&local_20));
    r_eax = sub_004C05C0(r_eax);
    if (!((unsigned char)r_eax)) goto L_107;
    sub_005E48D0();
    sub_005E4980(32);
    ((Object*)((int)m_Field68 + 20))->sub_005C5ED0();
    m_Field68->sub_005C5320();
    sub_005E4B20(1);
L_FA:
    r_eax = sub_004A44D0((int)DAT_007503C8);
L_107:
    return r_eax;
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_65 (0x005E4D80, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseMenuPageRewards::vfunc_65 (0x001CCBC0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageRewards::vfunc_65 (0x005E4D80, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007503C8[];
extern "C" int __cdecl sub_004A44D0(int);
extern "C" int __cdecl sub_005E1E20(void);
extern "C" void __stdcall sub_005E4B20(int);

class PauseMenuPageRewards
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
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

void PauseMenuPageRewards::vfunc_65()
{
    int r_eax;

    r_eax = m_Field80;
    if (r_eax == 1) {
        sub_005E1E20();
    }
    if (r_eax == 2) {
        sub_005E4B20(1);
        r_eax = sub_004A44D0((int)DAT_007503C8);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_59 (0x005E4DB0, 136 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Cycles a selected character through a fixed ordering when the item is active, and plays a sound.
// ============================================================================
// bin: pc
// va: 0x005E4DB0
// what: Cycles a selected character through a fixed ordering when the item is active, and plays a sound.
// tool: claude-haiku
extern "C" char DAT_0074d020[];
extern "C" void __cdecl FrontendPlaySound(int a);

struct Obj68 { int sub_005DBF70(); };

struct VB {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual char* v7();
};

struct DS7c { void sub_005C5320(); };

class sub_005E4DB0_Obj {
public:
    void sub_005E4DB0();
    void sub_005E1D80();
    void sub_005E4AD0();
};

void sub_005E4DB0_Obj::sub_005E4DB0()
{
    char* s = (char*)this;
    if (*(int*)(s + 0x7c) == 0) return;
    int o68 = *(int*)(s + 0x68);
    if (o68 == 0) return;
    int e80 = *(int*)(s + 0x80);
    if (e80 == 1) {
        if (((Obj68*)o68)->sub_005DBF70() > 0) {
            sub_005E1D80();
            return sub_005E4AD0();
        }
        return;
    }
    if (e80 != 2) return;
    char* r = ((VB*)*(int*)(s + 0x7c))->v7();
    if (r) {
        int c = *(int*)(r + 8);
        if (c == 0x20) {
            c = 0x39;
        } else if (c == 0x30) {
            c = 0x5a;
        } else if (c == 0x41) {
            c = 0x20;
        } else {
            c = c - 1;
        }
        *(int*)(r + 8) = c;
    }
    ((DS7c*)*(int*)(s + 0x7c))->sub_005C5320();
    FrontendPlaySound((int)DAT_0074d020);
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_60 (0x005E4E40, 136 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably cycles a character selector through space, A-Z and 0-9 with a sound in one mode, and runs list actions in the other.
// ============================================================================
// bin: pc
// va: 0x005E4E40
// what: Probably cycles a character selector through space, A-Z and 0-9 with a sound in one mode, and runs list actions in the other.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_0074D020[];
extern "C" void __cdecl FrontendPlaySound(char*);

class Unk_005E4E40_3 {
  public:
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
};

class Unk_005E4E40_2 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual Unk_005E4E40_3 *vfunc_07();
    void sub_005C5320();
};

class Unk_005E4E40 {
  public:
    int sub_005DBF70();
};

class Class_005E4E40 {
  public:
    void sub_005E4E40();
    void sub_005E1DD0();
    void sub_005E4AD0();
    char pad_00[0x68]; /* off 0x0 */
    void *unk68;       /* off 0x68 */
    char pad_6C[0x10]; /* off 0x6C */
    void *unk7C;       /* off 0x7C */
    int unk80;         /* off 0x80 */
};

void Class_005E4E40::sub_005E4E40() {
    if (unk7C == 0 || unk68 == 0) {
        return;
    }
    if (unk80 == 1) {
        if (((Unk_005E4E40 *)unk68)->sub_005DBF70() > 0) {
            sub_005E1DD0();
            sub_005E4AD0();
        }
        return;
    }
    if (unk80 == 2) {
        Unk_005E4E40_3 *ptr = ((Unk_005E4E40_2 *)unk7C)->vfunc_07();
        if (ptr != 0) {
            int value = ptr->unk08;
            if (value == 0x20) {
                value = 0x41;
            } else if (value == 0x39) {
                value = 0x20;
            } else if (value == 0x5A) {
                value = 0x30;
            } else {
                value = value + 1;
            }
            ptr->unk08 = value;
        }
        ((Unk_005E4E40_2 *)unk7C)->sub_005C5320();
        FrontendPlaySound(DAT_0074D020);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_61 (0x005E4ED0, 147 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably runs a menu step: in one mode validates an entry name and clears the list, in the other it forwards a selection.
// ============================================================================
// bin: pc
// va: 0x005E4ED0
// what: Probably runs a menu step: in one mode validates an entry name and clears the list, in the other it forwards a selection.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_00759098[];
extern "C" char DAT_00759238[];
extern "C" char DAT_00759278[];
extern "C" int __cdecl sub_00491A70(int, int);
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int);

struct Unk_005E4ED0_2 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
};

struct Unk_005E4ED0 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int, int);
    virtual void vfunc_03();
    virtual void vfunc_04(int, int);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual Unk_005E4ED0_2 *vfunc_07();
    int sub_005DBF70();
    void sub_005C5320();
};

class Class_005E4ED0 {
  public:
    void sub_005E4ED0();
    char m_pad00[0x68];        /* off 0x0 */
    Unk_005E4ED0 *m_Field68;  /* off 0x68 */
    char m_pad6C[0x10];        /* off 0x6C */
    Unk_005E4ED0 *m_Field7C;  /* off 0x7C */
    int m_Field80;             /* off 0x80 */
};

void Class_005E4ED0::sub_005E4ED0() {
    Unk_005E4ED0 *ptr;
    Unk_005E4ED0_2 *obj;
    int value;

    if (m_Field7C && m_Field68) {
        m_Field68->vfunc_04(0, (int)DAT_00759098);
        value = m_Field80;
        if (value == 1) {
            if (m_Field68->sub_005DBF70() > 0) {
                obj = m_Field68->vfunc_07();
                if (IsNonEmptyNonExcludedName(sub_00491A70((int)DAT_00759238, obj->unk08))) {
                    sub_00491A70((int)DAT_00759278, obj->unk08);
                    m_Field68->sub_005C5320();
                    return;
                }
            }
        } else if (value == 2) {
            ptr = m_Field7C;
            ptr->vfunc_02(0, (int)DAT_00759098);
        }
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_62 (0x005E4F70, 147 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably updates the text for the current state and triggers a follow-up when a looked-up name is non-empty.
// ============================================================================
// bin: pc
// va: 0x005E4F70
// what: Probably updates the text for the current state and triggers a follow-up when a looked-up name is non-empty.
// how: read
// tool: claude-haiku
extern "C" char DAT_00759098[];
extern "C" char DAT_00759238[];
extern "C" char DAT_00759278[];
extern "C" int __cdecl sub_00491A70(char *, int);
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int);

struct Obj_005E4F70
{
    char pad[8];
    int m_Field8;
};

class VA_005E4F70
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(int, char *);
    virtual void v4();
    virtual void v5(int, char *);
    virtual void v6();
    virtual Obj_005E4F70 *v7();
};

class Class_005DBF70
{
public:
    int sub_005DBF70();
};

class Class_005C5320
{
public:
    void sub_005C5320();
};

class Class_005E4F70
{
public:
    void sub_005E4F70();
    char m_pad00[0x68];
    int m_Field68;
    char m_pad6C[0x10];
    int m_Field7C;
    int m_Field80;
};

void Class_005E4F70::sub_005E4F70()
{
    if (m_Field7C == 0) return;
    if (m_Field68 == 0) return;
    ((VA_005E4F70 *)m_Field68)->v5(0, DAT_00759098);
    if (m_Field80 == 1) {
        if (((Class_005DBF70 *)m_Field68)->sub_005DBF70() > 0) {
            Obj_005E4F70 *o = ((VA_005E4F70 *)m_Field68)->v7();
            if (IsNonEmptyNonExcludedName(sub_00491A70(DAT_00759238, o->m_Field8))) {
                sub_00491A70(DAT_00759278, o->m_Field8);
                ((Class_005C5320 *)m_Field68)->sub_005C5320();
            }
        }
    } else if (m_Field80 == 2) {
        ((VA_005E4F70 *)m_Field7C)->v3(0, DAT_00759098);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_54 (0x005E5010, 34 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs a base routine, then notifies a linked object with this value.
// ============================================================================
// bin: pc
// va: 0x005E5010
// what: Runs a base routine, then notifies a linked object with this value.
// tool: claude-haiku
struct Field7C_005E5010
{
    virtual void vfunc_00();
    virtual void vfunc_01(int a);
};

class Class_005E5010
{
public:
    void sub_005E5010(int a1);
    void sub_005E1C10(int a);
    char m_pad00[0x7C];
    Field7C_005E5010* m_Field7C;
};

void Class_005E5010::sub_005E5010(int a1)
{
    sub_005E1C10(a1);
    if (m_Field7C) {
        m_Field7C->vfunc_01(a1);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_01 (0x005E5260, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageRewards::vfunc_01 (0x005E5260, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E4820(void);
extern "C" void __cdecl sub_0043CE70(int);

class PauseMenuPageRewards
{
public:
    virtual void vfunc_00();
    virtual PauseMenuPageRewards* vfunc_01(int a1);
};

PauseMenuPageRewards* PauseMenuPageRewards::vfunc_01(int a1)
{
    sub_005E4820();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

