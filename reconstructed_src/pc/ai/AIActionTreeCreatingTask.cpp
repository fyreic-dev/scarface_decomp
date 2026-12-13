// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionTreeCreatingTask.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 11 of 15 functions matched (73.33%). NOT COMPLETE YET.
// The 4 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_00 (0x004F7B60, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether sub_000CA1C0 on the member at +0x108 answers no.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F7B60.cpp --va 0x004F7B60 --bin pc --match 'vfunc_00@AIActionTreeCreatingTask@@|vfunc_00@AIActionTreeCreatingTask@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F7B60
// what: Says whether sub_000CA1C0 on the member at +0x108 answers no.
// how: twin
// unit: same source as xb 0x000EF270 (AIActionTreeCreatingTask::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'not of a member's answer', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Member_004F7B60
{
public:
    bool sub_00401220();
};

class Class_004F7B60
{
public:
    int sub_004F7B60();
    char m_pad00[0x108];
    Member_004F7B60 m_Field108; // +0x108
};

int Class_004F7B60::sub_004F7B60()
{
    return !m_Field108.sub_00401220();
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_40 (0x004F7D30, 84 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F7D30.cpp --va 0x004F7D30 --bin pc --match 'vfunc_40@AIActionTreeCreatingTask@@|vfunc_40@AIActionTreeCreatingTask@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F7D30
// unit: same source as xb 0x000EF380 (AIActionTreeCreatingTask::vfunc_40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// AIActionTreeCreatingTask::vfunc_40 (0x000EF380, 83 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field5C
{
    int sub_0052C360();
};

extern "C" int DAT_0080AC04;
extern "C" bool __cdecl sub_00535EE0(int, int);
extern "C" int __cdecl sub_00535F20(void);

class AIActionTreeCreatingTask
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
    virtual int vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual int vfunc_44();
    char m_pad04[0x54];
    int m_Field58; // +0x58
    Field5C m_Field5C; // +0x5C
    char m_pad5D[0x3];
    int m_Field60; // +0x60
};

int AIActionTreeCreatingTask::vfunc_40()
{
    int r_edi, t5;

    r_edi = vfunc_44();
    if (r_edi > 0) {
        if (!m_Field58) goto L_4E;
        if (!sub_00535EE0((int)(&m_Field60), 2000)) {
            t5 = *(int*)(DAT_0080AC04 + 44);
            if (m_Field5C.sub_0052C360() <= t5) goto L_4E;
        }
        return sub_00535F20() + 1;
    }
L_4E:
    return r_edi;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_02 (0x004F7DD0, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIActionTreeCreatingTask::vfunc_02 (0x00123920), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_02 (0x004F7DD0, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004015D0();
};

extern "C" int DAT_00825A78;

class AIActionTreeCreatingTask
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02(int a1);
};

int AIActionTreeCreatingTask::vfunc_02(int a1)
{
    *(int*)a1 = *(int*)(DAT_00825A78 + 16);
    *(int*)(a1 + 16) = 0;
    ((Object*)a1)->sub_004015D0();
    return a1;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_00 (0x004F8740, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_00 (0x004F8740, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823FD8[];

class AIActionTreeCreatingTask
{
public:
    virtual void* vfunc_00();
};

void* AIActionTreeCreatingTask::vfunc_00()
{
    return DAT_00823FD8;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_01 (0x004F8750, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_01 (0x004F8750, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F8770(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIActionTreeCreatingTask
{
public:
    virtual void vfunc_00();
    virtual AIActionTreeCreatingTask* vfunc_01(int a1);
};

AIActionTreeCreatingTask* AIActionTreeCreatingTask::vfunc_01(int a1)
{
    sub_004F8770();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_30 (0x0050EDB0, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores the result of virtual 36 in flag bit 1 of the byte at +0x37, then calls virtual 37.
// ============================================================================
// bin: pc
// va: 0x0050EDB0
// what: Stores the result of virtual 36 in flag bit 1 of the byte at +0x37, then calls virtual 37.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class AIActionTreeCreatingTask {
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
    virtual bool vfunc_36();
    virtual void vfunc_37();
    char pad[0x33];
    unsigned char m_b0 : 1;
    unsigned char m_b1 : 1;
};
void AIActionTreeCreatingTask::vfunc_30() { m_b1 = vfunc_36(); vfunc_37(); }

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_31 (0x0050EDD0, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIActionTreeCreatingTask::vfunc_31 (0x001065C0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_31 (0x0050EDD0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AIActionTreeCreatingTask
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
    char m_pad04[0x44];
    bool m_Field48; // +0x48
};

void AIActionTreeCreatingTask::vfunc_31()
{
    m_Field48 = false;
    vfunc_39();
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_29 (0x0050F0B0, 67 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIActionTreeCreatingTask::vfunc_29 (0x001067B0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x0050F0B0
// what: 
// tool: the portal's starter code (no AI)

// AIActionTreeCreatingTask::vfunc_29 (0x0050F0B0, 67 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

class AIActionTreeCreatingTask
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
    virtual bool vfunc_29();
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
    virtual bool vfunc_43();
    char m_pad04[0x34];
    int m_Field38; // +0x38
    int m_Field3C; // +0x3C
    char m_pad40[0x9];
    unsigned char m_Field49; // +0x49
};

bool AIActionTreeCreatingTask::vfunc_29()
{
    int r_ebx, r_esi;
    bool t4;

    r_ebx = m_Field3C;
    r_esi = m_Field38;
    if (r_esi != r_ebx) {
        do {
            ((Object*)*(int*)r_esi)->vfunc_02();
            r_esi += 4;
        } while (r_esi != r_ebx);
    }
    vfunc_38();
    vfunc_42();
    t4 = vfunc_43();
    m_Field49 = t4;
    return t4;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_35 (0x0050F100, 51 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIActionTreeCreatingTask::vfunc_32 (Proto 0x000EFDC0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_35 (Proto 0x0050F100, 51 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

extern "C" int __cdecl sub_00443A00(int);

class AIActionTreeCreatingTask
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
};

void AIActionTreeCreatingTask::vfunc_35()
{
    int r_ebx, r_edi, r_esi, t2;

    r_esi = (int)this;
    t2 = sub_00443A00(*(int*)(r_esi + 32));
    r_edi = *(int*)(r_esi + 60);
    r_esi = *(int*)(r_esi + 56);
    r_ebx = t2;
    if (r_esi != r_edi) {
        do {
            ((Object*)*(int*)r_esi)->vfunc_01(r_ebx);
            r_esi += 4;
        } while (r_esi != r_edi);
    }
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_01 (0x00534550, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_RunToAssistCorpse::vfunc_01 (Proto 0x0010B960), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_01 (Proto 0x00534550, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0050D6B0();
};

class AIActionTreeCreatingTask
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void AIActionTreeCreatingTask::vfunc_01()
{
    ((Object*)(int)this + -84)->sub_0050D6B0();
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_03 (0x00534780, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_03 (0x00534780, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00763E28;

class AIActionTreeCreatingTask
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float vfunc_03();
};

float AIActionTreeCreatingTask::vfunc_03()
{
    return DAT_00763E28;
}

