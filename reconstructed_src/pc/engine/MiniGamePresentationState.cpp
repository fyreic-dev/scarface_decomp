// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MiniGamePresentationState.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MiniGamePresentationState::vfunc_06 (0x004F2100, 228 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F2100
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_004F2100 (PC 0x004F2100, 228 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073D8E8[];
extern "C" char DAT_0073D904[];
extern "C" char DAT_0073D920[];
extern "C" char DAT_0073D93C[];
extern "C" char DAT_0073D954[];
extern "C" char DAT_0073D970[];
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class Class_004F2100
{
public:
    int sub_004F2100();
    char m_pad00[0x8];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

int Class_004F2100::sub_004F2100()
{
    int r_eax;

    r_eax = m_Field0C;
    switch (r_eax) {
    case 0:
        goto L_16;
    case 1:
        goto L_34;
    case 2:
        goto L_52;
    case 3:
        goto L_70;
    case 4:
        goto L_8E;
    case 5:
        goto L_AC;
    default:
        goto L_C1;
    }
L_16:
    r_eax = sub_004922D0((int)DAT_0073D970, 0, 0, 0, -1);
    m_Field08 = 4;
    return r_eax;
L_34:
    r_eax = sub_004922D0((int)DAT_0073D954, 0, 0, 0, -1);
    m_Field08 = 4;
    return r_eax;
L_52:
    r_eax = sub_004922D0((int)DAT_0073D93C, 0, 0, 0, -1);
    m_Field08 = 4;
    return r_eax;
L_70:
    r_eax = sub_004922D0((int)DAT_0073D920, 0, 0, 0, -1);
    m_Field08 = 4;
    return r_eax;
L_8E:
    r_eax = sub_004922D0((int)DAT_0073D904, 0, 0, 0, -1);
    m_Field08 = 4;
    return r_eax;
L_AC:
    r_eax = sub_004922D0((int)DAT_0073D8E8, 0, 0, 0, -1);
L_C1:
    m_Field08 = 4;
    return r_eax;
}

// ============================================================================
// [VERIFIED] MiniGamePresentationState::vfunc_08 (0x004F21F0, 196 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F21F0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_004F21F0 (PC 0x004F21F0, 196 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073D990[];
extern "C" char DAT_0073D9AC[];
extern "C" char DAT_0073D9C8[];
extern "C" char DAT_0073D9DC[];
extern "C" char DAT_0073D9F4[];
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class Class_004F21F0
{
public:
    int sub_004F21F0();
    char m_pad00[0x8];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

int Class_004F21F0::sub_004F21F0()
{
    int r_eax;

    r_eax = m_Field0C;
    switch (r_eax) {
    case 0:
        goto L_16;
    case 1:
        goto L_34;
    case 2:
        goto L_52;
    case 3:
        goto L_A3;
    case 4:
        goto L_70;
    case 5:
        goto L_8E;
    default:
        goto L_A3;
    }
L_16:
    r_eax = sub_004922D0((int)DAT_0073D9F4, 0, 0, 0, -1);
    m_Field08 = 6;
    return r_eax;
L_34:
    r_eax = sub_004922D0((int)DAT_0073D9DC, 0, 0, 0, -1);
    m_Field08 = 6;
    return r_eax;
L_52:
    r_eax = sub_004922D0((int)DAT_0073D9C8, 0, 0, 0, -1);
    m_Field08 = 6;
    return r_eax;
L_70:
    r_eax = sub_004922D0((int)DAT_0073D9AC, 0, 0, 0, -1);
    m_Field08 = 6;
    return r_eax;
L_8E:
    r_eax = sub_004922D0((int)DAT_0073D990, 0, 0, 0, -1);
L_A3:
    m_Field08 = 6;
    return r_eax;
}

// ============================================================================
// [VERIFIED] MiniGamePresentationState::vfunc_10 (0x004F22C0, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F22C0.cpp --va 0x004F22C0 --bin pc --match 'vfunc_10@MiniGamePresentationState@@|vfunc_10@MiniGamePresentationState@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F22C0
// unit: same source as xb 0x0022DDC0 (MiniGamePresentationState::vfunc_10): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as MiniGamePresentationState::vfunc_10 (Proto 0x001ED030), which was matched first;
// its addresses and names were swapped for this function's.

// MiniGamePresentationState::vfunc_10 (Proto 0x0022DDC0, 47 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073DA0C[];
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);

class MiniGamePresentationState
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
    int m_Field04; // +0x04
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

void MiniGamePresentationState::vfunc_10()
{
    if (!m_Field0C) {
        sub_004922D0((int)DAT_0073DA0C, 0, 0, 0, -1);
    }
    m_Field08 = 8;
    m_Field04 = 4;
}

// ============================================================================
// [VERIFIED] MiniGamePresentationState::vfunc_12 (0x004F22F0, 316 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F22F0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_004F22F0 (PC 0x004F22F0, 316 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073DA28[];
extern "C" char DAT_0073DA48[];
extern "C" char DAT_0073DA64[];
extern "C" char DAT_0073DA80[];
extern "C" char DAT_0073DA9C[];
extern "C" char DAT_0073DAB4[];
extern "C" char DAT_0073DAC8[];
extern "C" char DAT_0073DAE4[];
extern "C" char DAT_0073DAFC[];
extern "C" char DAT_0073DB1C[];
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class Class_004F22F0
{
public:
    int sub_004F22F0();
    char m_pad00[0x8];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

int Class_004F22F0::sub_004F22F0()
{
    int r_eax;

    r_eax = m_Field0C;
    switch (r_eax) {
    case 0:
        sub_004922D0((int)DAT_0073DB1C, 0, 0, 0, -1);
        r_eax = sub_004922D0((int)DAT_0073DAFC, 0, 0, 0, -1);
        m_Field08 = 10;
        return r_eax;
    case 1:
        sub_004922D0((int)DAT_0073DAE4, 0, 0, 0, -1);
        r_eax = sub_004922D0((int)DAT_0073DAC8, 0, 0, 0, -1);
        m_Field08 = 10;
        return r_eax;
    case 2:
        sub_004922D0((int)DAT_0073DAB4, 0, 0, 0, -1);
        r_eax = sub_004922D0((int)DAT_0073DA9C, 0, 0, 0, -1);
        m_Field08 = 10;
        return r_eax;
    case 3:
        r_eax = sub_004922D0((int)DAT_0073DA80, 0, 0, 0, -1);
        m_Field08 = 10;
        return r_eax;
    case 4:
        sub_004922D0((int)DAT_0073DA64, 0, 0, 0, -1);
        r_eax = sub_004922D0((int)DAT_0073DA48, 0, 0, 0, -1);
        m_Field08 = 10;
        return r_eax;
    case 5:
        sub_004922D0((int)DAT_0073DA64, 0, 0, 0, -1);
        r_eax = sub_004922D0((int)DAT_0073DA28, 0, 0, 0, -1);
    default:
        goto L_11B;
    }
L_11B:
    m_Field08 = 10;
    return r_eax;
}

// ============================================================================
// [VERIFIED] MiniGamePresentationState::vfunc_05 (0x004F3100, 216 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F3100
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_004F3100 (PC 0x004F3100, 216 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073DE10[];
extern "C" char DAT_0073DE30[];
extern "C" char DAT_0073DE50[];
extern "C" char DAT_0073DE6C[];
extern "C" char DAT_0073DE8C[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class Class_004F3100
{
public:
    int sub_004F3100();
    char m_pad00[0x8];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

int Class_004F3100::sub_004F3100()
{
    int r_eax;

    r_eax = DAT_00822C18;
    if (*(int*)(r_eax + 20) != *(int*)(r_eax + 24)) goto L_BB;
    r_eax = m_Field0C;
    switch (r_eax) {
    case 0:
        goto L_27;
    case 1:
        goto L_45;
    case 2:
        goto L_63;
    case 3:
        goto L_B4;
    case 4:
        goto L_81;
    case 5:
        goto L_9F;
    default:
        goto L_B4;
    }
L_27:
    r_eax = sub_004922D0((int)DAT_0073DE8C, 0, 0, 0, -1);
    m_Field08 = 3;
    return r_eax;
L_45:
    r_eax = sub_004922D0((int)DAT_0073DE6C, 0, 0, 0, -1);
    m_Field08 = 3;
    return r_eax;
L_63:
    r_eax = sub_004922D0((int)DAT_0073DE50, 0, 0, 0, -1);
    m_Field08 = 3;
    return r_eax;
L_81:
    r_eax = sub_004922D0((int)DAT_0073DE30, 0, 0, 0, -1);
    m_Field08 = 3;
    return r_eax;
L_9F:
    r_eax = sub_004922D0((int)DAT_0073DE10, 0, 0, 0, -1);
L_B4:
    m_Field08 = 3;
L_BB:
    return r_eax;
}

// ============================================================================
// [VERIFIED] MiniGamePresentationState::vfunc_07 (0x004F31E0, 244 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs a script command picked by a stored index when two state counters match, then sets the index to five.
// ============================================================================
// bin: pc
// va: 0x004F31E0
// what: Runs a script command picked by a stored index when two state counters match, then sets the index to five.
// how: read
// tool: claude-haiku
namespace Con {
void __cdecl evaluate(const char* s, int a, int b, int c, int d);
}

extern "C" char DAT_0073DED0;
extern "C" char DAT_0073DEB0;
extern "C" char DAT_0073DEF0;
extern "C" char DAT_0073DF10;
extern "C" char DAT_0073DF2C;
extern "C" char DAT_0073DF4C;
extern "C" int DAT_00822C18;

class Class_004F31E0
{
public:
    void sub_004F31E0();
    char m_pad00[0x8];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

void Class_004F31E0::sub_004F31E0()
{
    int* st = (int*)DAT_00822C18;
    if (st[5] != st[6]) {
        return;
    }
    switch ((unsigned int)m_Field0C) {
    case 0:
        Con::evaluate((const char*)&DAT_0073DF4C, 0, 0, 0, -1);
        break;
    case 1:
        Con::evaluate((const char*)&DAT_0073DF2C, 0, 0, 0, -1);
        break;
    case 2:
        Con::evaluate((const char*)&DAT_0073DF10, 0, 0, 0, -1);
        break;
    case 3:
        Con::evaluate((const char*)&DAT_0073DEF0, 0, 0, 0, -1);
        break;
    case 4:
        Con::evaluate((const char*)&DAT_0073DED0, 0, 0, 0, -1);
        break;
    case 5:
        Con::evaluate((const char*)&DAT_0073DEB0, 0, 0, 0, -1);
        break;
    default:
        break;
    }
    m_Field08 = 5;
}

// ============================================================================
// [VERIFIED] MiniGamePresentationState::vfunc_11 (0x004F32E0, 168 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F32E0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_004F32E0 (PC 0x004F32E0, 168 bytes)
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
    virtual int vfunc_30(int);
    virtual void vfunc_31();
    virtual int vfunc_32(int);
    int sub_004BF5D0(int);
};

extern "C" Object DAT_00822C40;
extern "C" int DAT_00822C44;
extern "C" Object DAT_00822C48;
extern "C" int DAT_00822C4C;
extern "C" Object DAT_00822C50;
extern "C" int DAT_00822C54;
extern "C" Object DAT_00822C58;
extern "C" int DAT_00822C5C;

class Class_004F32E0
{
public:
    int sub_004F32E0(int a1);
    char m_pad00[0xC];
    int m_Field0C; // +0x0C
};

int Class_004F32E0::sub_004F32E0(int a1)
{
    int r_eax;

    r_eax = m_Field0C;
    switch (r_eax) {
    case 0:
        goto L_13;
    case 1:
        goto L_2A;
    case 2:
        goto L_42;
    case 3:
        goto L_8D;
    case 4:
        goto L_5D;
    case 5:
        goto L_75;
    default:
        goto L_8D;
    }
L_13:
    r_eax = DAT_00822C4C;
    r_eax = DAT_00822C48.sub_004BF5D0(r_eax);
    return ((Object*)r_eax)->vfunc_30(a1);
L_2A:
    r_eax = DAT_00822C50.sub_004BF5D0(DAT_00822C54);
    return ((Object*)r_eax)->vfunc_30(a1);
L_42:
    r_eax = DAT_00822C58.sub_004BF5D0(DAT_00822C5C);
    return ((Object*)r_eax)->vfunc_32(a1);
L_5D:
    r_eax = DAT_00822C40.sub_004BF5D0(DAT_00822C44);
    return ((Object*)r_eax)->vfunc_30(a1);
L_75:
    r_eax = DAT_00822C40.sub_004BF5D0(DAT_00822C44);
    return ((Object*)r_eax)->vfunc_30(a1);
L_8D:
    return r_eax;
}

// ============================================================================
// [VERIFIED] MiniGamePresentationState::vfunc_13 (0x004F3390, 138 B)
// By: xRostro | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F3390.cpp --va 0x004F3390 --bin pc --match 'sub_004F3390' --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
// bin: pc
// va: 0x004F3390
// tool: Claude Opus 5.5
// Same shape as sub_004F2F20 (ExoticsPresentationState), with one name looked up instead of two.
extern "C" int DAT_0080ac04;
extern "C" int DAT_00827514;
extern "C" int DAT_00822c18;
extern "C" int DAT_00827508;
extern "C" int DAT_007c7d80;
extern "C" char DAT_0073ddfc[];

extern "C" int sub_0043CC30(int a);
extern "C" void sub_0043CEC0(int a);
extern "C" void sub_005E1BB0(int a);

struct Dummy_E { void sub_005A51C0(); };

struct MiniGamePresentationState {
    char m_pad00[4];
    int m_Field04;
    int m_Field08;
    void sub_004F3390();
};

void MiniGamePresentationState::sub_004F3390()
{
    int* g = (int*)DAT_0080ac04;
    bool body;
    if (*(int*)((char*)g + 0x50) == 1 && !(DAT_00827514 != 0 && *(int*)(DAT_00827514 + 0x9c) == 1)) {
        body = (*(int*)(DAT_00822c18 + 0x24) == *(int*)(DAT_00822c18 + 0x28));
    } else {
        body = (*(int*)(DAT_00822c18 + 0x24) == *(int*)(DAT_00822c18 + 0x28)) &&
               (*(int*)(DAT_00822c18 + 0x34) == *(int*)(DAT_00822c18 + 0x38));
    }
    if (!body) return;
    if (DAT_00827508 != 0) {
        ((Dummy_E*)DAT_00827508)->sub_005A51C0();
    }
    int b = sub_0043CC30((int)DAT_0073ddfc);
    sub_0043CEC0(b);
    sub_005E1BB0(DAT_007c7d80);
    m_Field08 = 0;
    m_Field04 = 0;
}

