// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageRewards.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 12 functions are matched.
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
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E4890
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E4890.cpp --va 0x005E4890 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@PauseMenuPageRewards@@|vfunc_45@PauseMenuPageRewards@' --size 49

// Same machine code as PauseMenuPageRewards::vfunc_45 (0x001CC780), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageRewards::vfunc_45 (0x005E4890, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
};

extern "C" bool __stdcall sub_005E1CE0(int);

class PauseMenuPageRewards {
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

bool PauseMenuPageRewards::vfunc_45(int a1) {
    if (sub_005E1CE0(a1)) {
        return true;
    }
    if (m_Field7C) {
        ((Object *)m_Field7C)->vfunc_00(1);
        m_Field7C = 0;
    }
    return false;
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_63 (0x005E4C10, 90 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Plays a sound when the state is one and the looked-up name for the current item is empty or excluded.
// ============================================================================
// bin: pc
// va: 0x005E4C10
// what: Plays a sound when the state is one and the looked-up name for the current item is empty or excluded.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E4C10.cpp --va 0x005E4C10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_63@PauseMenuPageRewards@@|vfunc_63@PauseMenuPageRewards@' --size 90

struct Unk_005E4C10 {
    char m_pad00[0x08]; // +0x00
    int m_Field08;      // +0x08
};

struct Field68 {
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
extern "C" int __fastcall sub_005DBF70(void *);

class Class_005E4C10 {
  public:
    void sub_005E4C10();
    char m_pad00[0x68]; // +0x00
    Field68 *m_Field68; // +0x68
    char m_pad6C[0x14]; // +0x6C
    int m_Field80;      // +0x80
};

void Class_005E4C10::sub_005E4C10() {
    if (m_Field80 == 1 && sub_005DBF70(m_Field68) > 0) {
        Unk_005E4C10 *ptr = (Unk_005E4C10 *)m_Field68->vfunc_07();
        if (!IsNonEmptyNonExcludedName(sub_00491A70((int)DAT_00759238, ptr->m_Field08))) {
            sub_00491A70((int)DAT_00759218, ptr->m_Field08);
            FrontendPlaySound((int)DAT_007503C8);
        }
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_64 (0x005E4C70, 268 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E4C70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E4C70.cpp --va 0x005E4C70 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_64@PauseMenuPageRewards@@|vfunc_64@PauseMenuPageRewards@' --size 268

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005E4C70 (PC 0x005E4C70, 268 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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

struct Unk_005E4C70 {
    char pad_00[0x14]; /* off 0x0 */
    Object m_Field14;  /* off 0x14 */
    void sub_005C5320();
};

struct Unk_005E4C70_2 {
    char pad_00[0x14]; /* off 0x0 */
    Object m_Field14;  /* off 0x14 */
};

struct Field84 {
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

extern "C" char DAT_007503C8[];
extern "C" char DAT_00759254[];
extern "C" int __cdecl sub_00491A70(int, int);
extern "C" int __cdecl sub_004A44D0(int);
extern "C" int __cdecl sub_004C05C0(int);

class Class_005E4C70 {
  public:
    int sub_005E4C70();
    void sub_005E48D0();
    void sub_005E4980(int);
    void sub_005E4A50(int);
    void sub_005E4B20(int);
    char m_pad00[0x68];      /* off 0x0 */
    Unk_005E4C70 *m_Field68; // +0x68
    char m_pad6C[0x10];      /* off 0x6C */
    int m_Field7C;           // +0x7C
    int m_Field80;           // +0x80
    Field84 *m_Field84;      // +0x84
    int m_Field88;           // +0x88
};

int Class_005E4C70::sub_005E4C70() {
    char buffer[32];
    int result;
    int value;

    result = m_Field80;
    if (result == 1) {
        m_Field80 = 2;
        if (m_Field7C) {
            result = (int)m_Field68;
            if (result) {
                m_Field68->m_Field14.vfunc_06(0);
                sub_005E4980(32);
                ((Unk_005E4C70_2 *)m_Field7C)->m_Field14.sub_005C50E0(0, 0);
                result = m_Field7C;
                ((Unk_005E4C70_2 *)result)->m_Field14.vfunc_06(1);
                value = m_Field88;
                if (m_Field88) {
                    if (m_Field84) {
                        ((Object *)value)->vfunc_17(1);
                        m_Field84->vfunc_17(0);
                    }
                }
            }
        }
        result = sub_004A44D0((int)DAT_007503C8);
        return result;
    }
    if (result == 2) {
        result = (int)(&buffer);
        sub_005E4A50(result);
        result = sub_00491A70((int)DAT_00759254, (int)(&buffer));
        result = sub_004C05C0(result);
        if ((unsigned char)result) {
            sub_005E48D0();
            sub_005E4980(32);
            m_Field68->m_Field14.sub_005C5ED0();
            m_Field68->sub_005C5320();
            sub_005E4B20(1);
            result = sub_004A44D0((int)DAT_007503C8);
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_65 (0x005E4D80, 40 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E4D80
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E4D80.cpp --va 0x005E4D80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_65@PauseMenuPageRewards@@|vfunc_65@PauseMenuPageRewards@' --size 40

// Same machine code as PauseMenuPageRewards::vfunc_65 (0x001CCBC0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageRewards::vfunc_65 (0x005E4D80, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007503C8[];
extern "C" int __cdecl sub_004A44D0(int);
extern "C" int __cdecl sub_005E1E20(void);
extern "C" void __stdcall sub_005E4B20(int);

class PauseMenuPageRewards {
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

void PauseMenuPageRewards::vfunc_65() {
    int value;

    value = m_Field80;
    if (value == 1) {
        sub_005E1E20();
    }
    if (value == 2) {
        sub_005E4B20(1);
        value = sub_004A44D0((int)DAT_007503C8);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_59 (0x005E4DB0, 136 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Cycles a selected character through a fixed ordering when the item is active, and plays a sound.
// ============================================================================
// bin: pc
// va: 0x005E4DB0
// what: Cycles a selected character through a fixed ordering when the item is active, and plays a sound.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E4DB0.cpp --va 0x005E4DB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_59@PauseMenuPageRewards@@|vfunc_59@PauseMenuPageRewards@' --size 136

extern "C" char DAT_0074d020[];
extern "C" void __cdecl FrontendPlaySound(const char *arg0);

struct Unk_005E4DB0_3 {
    char pad_00[0x08]; /* off 0x0 */
    int unk08;         /* off 0x8 */
};

struct Unk_005E4DB0_2 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual Unk_005E4DB0_3 *vfunc_07();
    void sub_005C5320();
};

struct Unk_005E4DB0 {
    int sub_005DBF70();
};

class Class_005E4DB0 {
  public:
    void sub_005E4DB0();
    void sub_005E1D80();
    void sub_005E4AD0();
    char pad_00[0x68];     /* off 0x0 */
    Unk_005E4DB0 *unk68;   /* off 0x68 */
    char pad_6C[0x10];     /* off 0x6C */
    Unk_005E4DB0_2 *unk7C; /* off 0x7C */
    int unk80;             /* off 0x80 */
};

void Class_005E4DB0::sub_005E4DB0() {
    if (this->unk7C == 0) {
        return;
    }
    Unk_005E4DB0 *ptr = this->unk68;
    if (ptr == 0) {
        return;
    }
    int val = this->unk80;
    if (val == 1) {
        if (ptr->sub_005DBF70() > 0) {
            sub_005E1D80();
            sub_005E4AD0();
        }
        return;
    }
    if (val != 2) {
        return;
    }
    Unk_005E4DB0_3 *ptr2 = this->unk7C->vfunc_07();
    if (ptr2 != 0) {
        int value = ptr2->unk08;
        if (value == 0x20) {
            value = 0x39;
        } else if (value == 0x30) {
            value = 0x5A;
        } else if (value == 0x41) {
            value = 0x20;
        } else {
            value = value - 1;
        }
        ptr2->unk08 = value;
    }
    Unk_005E4DB0_2 *ptr3 = this->unk7C;
    ptr3->sub_005C5320();
    FrontendPlaySound(DAT_0074d020);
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

// ============================================================================
// [VERIFIED] PauseMenuPageRewards::vfunc_44 (0x005E5280, 666 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds two seven-row pause-menu lists, initializes their text and selection, and configures the linked counter and visibility controls.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E5280.cpp --va 0x005E5280 --bin pc --match sub_005E5280@Root
// bin: pc
// what: Builds two seven-row pause-menu lists, initializes their text and selection, and configures the linked counter and visibility controls.
// va: 0x005E5280
// tool: gpt-6.1-sol
// how: read

extern "C"{
extern char DAT_00759400[],DAT_007593E4[],DAT_007393E4[],DAT_007593CC[],DAT_007593B8[],DAT_007593A4[],DAT_00759390[],DAT_00759380[],DAT_0075936C[],DAT_0075934C[],DAT_00759330[];
void* __cdecl sub_00438F20(const void*);
void* __cdecl sub_0043CC30(const void*);
void* __cdecl sub_0043CE20(unsigned,void*);
void* __cdecl sub_004C0D70(const void*,int);
}
#define ALLOC static void*operator new(unsigned n,void*h){return sub_0043CE20(n,h);}
struct Item{void sub_005C4980();};
struct List{
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void select(int);virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void enable(bool);
 void sub_005C50B0(void*);
 Item*sub_0058E810(void*);
 void sub_005C5ED0();
};
struct Class_005C60A0{
 char pad[0x14];List list;char rest[0x2c];
 Class_005C60A0(void*);
 ALLOC
 void sub_005C51E0(void*);
 void sub_005C5320();
 void*sub_005DBF70(int,int);
};
struct Class_005E5040{char data[0x44];Class_005E5040(void*,void*,void*);ALLOC};
struct Class_005E5130{char data[0x84];Class_005E5130(void*,void*);ALLOC};
struct Class_005E1ED0{char data[0xc];Class_005E1ED0(int);ALLOC};
struct Class_005C4710{char data[0x28];Class_005C4710();ALLOC;void sub_005C4CE0(void*,void*,void*);};
struct Widget{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void select(int);virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void enable(bool);};
struct PauseMenuPage{
 char pad[0x68];Class_005C60A0*left;Class_005C4710*layout;char pad70[0xc];Class_005C60A0*right;int state;Widget*w84,*w88;
 bool ActivateElement(void*);
};
struct Root:PauseMenuPage{
 bool sub_005E5280(int);
 void sub_005E48D0();void sub_005E4980(int);void sub_005E4AD0();
};
bool Root::sub_005E5280(int arg){
 if(ActivateElement((void*)arg))return true;
 w88=(Widget*)sub_00438F20(DAT_00759400);
 w84=(Widget*)sub_00438F20(DAT_007593E4);
 void*heap=sub_0043CC30(DAT_007393E4);
 left=new(heap)Class_005C60A0(heap);
 right=new(heap)Class_005C60A0(heap);
 List*A=&left->list;List*B=&right->list;
 unsigned i=1;arg=7;
 do{
 A->sub_005C50B0(new(heap)Class_005E5040(
 sub_00438F20(sub_004C0D70(DAT_007593A4,i)),
 sub_00438F20(sub_004C0D70(DAT_007593B8,i)),
 sub_00438F20(sub_004C0D70(DAT_007593CC,i))));
 B->sub_005C50B0(new(heap)Class_005E5130(
 sub_00438F20(sub_004C0D70(DAT_00759380,i)),
 sub_00438F20(sub_004C0D70(DAT_00759390,i))));
 right->sub_005C51E0(new(heap)Class_005E1ED0(0));
 ++i;
 }while(--arg);
 sub_005E48D0();sub_005E4980(0x20);
 A->sub_0058E810(sub_00438F20(DAT_0075936C))->sub_005C4980();
 A->sub_005C5ED0();B->sub_005C5ED0();
 left->sub_005C5320();right->sub_005C5320();
 layout=new(heap)Class_005C4710;
 layout->sub_005C4CE0(sub_00438F20(DAT_00759330),sub_00438F20(DAT_0075934C),left->sub_005DBF70(7,0));
 state=1;
 if(right&&left){
 right->list.select(0);left->list.select(1);
 sub_005E4AD0();
 if(w88&&w84){w88->enable(false);w84->enable(true);}
 }
 return false;
}

