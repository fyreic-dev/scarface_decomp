// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDTapePlayerMenuItem.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDTapePlayer::HUDTapePlayerMenuItem::vfunc_01 (0x005BA9B0, 67 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes this object's view position from global values and sends a maximum level value to its attached object.
// ============================================================================
// bin: pc
// va: 0x005BA9B0
// what: Refreshes this object's view position from global values and sends a maximum level value to its attached object.
// how: read
// tool: gemini-4 (high effort)
struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int);
    void sub_005DB220(int, int, int, int);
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
};

extern "C" int DAT_00753B34;
extern "C" int DAT_00753B38;
extern "C" int DAT_00753B3C;

class Class_005BA9B0
{
public:
    void sub_005BA9B0();
    char m_pad00[0xC];
    Field0C m_Field0C; // +0x0C
    char m_pad10[0x28];
    Object* m_Field38; // +0x38
};

void Class_005BA9B0::sub_005BA9B0()
{
    m_Field0C.sub_005DB220(DAT_00753B38, DAT_00753B34, DAT_00753B3C, 0);
    m_Field0C.vfunc_02(1);
    if (m_Field38) {
        m_Field38->vfunc_29(255);
    }
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::HUDTapePlayerMenuItem::vfunc_02 (0x005BD8E0, 107 B)
// By: xRostro | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Un-highlights a menu item on the tape player screen: fades it back and sets its text to the normal colour.
// ============================================================================
// HUDTapePlayer::HUDTapePlayerMenuItem::vfunc_02 (PC 0x005BD8E0, 107 bytes)
// Same as ExoticsHUD2::ExoticsHUDMenuItem::sub_0059F190 (un-highlighting a menu item), with the
// second text at +0x38.

struct Colour3
{
    unsigned char m_Field00;
    unsigned char m_Field01;
    unsigned char m_Field02;
    unsigned char m_Field03;
};
extern Colour3 DAT_007D5998;

class MenuText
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
    virtual void vfunc_29(unsigned char alpha);
    virtual void vfunc_30();
    virtual void vfunc_31(unsigned char a, unsigned char b, unsigned char c);
};
extern float DAT_00753B34;     // 200.0
extern float DAT_00753B38;     // 75.0
extern float DAT_00753B3C;     // 300.0

class MenuFader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1);
    void sub_005DB220(float a1, float a2, float a3, int a4);
};

namespace HUDTapePlayer
{
    class HUDTapePlayerMenuItem
    {
    public:
        void sub_005BD8E0();
        char m_pad00[0x0C];
        MenuFader m_Fader;          // +0x0C
        char m_pad10[0x30 - 0x10];
        MenuText* m_Field30;        // +0x30
        MenuText* m_Field34;        // +0x34
        MenuText* m_Field38;        // +0x38
    };
}

void HUDTapePlayer::HUDTapePlayerMenuItem::sub_005BD8E0()
{
    MenuFader* fader = &m_Fader;
    fader->sub_005DB220(DAT_00753B34, DAT_00753B38, DAT_00753B3C, 0);
    fader->vfunc_02(1);
    if (m_Field30) {
        m_Field30->vfunc_31(DAT_007D5998.m_Field02, DAT_007D5998.m_Field01, DAT_007D5998.m_Field00);
        m_Field30->vfunc_29(0);
    }
    if (m_Field38)
        m_Field38->vfunc_29(0);
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::HUDTapePlayerMenuItem::vfunc_00 (0x005BDA70, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTapePlayer::HUDTapePlayerMenuItem::vfunc_00 (0x005BDA70, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005BD870(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace HUDTapePlayer {

class HUDTapePlayerMenuItem
{
public:
    virtual HUDTapePlayerMenuItem* vfunc_00(int a1);
};

HUDTapePlayerMenuItem* HUDTapePlayerMenuItem::vfunc_00(int a1)
{
    sub_005BD870();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

