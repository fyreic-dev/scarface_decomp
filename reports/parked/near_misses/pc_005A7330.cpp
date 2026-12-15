// MATCHED 15 December 2026, waiting to be recorded: the research swarm (T6) closed it with `IntimidationHUD* self = this;`
// and every member access and member call through `self->`. This file can go once the registry has it.
// PARKED at 1163/1165 bytes (/G7), Claude Opus 5.5, writer run 10 (2026-12-11). IntimidationHUD::vfunc_29: looks up the
// HUD's text and sprite parts by name, reads the meter's position and size, and lays out the three bar segments.
// From the starter's 579: byte members passed as unsigned char, positions/sizes as short (getters take short*,
// setters short), the m_E0/x division and the /16 written as signed short division, and the stores in the order
// D4, D6, D8, DA.
// Left: at +0x270 the game loads m_E0 into ecx and m_D4 into edi for `m_D4 + m_E0`; ours loads them the other way round.
// Tried without gain: operand order, a separate int or short local, +=, casts, moving the sum (worse).
// bin: pc
// va: 0x005A7330
// what: 
// tool: 

// IntimidationHUD::vfunc_29 (PC 0x005A7330, 1165 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).
// Note: eax is not known here (left as 0).
// Note: edx is not known here (left as 0).
// Note: ecx is not known here (left as 0).

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(float);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09(int);
    virtual void vfunc_10(int);
    virtual void vfunc_11(int, int, int);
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
    virtual void vfunc_29(unsigned char alpha);
    virtual void vfunc_30();
    virtual void vfunc_31(unsigned char, unsigned char, unsigned char);
    virtual void vfunc_32();
    virtual void vfunc_33(short, short);
    virtual void vfunc_34(short*, short*);
    virtual void vfunc_35(short, short);
    virtual void vfunc_36(short*, short*);
    void sub_00438190(int);
};

extern "C" char DAT_0074E988[];
extern "C" char DAT_0074E9A0[];
extern "C" char DAT_0074E9B4[];
extern "C" char DAT_0074E9D0[];
extern "C" char DAT_0074E9E8[];
extern "C" char DAT_0074EA00[];
extern "C" char DAT_0074EA18[];
extern "C" char DAT_0074EA34[];
extern "C" char DAT_0074EA50[];
extern "C" char DAT_0074EA70[];
extern "C" char DAT_0074EA90[];
extern "C" char DAT_0074EAB0[];
extern "C" char DAT_0074EACC[];
extern "C" char DAT_0074EAE8[];
extern "C" char DAT_0074EB04[];
extern "C" char DAT_0074EB1C[];
extern "C" char DAT_0074EB3C[];
extern "C" char DAT_0074EB58[];
extern "C" char DAT_0074EB70[];
extern "C" char DAT_0074EB88[];
extern "C" char DAT_0074EBA0[];
extern "C" char DAT_0074EBBC[];
extern "C" char DAT_0074EBD4[];
int __cdecl sub_00438F20(int);
void __cdecl sub_005A3870(void);

class Class_005A2390
{
public:
    Class_005A2390();
    char m_pad00[0x24];
};

class IntimidationHUD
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
    char m_pad04[0x60];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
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
    int m_Field98; // +0x98
    int m_Field9C; // +0x9C
    int m_FieldA0; // +0xA0
    int m_FieldA4; // +0xA4
    int m_FieldA8; // +0xA8
    int m_FieldAC; // +0xAC
    int m_FieldB0; // +0xB0
    int m_FieldB4; // +0xB4
    int m_FieldB8; // +0xB8
    int m_FieldBC; // +0xBC
    unsigned char m_FieldC0; // +0xC0
    unsigned char m_FieldC1; // +0xC1
    unsigned char m_FieldC2; // +0xC2
    unsigned char m_FieldC3; // +0xC3
    unsigned char m_FieldC4; // +0xC4
    char m_padC5[0xF];
    short m_FieldD4; // +0xD4
    short m_FieldD6; // +0xD6
    short m_FieldD8; // +0xD8
    short m_FieldDA; // +0xDA
    char m_padDC[0x2];
    short m_FieldDE; // +0xDE
    short m_FieldE0; // +0xE0
    short m_FieldE2; // +0xE2
    short m_FieldE4; // +0xE4
    short m_FieldE6; // +0xE6
    char m_padE8[0x4];
    int m_FieldEC; // +0xEC
    int m_FieldF0; // +0xF0
    char m_padF4[0x4];
    int m_FieldF8; // +0xF8
};

void IntimidationHUD::vfunc_29()
{
    int local_14[2], local_18, local_1C, local_20, r_eax, r_ebx, r_ecx, r_edi, t29, t32, t38, t39, t43, t53, t60;

    r_ecx = (int)this;
    sub_005A3870();
    r_eax = sub_00438F20((int)DAT_0074EBD4);
    m_Field64 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EBBC);
    m_Field68 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EBA0);
    m_Field6C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EB88);
    m_Field74 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EB70);
    m_Field70 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EB58);
    m_Field78 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EB3C);
    m_Field88 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EB1C);
    m_Field80 = r_eax;
    r_eax = (int)(new Class_005A2390());
    m_Field84 = r_eax;
    r_ecx = r_eax;
    ((Object*)r_eax)->vfunc_09((int)DAT_0074EB04);
    r_eax = sub_00438F20((int)DAT_0074EAE8);
    m_Field8C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EACC);
    m_Field90 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EAB0);
    m_Field94 = r_eax;
    r_ebx = (int)(&m_FieldAC);
    r_eax = sub_00438F20((int)DAT_0074EA90);
    *(int*)r_ebx = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EA70);
    m_FieldB0 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EA50);
    m_FieldB4 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EA34);
    m_FieldB8 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EA18);
    m_Field7C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074EA00);
    m_Field98 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074E9E8);
    m_Field9C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074E9D0);
    m_FieldA0 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074E9B4);
    m_FieldA4 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074E9A0);
    m_FieldA8 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074E988);
    r_ecx = m_Field7C;
    m_FieldBC = r_eax;
    ((Object*)r_ecx)->vfunc_29(255);
    short x, y, width, height;
    ((Object*)m_Field88)->vfunc_36(&x, &y);
    ((Object*)m_Field88)->vfunc_34(&width, &height);
    ((Object*)m_Field88)->vfunc_29(m_FieldC0);
    m_FieldD4 = width;
    m_FieldD6 = height;
    m_FieldD8 = x;
    m_FieldDA = y;
    ((Object*)m_Field80)->vfunc_35(0, y);
    ((Object*)m_Field80)->vfunc_29(255);
    ((Object*)m_Field80)->vfunc_31(m_FieldC2, m_FieldC4, m_FieldC3);
    r_edi = m_FieldD4 + m_FieldE0;
    ((Object*)m_Field78)->vfunc_36(&x, &y);
    ((Object*)m_Field78)->vfunc_29(m_FieldC1);
    int offset = m_FieldE0 / x;
    m_FieldDE = offset;
    if (!m_FieldF8) {
        m_FieldDE = 0;
    } else {
        if (m_FieldEC == 3)
            m_FieldDE = m_FieldE2 / 16 + offset;
        if (m_FieldF0 == 3)
            m_FieldDE += m_FieldE4 / 16;
    }
L_312:
    r_eax = m_FieldD6;
    r_ecx = m_Field8C;
    ((Object*)r_ecx)->vfunc_33(r_edi, r_eax);
    r_eax = m_FieldDA;
    r_ecx = m_Field8C;
    t53 = r_eax;
    r_eax = m_FieldE2;
    ((Object*)r_ecx)->vfunc_35(r_eax, t53);
    r_ecx = m_Field8C;
    ((Object*)r_ecx)->vfunc_29(255);
    r_eax = m_FieldE2;
    r_ecx = m_Field90;
    r_edi += r_eax;
    r_eax = m_FieldD6;
    ((Object*)r_ecx)->vfunc_33(r_edi, r_eax);
    r_eax = m_FieldDA;
    r_ecx = m_Field90;
    t60 = r_eax;
    r_eax = m_FieldE4;
    ((Object*)r_ecx)->vfunc_35(r_eax, t60);
    r_ecx = m_Field90;
    ((Object*)r_ecx)->vfunc_29(255);
    r_ecx = m_Field94;
    ((Object*)r_ecx)->vfunc_33(m_FieldE4 + ((unsigned short)r_edi), m_FieldD6);
    r_ecx = m_Field94;
    ((Object*)r_ecx)->vfunc_35(m_FieldE6, m_FieldDA);
    r_ecx = m_Field94;
    ((Object*)r_ecx)->vfunc_29(255);
    r_ecx = m_Field84;
    ((Object*)r_ecx)->vfunc_10(0);
    r_ecx = m_Field84;
    ((Object*)r_ecx)->vfunc_11(192, 192, 192);
    r_eax = m_FieldD8;
    r_ecx = m_Field84;
    local_14[1] = r_eax;
    ((Object*)r_ecx)->vfunc_04((float)local_14[1]);
    r_edi = 4;
    do {
        r_ecx = *(int*)r_ebx;
        ((Object*)r_ecx)->vfunc_29(255);
        r_ebx += 4;
        r_edi -= 1;
    } while (r_edi);
    r_ecx = m_FieldB8;
    ((Object*)r_ecx)->sub_00438190(0);
    r_ecx = m_FieldA4;
    ((Object*)r_ecx)->vfunc_29(0);
    r_ecx = m_FieldBC;
    ((Object*)r_ecx)->vfunc_29(0);
    r_ecx = 0;
}
