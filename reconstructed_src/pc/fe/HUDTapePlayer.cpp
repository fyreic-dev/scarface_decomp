// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDTapePlayer.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 14 of 15 functions matched (93.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_00 (0x005BA890, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTapePlayer::vfunc_00 (0x001B7C00), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005BA890
// what: Forwards to the tape player HUD's own handler with the value 0.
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
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual int Unk_3B(int);
};

extern "C" void __fastcall sub_005BA890(char* value, int unused)
{
    ((VObject*)((int)value + -104))->Unk_3B(0);
    return;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_01 (0x005BA8A0, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTapePlayer::vfunc_01 (0x001B7C10), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005BA8A0
// what: Forwards to the tape player HUD's own handler with the value 1.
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
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual int Unk_3B(int);
};

extern "C" void __fastcall sub_005BA8A0(char* value, int unused)
{
    ((VObject*)((int)value + -104))->Unk_3B(1);
    return;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_29 (0x005CD760, 65 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Loads four stored game values at startup.
// ============================================================================
// bin: pc
// va: 0x005CD760
// what: Loads four stored game values at startup.
// tool: claude-haiku
extern "C" char DAT_00754E08;
extern "C" char DAT_00754DFC;
extern "C" char DAT_00754DF0;
extern "C" int __cdecl sub_00438F20(int a1);

class Class_005CD760
{
public:
    void sub_005CD760();
    void sub_005A3870();
    char m_pad00[0x6C];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
    int m_Field78; // +0x78
};

void Class_005CD760::sub_005CD760()
{
    sub_005A3870();
    m_Field6C = sub_00438F20((int)&DAT_00754E08);
    m_Field70 = sub_00438F20((int)&DAT_00754DFC);
    m_Field74 = sub_00438F20((int)&DAT_00754DFC);
    m_Field78 = sub_00438F20((int)&DAT_00754DF0);
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_54 (0x005CD7B0, 244 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CD7B0
// verify: --match '?sub_005A3990@HUDTapePlayer@@'
// what: HUDTapePlayer's update: keeps the mix playing, steps the play state (started, playing with turning
// what: sprockets, stopping into the next song), then updates the element, its menu clients and the scroller.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

#define _DLL
#include <stdlib.h>

const char* __cdecl sub_004922D0(const char* text, int a2 = 0, int a3 = 0, int a4 = 0, int a5 = -1);     // the console's evaluate

class SoundManager
{
public:
    static bool __cdecl sub_0049ACB0();     // is the tape player's song active
};

class DataBroker
{
public:
    static DataBroker* __cdecl sub_00430570();          // the instance
    int sub_00430580(int key, int a2 = 0);              // get as int
};

// The engine's frame-time record.
struct Class_FrameTime
{
    unsigned int m_Microseconds;    // +0x00
    unsigned int m_Milliseconds;    // +0x04
};

struct Class_PostData
{
    char m_Pad00[8];
    int m_Value;        // +0x08
};

class Class_Sprite
{
public:
    void sub_00438270(float degrees);       // rotate about the centre
};

class Class_MenuClient
{
public:
    virtual ~Class_MenuClient();
    virtual void vfunc_01(const Class_FrameTime& time);
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void* vfunc_08(int index);
    int GetSelectedDataIndex() const { return m_Field28 + m_Field38; }
    char m_Pad04[0x24];
    int m_Field28;      // +0x28
    char m_Pad2C[0xC];
    int m_Field38;      // +0x38
};

class Class_Scroller
{
public:
    virtual ~Class_Scroller();
    virtual void vfunc_01(const Class_FrameTime& time, int a2 = 0);
};

// A scroll bar: its destructor is the shared empty function.
class Class_005E1BB0
{
public:
    ~Class_005E1BB0();
    int m_Field00;
};

struct Class_TapeItem
{
    char m_Pad00[8];
    int m_Mix;          // +0x08
    int m_BibleSong;    // +0x0C
    int m_Song;         // +0x10
};

// The save-game record that holds the mixes.
class Class_MixRecord
{
public:
    static Class_MixRecord* __cdecl sub_005CD6D0();     // the instance
    char m_Pad00[0xC];
    signed char m_Mixes[13][108];   // +0x0C
};

unsigned int __cdecl sub_00401330(unsigned int minimum, unsigned int maximum);     // a random unsigned in a range

// HUDElement2, named for its constructor and destructor.
class Class_005A37F0_and_005A4720
{
public:
    Class_005A37F0_and_005A4720(const char* name, int allocator);
    virtual ~Class_005A37F0_and_005A4720();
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
    virtual void vfunc_36(bool activated, bool a2 = true);
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool sub_005A44F0(bool autoVisible);
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void sub_005A3990(const Class_FrameTime& time);
    char m_Pad04[0x5C];
    unsigned char m_Update : 1;     // +0x60
};

class Class_DataBrokerSubscriber
{
public:
    virtual void vfunc_00(int key, const Class_PostData* const data);
};

class Class_GenericScroller
{
public:
    virtual void vfunc_00();
};

class HUDTapePlayer : public Class_005A37F0_and_005A4720, public Class_DataBrokerSubscriber, public Class_GenericScroller
{
public:
    HUDTapePlayer(const char* name, int allocator = 0);
    virtual ~HUDTapePlayer();
    virtual bool sub_005A44F0(bool autoVisible);
    virtual void sub_005A3990(const Class_FrameTime& time);
    virtual void vfunc_00(int key, const Class_PostData* const data);
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60(int mix);
    virtual void vfunc_61(unsigned int fade = 500, bool resetMix = false, bool playSound = true);
    virtual bool vfunc_62() { return DAT_00828958 == 3; }
    virtual int vfunc_63() { return DAT_007D5C94; }
    virtual int vfunc_64() { return DAT_007D5C94; }
    void sub_005CE3D0();                    // load the hard-coded mixes
    void sub_005CE110(int mix, int song);   // play a song
    void sub_005BA050(const Class_FrameTime& time);
    void sub_005BA5E0();
    void sub_005CD9F0(bool play);
    static void SetShuffle(bool shuffle) { DAT_00828954 = shuffle; }
    static bool DAT_00828954;               // shuffle
    static bool DAT_00828955;               // playing in the car
    static int DAT_00828958;                // play state
    static bool DAT_0082895C;               // start a new song when done stopping
    static Class_MenuClient* DAT_00828960;  // the current menu client
    static float DAT_00828968;              // elapsed time
    static int DAT_007D5C90;                // the current song in the mix
    static int DAT_007D5C94;                // the current mix
    static bool DAT_007D5C98;               // should play
    void* m_Background;                     // +0x6C
    void* m_LeftPane;                       // +0x70
    void* m_RightPane;                      // +0x74
    void* m_TapePane;                       // +0x78
    void* m_Artist;                         // +0x7C
    void* m_Track;                          // +0x80
    void* m_Details;                        // +0x84
    void* m_AddRemove;                      // +0x88
    void* m_PlayStop;                       // +0x8C
    void* m_Shuffle;                        // +0x90
    void* m_MixBackground;                  // +0x94
    void* m_LibraryBackground;              // +0x98
    Class_Sprite* m_LeftSprocket;           // +0x9C
    Class_Sprite* m_RightSprocket;          // +0xA0
    Class_MenuClient* m_MixMenu;            // +0xA4
    Class_MenuClient* m_LibraryMenu;        // +0xA8
    Class_Scroller* m_Scroller;             // +0xAC
    Class_005E1BB0* m_MixScrollBar;         // +0xB0
    Class_005E1BB0* m_LibraryScrollBar;     // +0xB4
};

void HUDTapePlayer::sub_005A3990(const Class_FrameTime& time)
{
    if (!SoundManager::sub_0049ACB0() && DAT_00828958 == 3) {
        vfunc_60(DAT_007D5C94);
    }
    switch (DAT_00828958) {
    case 2:
        if (SoundManager::sub_0049ACB0()) {
            DAT_00828958 = 3;
        }
        break;
    case 3:
        if (0 != m_LeftSprocket && 0 != m_RightSprocket) {
            sub_005BA050(time);
        }
        break;
    case 1:
        if (!SoundManager::sub_0049ACB0()) {
            DAT_00828958 = 0;
            if (DAT_0082895C) {
                vfunc_60((int)vfunc_63());
            }
        }
        break;
    }
    if (!m_Update) {
        return;
    }
    Class_005A37F0_and_005A4720::sub_005A3990(time);
    if (m_MixMenu) {
        m_MixMenu->vfunc_01(time);
    }
    if (m_LibraryMenu) {
        m_LibraryMenu->vfunc_01(time);
    }
    if (m_Scroller) {
        m_Scroller->vfunc_01(time);
    }
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_35 (0x005CD8B0, 161 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CD8B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CD8B0.cpp --va 0x005CD8B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_35@HUDTapePlayer@@|vfunc_35@HUDTapePlayer@' --size 161

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005CD8B0 (PC 0x005CD8B0, 161 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_00430920(int, int, int);
    void sub_004309D0(int, int);
};

extern "C" int __cdecl sub_00430570(void);
extern "C" int __stdcall sub_005A3AF0(int, int, int);

class Class_005CD8B0 {
  public:
    bool sub_005CD8B0(int a1, int a2, int a3);
    char m_pad00[0x64];
    int m_Field64; // +0x64
};

bool Class_005CD8B0::sub_005CD8B0(int a1, int a2, int a3) {
    int result;

    result = sub_005A3AF0(a1, 0, 0);
    if ((unsigned char)result) {
        return true;
    }
    if ((unsigned char)a1) {
        result = this ? (int)(&m_Field64) : 0;
        ((Object *)sub_00430570())->sub_00430920(213, result, 0);
        result = this ? (int)(&m_Field64) : 0;
        ((Object *)sub_00430570())->sub_00430920(119, result, 0);
        return false;
    }
    result = this ? (int)(&m_Field64) : 0;
    ((Object *)sub_00430570())->sub_004309D0(213, result);
    result = this ? (int)(&m_Field64) : 0;
    ((Object *)sub_00430570())->sub_004309D0(119, result);
    return false;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_44 (0x005CDAB0, 1416 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets up the tape player HUD screen: looks up its text and sprite parts and builds its two lists of 9 and 16 entries, each with four pictures.
// ============================================================================
// bin: pc
// va: 0x005CDAB0
// what: Sets up the tape player HUD screen: looks up its text and sprite parts and builds its two lists of 9 and 16 entries, each with four pictures.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CDAB0.cpp --va 0x005CDAB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@HUDTapePlayer@@|vfunc_44@HUDTapePlayer@' --size 1416

// origin-what: Sets up the tape player HUD screen: looks up its text and sprite parts and builds its two lists of 9 and 16 entries, each with four pictures.
// origin-tool: Claude Opus 5.5

// HUDTapePlayer::vfunc_44 (PC 0x005CDAB0, 1416 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void vfunc_39(int, int, int);
    int sub_00430580(int, int);
    void sub_004310C0(int, int, int);
    int sub_0058E810();
    void sub_005BA0A0(int);
    void sub_005BA440(int);
    void sub_005BA500(int, int, int);
    int sub_005BA8E0(int, int, int, int, int);
    void sub_005BC8F0(int, int);
    int sub_005C45F0();
    void sub_005C4670(int, int, int);
    void sub_005C4700(int);
    int sub_005C4710();
    void sub_005C4980(int);
    void sub_005C4CE0(int, int, int, int, int);
    void sub_005C50B0(int);
    void sub_005C5320();
    void sub_005C5ED0();
    int sub_005C60A0(int);
    int sub_005DBF70();
};

struct Unk_005CDAB0 {
    char pad_00[0x68];   /* off 0x0 */
    char field_68[0x14]; /* off 0x68 */
    int field_7C;        /* off 0x7C */
    int field_80;        /* off 0x80 */
    int field_84;        /* off 0x84 */
    int field_88;        /* off 0x88 */
    int field_8C;        /* off 0x8C */
    int field_90;        /* off 0x90 */
    int field_94;        /* off 0x94 */
    int field_98;        /* off 0x98 */
    int field_9C;        /* off 0x9C */
    int field_A0;        /* off 0xA0 */
    int field_A4;        /* off 0xA4 */
    int field_A8;        /* off 0xA8 */
    int field_AC;        /* off 0xAC */
    int field_B0;        /* off 0xB0 */
    int field_B4;        /* off 0xB4 */
};

struct Unk_005CDAB0_2 {
    char pad_00[0x14]; /* off 0x0 */
    Object field_14;   /* off 0x14 */
};

extern "C" char DAT_00751BD4[];
extern "C" char DAT_00751BF0[];
extern "C" char DAT_00754E18[];
extern "C" char DAT_00754E20[];
extern "C" char DAT_00754E3C[];
extern "C" char DAT_00754E54[];
extern "C" char DAT_00754E68[];
extern "C" char DAT_00754E78[];
extern "C" char DAT_00754E88[];
extern "C" char DAT_00754E9C[];
extern "C" char DAT_00754EB0[];
extern "C" char DAT_00754ECC[];
extern "C" char DAT_00754EE0[];
extern "C" char DAT_00754EF0[];
extern "C" char DAT_00754EFC[];
extern "C" char DAT_00754F08[];
extern "C" char DAT_00754F18[];
extern "C" char DAT_00754F28[];
extern "C" char DAT_00754F40[];
extern "C" char DAT_00754F50[];
extern "C" char DAT_00754F60[];
extern "C" char DAT_00754F70[];
extern "C" char DAT_00754F7C[];
extern "C" char DAT_00754F8C[];
extern "C" char DAT_00754F9C[];
extern "C" char DAT_00754FAC[];
extern "C" char DAT_00754FBC[];
extern "C" char DAT_00754FC8[];
extern "C" int DAT_007D5C74;
extern "C" int DAT_007D5C90;
extern "C" int DAT_007D5C94;
extern "C" int DAT_007D5C9C;
extern "C" unsigned char DAT_00828954;
extern "C" unsigned char DAT_00828956;
extern "C" int DAT_00828958;
extern "C" int DAT_00828960;
extern "C" int __cdecl sub_00430570(void);
extern "C" int __cdecl sub_00438F20(...);
extern "C" int __cdecl sub_0043CC30(int);
extern "C" int __cdecl sub_0043CE20(int, int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_004A44D0(int);
extern "C" int __cdecl sub_004C0D70(...);
extern "C" int __stdcall sub_005A3D20(int);
extern "C" void __stdcall sub_005BC8F0(int, int);

class HUDTapePlayer {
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
};

bool HUDTapePlayer::vfunc_44(int arg0) {
    int value, value2, i;
    Unk_005CDAB0 *self;

    value = arg0;
    self = (Unk_005CDAB0 *)this;
    value = sub_005A3D20(arg0);
    if ((unsigned char)value) {
        return true;
    }
    value = ((Object *)sub_00430570())->sub_00430580(165, 0);
    if (value == 1) {
        DAT_00828956 = (unsigned char)value;
    }
    value = sub_0043CC30(DAT_007D5C74);
    value2 = value;
    arg0 = value2;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754FC8));
    self->field_7C = value;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754FBC));
    self->field_80 = value;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754FAC));
    self->field_84 = value;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754F9C));
    self->field_88 = value;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754F8C));
    self->field_8C = value;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754F7C));
    self->field_90 = value;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754F70));
    self->field_94 = value;
    value = sub_004C0D70((int)DAT_00754F60);
    value = sub_00438F20(value);
    self->field_98 = value;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754F50));
    self->field_9C = value;
    value = sub_00438F20(sub_004C0D70((int)DAT_00754F40));
    self->field_A0 = value;
    {
        int mem = sub_0043CE20(68, arg0);
        self->field_A4 = mem ? (((Object *)mem)->sub_005C60A0(arg0)) : 0;
    }
    {
        int mem = sub_0043CE20(40, arg0);
        self->field_B0 = mem ? (((Object *)mem)->sub_005C4710()) : 0;
    }
    {
        Object *list = &((Unk_005CDAB0_2 *)self->field_A4)->field_14;
        for (int i = 0; i < 9; i++) {
            int mem = sub_0043CE20(68, arg0);
            list->sub_005C50B0(mem ? ((Object *)mem)
                                         ->sub_005BA8E0(sub_00438F20(sub_004C0D70((int)DAT_00754EFC, i + 1)),
                                                        sub_00438F20(sub_004C0D70((int)DAT_00754F08, i + 1)),
                                                        sub_00438F20(sub_004C0D70((int)DAT_00754F18, i + 1)),
                                                        sub_00438F20(sub_004C0D70((int)DAT_00754F28, i + 1)), i)
                                   : 0);
        }
        ((Object *)list->sub_0058E810())->sub_005C4980(sub_00438F20((int)DAT_00754EF0));
        list->sub_005C5ED0();
        ((Object *)self->field_B0)
            ->sub_005C4CE0(sub_00438F20((int)DAT_00754ECC), sub_00438F20((int)DAT_00754EE0),
                           ((Object *)self->field_A4)->sub_005DBF70(), 9, 0);
        ((Object *)self->field_A4)->sub_005C5320();
    }
    {
        int mem = sub_0043CE20(68, arg0);
        self->field_A8 = mem ? (((Object *)mem)->sub_005C60A0(arg0)) : 0;
    }
    {
        int mem = sub_0043CE20(40, arg0);
        self->field_B4 = mem ? (((Object *)mem)->sub_005C4710()) : 0;
    }
    {
        Object *list = &((Unk_005CDAB0_2 *)self->field_A8)->field_14;
        for (int i = 0; i < 16; i++) {
            int mem = sub_0043CE20(68, arg0);
            list->sub_005C50B0(mem ? ((Object *)mem)
                                         ->sub_005BA8E0(sub_00438F20(sub_004C0D70((int)DAT_00754E78, i + 1)),
                                                        sub_00438F20(sub_004C0D70((int)DAT_00754E88, i + 1)),
                                                        sub_00438F20(sub_004C0D70((int)DAT_00754E9C, i + 1)),
                                                        sub_00438F20(sub_004C0D70((int)DAT_00754EB0, i + 1)), i)
                                   : 0);
        }
        ((Object *)list->sub_0058E810())->sub_005C4980(sub_00438F20((int)DAT_00754E68));
        list->sub_005C5ED0();
        ((Object *)self->field_B4)
            ->sub_005C4CE0(sub_00438F20((int)DAT_00754E3C), sub_00438F20((int)DAT_00754E54),
                           ((Object *)self->field_A8)->sub_005DBF70(), 16, 0);
        ((Object *)self->field_A8)->sub_005C5320();
    }
    sub_004922D0((int)DAT_00754E20, 0, 0, 0, -1);
    ((Object *)self)->sub_005BC8F0(-1, 2);
    if (DAT_00828958 == 3) {
        value = DAT_007D5C94;
        if (value == 13) {
            ((Object *)self)->sub_005BC8F0(-1, 1);
            ((Object *)self)->sub_005BA440(2);
            i = 0;
            if (DAT_007D5C90 > 0) {
                do {
                    ((Object *)self)->sub_005BA500(1, 0, 0);
                    i += 1;
                } while (i < DAT_007D5C90);
            }
        } else {
            ((Object *)self)->sub_005BC8F0(value, 1);
            ((Object *)self)->sub_005BA440(1);
            i = 0;
            if (DAT_007D5C94 > 0) {
                do {
                    ((Object *)self)->sub_005BA500(1, 0, 0);
                    i += 1;
                } while (i < DAT_007D5C94);
            }
            i = 0;
            if (DAT_007D5C90 >= 0) {
                do {
                    ((Object *)self)->sub_005BA500(1, 0, 0);
                    i += 1;
                } while (i <= DAT_007D5C90);
            }
        }
    } else {
        value = DAT_007D5C9C;
        if (value == 13) {
            ((Object *)self)->sub_005BC8F0(-1, 1);
            ((Object *)self)->sub_005BA440(2);
        } else {
            ((Object *)self)->sub_005BC8F0(value, 1);
            ((Object *)self)->sub_005BA440(1);
            i = 0;
            if (DAT_007D5C9C > 0) {
                do {
                    ((Object *)self)->sub_005BA500(1, 0, 0);
                    i += 1;
                } while (i < DAT_007D5C9C);
            }
        }
    }
    value = DAT_00828960;
    ((Object *)self)->sub_005BA0A0(value);
    int mem5 = sub_0043CE20(76, arg0);
    value = mem5 ? (((Object *)mem5)->sub_005C45F0()) : 0;
    self->field_AC = value;
    ((Object *)value)->sub_005C4670(1, 1, 0);
    ((Object *)self->field_AC)->sub_005C4700((int)&self->field_68);
    if (DAT_00828954) {
        ((Object *)self->field_90)->vfunc_39((int)DAT_00751BF0, 0, 0);
    } else {
        ((Object *)self->field_90)->vfunc_39((int)DAT_00751BD4, 0, 0);
    }
    sub_004A44D0((int)DAT_00754E18);
    ((Object *)sub_00430570())->sub_004310C0(154, 0, 0);
    return false;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_45 (0x005CE040, 206 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CE040
// verify: --match '?sub_005A44F0@HUDTapePlayer@@'
// what: HUDTapePlayer's deactivate: resets the elapsed time, deletes its scroller, menu clients and scroll bars,
// what: forgets the sprockets, turns the tape player's action map off, then the base deactivates.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

#define _DLL
#include <stdlib.h>

const char* __cdecl sub_004922D0(const char* text, int a2 = 0, int a3 = 0, int a4 = 0, int a5 = -1);     // the console's evaluate

class SoundManager
{
public:
    static bool __cdecl sub_0049ACB0();     // is the tape player's song active
};

class DataBroker
{
public:
    static DataBroker* __cdecl sub_00430570();          // the instance
    int sub_00430580(int key, int a2 = 0);              // get as int
};

// The engine's frame-time record.
struct Class_FrameTime
{
    unsigned int m_Microseconds;    // +0x00
    unsigned int m_Milliseconds;    // +0x04
};

struct Class_PostData
{
    char m_Pad00[8];
    int m_Value;        // +0x08
};

class Class_Sprite
{
public:
    void sub_00438270(float degrees);       // rotate about the centre
};

class Class_MenuClient
{
public:
    virtual ~Class_MenuClient();
    virtual void vfunc_01(const Class_FrameTime& time);
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void* vfunc_08(int index);
    int GetSelectedDataIndex() const { return m_Field28 + m_Field38; }
    char m_Pad04[0x24];
    int m_Field28;      // +0x28
    char m_Pad2C[0xC];
    int m_Field38;      // +0x38
};

class Class_Scroller
{
public:
    virtual ~Class_Scroller();
    virtual void vfunc_01(const Class_FrameTime& time, int a2 = 0);
};

// A scroll bar: its destructor is the shared empty function.
class Class_005E1BB0
{
public:
    ~Class_005E1BB0();
    int m_Field00;
};

struct Class_TapeItem
{
    char m_Pad00[8];
    int m_Mix;          // +0x08
    int m_BibleSong;    // +0x0C
    int m_Song;         // +0x10
};

// The save-game record that holds the mixes.
class Class_MixRecord
{
public:
    static Class_MixRecord* __cdecl sub_005CD6D0();     // the instance
    char m_Pad00[0xC];
    signed char m_Mixes[13][108];   // +0x0C
};

unsigned int __cdecl sub_00401330(unsigned int minimum, unsigned int maximum);     // a random unsigned in a range

// HUDElement2, named for its constructor and destructor.
class Class_005A37F0_and_005A4720
{
public:
    Class_005A37F0_and_005A4720(const char* name, int allocator);
    virtual ~Class_005A37F0_and_005A4720();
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
    virtual void vfunc_36(bool activated, bool a2 = true);
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool sub_005A44F0(bool autoVisible);
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void sub_005A3990(const Class_FrameTime& time);
    char m_Pad04[0x5C];
    unsigned char m_Update : 1;     // +0x60
};

class Class_DataBrokerSubscriber
{
public:
    virtual void vfunc_00(int key, const Class_PostData* const data);
};

class Class_GenericScroller
{
public:
    virtual void vfunc_00();
};

class HUDTapePlayer : public Class_005A37F0_and_005A4720, public Class_DataBrokerSubscriber, public Class_GenericScroller
{
public:
    HUDTapePlayer(const char* name, int allocator = 0);
    virtual ~HUDTapePlayer();
    virtual bool sub_005A44F0(bool autoVisible);
    virtual void sub_005A3990(const Class_FrameTime& time);
    virtual void vfunc_00(int key, const Class_PostData* const data);
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60(int mix);
    virtual void vfunc_61(unsigned int fade = 500, bool resetMix = false, bool playSound = true);
    virtual bool vfunc_62() { return DAT_00828958 == 3; }
    virtual int vfunc_63() { return DAT_007D5C94; }
    virtual int vfunc_64() { return DAT_007D5C94; }
    void sub_005CE3D0();                    // load the hard-coded mixes
    void sub_005CE110(int mix, int song);   // play a song
    void sub_005BA050(const Class_FrameTime& time);
    void sub_005BA5E0();
    void sub_005CD9F0(bool play);
    static void SetShuffle(bool shuffle) { DAT_00828954 = shuffle; }
    static bool DAT_00828954;               // shuffle
    static bool DAT_00828955;               // playing in the car
    static int DAT_00828958;                // play state
    static bool DAT_0082895C;               // start a new song when done stopping
    static Class_MenuClient* DAT_00828960;  // the current menu client
    static float DAT_00828968;              // elapsed time
    static int DAT_007D5C90;                // the current song in the mix
    static int DAT_007D5C94;                // the current mix
    static bool DAT_007D5C98;               // should play
    void* m_Background;                     // +0x6C
    void* m_LeftPane;                       // +0x70
    void* m_RightPane;                      // +0x74
    void* m_TapePane;                       // +0x78
    void* m_Artist;                         // +0x7C
    void* m_Track;                          // +0x80
    void* m_Details;                        // +0x84
    void* m_AddRemove;                      // +0x88
    void* m_PlayStop;                       // +0x8C
    void* m_Shuffle;                        // +0x90
    void* m_MixBackground;                  // +0x94
    void* m_LibraryBackground;              // +0x98
    Class_Sprite* m_LeftSprocket;           // +0x9C
    Class_Sprite* m_RightSprocket;          // +0xA0
    Class_MenuClient* m_MixMenu;            // +0xA4
    Class_MenuClient* m_LibraryMenu;        // +0xA8
    Class_Scroller* m_Scroller;             // +0xAC
    Class_005E1BB0* m_MixScrollBar;         // +0xB0
    Class_005E1BB0* m_LibraryScrollBar;     // +0xB4
};

bool HUDTapePlayer::sub_005A44F0(bool autoVisible)
{
    DAT_00828968 = 0.0f;
    if (m_Scroller) {
        delete m_Scroller;
        m_Scroller = 0;
    }
    if (m_MixMenu) {
        delete m_MixMenu;
        m_MixMenu = 0;
    }
    if (m_MixScrollBar) {
        delete m_MixScrollBar;
        m_MixScrollBar = 0;
    }
    if (m_LibraryMenu) {
        delete m_LibraryMenu;
        m_LibraryMenu = 0;
    }
    if (m_LibraryScrollBar) {
        delete m_LibraryScrollBar;
        m_LibraryScrollBar = 0;
    }
    DAT_00828960 = 0;
    m_LeftSprocket = 0;
    m_RightSprocket = 0;
    sub_004922D0("TP_SetActionMap( false );");
    if (Class_005A37F0_and_005A4720::sub_005A44F0(autoVisible)) {
        return true;
    }
    return false;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_61 (0x005CE350, 120 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CE350
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CE350.cpp --va 0x005CE350 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_61@HUDTapePlayer@@|vfunc_61@HUDTapePlayer@' --size 120

// unit: same source as xb 0x001A1970 (HUDTapePlayer::vfunc_61): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// HUDTapePlayer::vfunc_61 (0x001A1970, 122 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct FieldA4
{
    void sub_005C5320();
};

extern "C" char DAT_00754E18[];
extern "C" int DAT_007D5C94;
extern "C" int DAT_00828958;
extern "C" int DAT_00828960;
extern "C" void __cdecl sub_0049AC60(void);
extern "C" void __cdecl sub_0049AC90(int);
extern "C" void __cdecl sub_004A44D0(int);
extern "C" void __stdcall sub_005BA0A0(int);
extern "C" void __cdecl sub_005F0E30(void);

class HUDTapePlayer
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
    virtual void vfunc_61(int a1, bool a2, bool a3);
    char m_pad04[0xA0];
    FieldA4* m_FieldA4; // +0xA4
    FieldA4* m_FieldA8; // +0xA8
};

void HUDTapePlayer::vfunc_61(int a1, bool a2, bool a3)
{
    DAT_00828958 = 1;
    if (DAT_00828960) {
        sub_005BA0A0(DAT_00828960);
    }
    if (m_FieldA4) {
        m_FieldA4->sub_005C5320();
    }
    if (m_FieldA8) {
        m_FieldA8->sub_005C5320();
    }
    if (a2) {
        DAT_007D5C94 = 13;
    }
    sub_0049AC90(a1);
    sub_0049AC60();
    sub_005F0E30();
    if (a3) {
        sub_004A44D0((int)DAT_00754E18);
    }
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_00 (0x005CE7A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTapePlayer::vfunc_00 (0x005CE7A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008294D8[];

class HUDTapePlayer
{
public:
    virtual void* vfunc_00();
};

void* HUDTapePlayer::vfunc_00()
{
    return DAT_008294D8;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_62 (0x005CE7B0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns 1 when the global at 0x00828958 equals 3.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005CE7B0.cpp --va 0x005CE7B0 --bin pc --match sub_005CE7B0
// bin: pc
// va: 0x005CE7B0
// what: Returns 1 when the global at 0x00828958 equals 3.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

extern int DAT_00828958;

int __cdecl sub_005CE7B0()
{
    return DAT_00828958 == 3;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_63 (0x005CE7C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_12 (0x00065430), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTapePlayer::vfunc_63 (0x005CE7C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007D5C94;

class HUDTapePlayer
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
    virtual int vfunc_63();
};

int HUDTapePlayer::vfunc_63()
{
    return DAT_007D5C94;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_00 (0x005CE8B0, 68 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CE8B0
// verify: --match '?vfunc_00@HUDTapePlayer@@UAEXHQBUClass_PostData@@@Z'
// what: HUDTapePlayer's data-broker notification: activates or deactivates on its key, and follows the player
// what: getting into or out of a vehicle.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

#define _DLL
#include <stdlib.h>

const char* __cdecl sub_004922D0(const char* text, int a2 = 0, int a3 = 0, int a4 = 0, int a5 = -1);     // the console's evaluate

class SoundManager
{
public:
    static bool __cdecl sub_0049ACB0();     // is the tape player's song active
};

class DataBroker
{
public:
    static DataBroker* __cdecl sub_00430570();          // the instance
    int sub_00430580(int key, int a2 = 0);              // get as int
};

// The engine's frame-time record.
struct Class_FrameTime
{
    unsigned int m_Microseconds;    // +0x00
    unsigned int m_Milliseconds;    // +0x04
};

struct Class_PostData
{
    char m_Pad00[8];
    int m_Value;        // +0x08
};

class Class_Sprite
{
public:
    void sub_00438270(float degrees);       // rotate about the centre
};

class Class_MenuClient
{
public:
    virtual ~Class_MenuClient();
    virtual void vfunc_01(const Class_FrameTime& time);
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void* vfunc_08(int index);
    int GetSelectedDataIndex() const { return m_Field28 + m_Field38; }
    char m_Pad04[0x24];
    int m_Field28;      // +0x28
    char m_Pad2C[0xC];
    int m_Field38;      // +0x38
};

class Class_Scroller
{
public:
    virtual ~Class_Scroller();
    virtual void vfunc_01(const Class_FrameTime& time, int a2 = 0);
};

// A scroll bar: its destructor is the shared empty function.
class Class_005E1BB0
{
public:
    ~Class_005E1BB0();
    int m_Field00;
};

struct Class_TapeItem
{
    char m_Pad00[8];
    int m_Mix;          // +0x08
    int m_BibleSong;    // +0x0C
    int m_Song;         // +0x10
};

// The save-game record that holds the mixes.
class Class_MixRecord
{
public:
    static Class_MixRecord* __cdecl sub_005CD6D0();     // the instance
    char m_Pad00[0xC];
    signed char m_Mixes[13][108];   // +0x0C
};

unsigned int __cdecl sub_00401330(unsigned int minimum, unsigned int maximum);     // a random unsigned in a range

// HUDElement2, named for its constructor and destructor.
class Class_005A37F0_and_005A4720
{
public:
    Class_005A37F0_and_005A4720(const char* name, int allocator);
    virtual ~Class_005A37F0_and_005A4720();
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
    virtual void vfunc_36(bool activated, bool a2 = true);
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool sub_005A44F0(bool autoVisible);
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void sub_005A3990(const Class_FrameTime& time);
    char m_Pad04[0x5C];
    unsigned char m_Update : 1;     // +0x60
};

class Class_DataBrokerSubscriber
{
public:
    virtual void vfunc_00(int key, const Class_PostData* const data);
};

class Class_GenericScroller
{
public:
    virtual void vfunc_00();
};

class HUDTapePlayer : public Class_005A37F0_and_005A4720, public Class_DataBrokerSubscriber, public Class_GenericScroller
{
public:
    HUDTapePlayer(const char* name, int allocator = 0);
    virtual ~HUDTapePlayer();
    virtual bool sub_005A44F0(bool autoVisible);
    virtual void sub_005A3990(const Class_FrameTime& time);
    virtual void vfunc_00(int key, const Class_PostData* const data);
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60(int mix);
    virtual void vfunc_61(unsigned int fade = 500, bool resetMix = false, bool playSound = true);
    virtual bool vfunc_62() { return DAT_00828958 == 3; }
    virtual int vfunc_63() { return DAT_007D5C94; }
    virtual int vfunc_64() { return DAT_007D5C94; }
    void sub_005CE3D0();                    // load the hard-coded mixes
    void sub_005CE110(int mix, int song);   // play a song
    void sub_005BA050(const Class_FrameTime& time);
    void sub_005BA5E0();
    void sub_005CD9F0(bool play);
    static void SetShuffle(bool shuffle) { DAT_00828954 = shuffle; }
    static bool DAT_00828954;               // shuffle
    static bool DAT_00828955;               // playing in the car
    static int DAT_00828958;                // play state
    static bool DAT_0082895C;               // start a new song when done stopping
    static Class_MenuClient* DAT_00828960;  // the current menu client
    static float DAT_00828968;              // elapsed time
    static int DAT_007D5C90;                // the current song in the mix
    static int DAT_007D5C94;                // the current mix
    static bool DAT_007D5C98;               // should play
    void* m_Background;                     // +0x6C
    void* m_LeftPane;                       // +0x70
    void* m_RightPane;                      // +0x74
    void* m_TapePane;                       // +0x78
    void* m_Artist;                         // +0x7C
    void* m_Track;                          // +0x80
    void* m_Details;                        // +0x84
    void* m_AddRemove;                      // +0x88
    void* m_PlayStop;                       // +0x8C
    void* m_Shuffle;                        // +0x90
    void* m_MixBackground;                  // +0x94
    void* m_LibraryBackground;              // +0x98
    Class_Sprite* m_LeftSprocket;           // +0x9C
    Class_Sprite* m_RightSprocket;          // +0xA0
    Class_MenuClient* m_MixMenu;            // +0xA4
    Class_MenuClient* m_LibraryMenu;        // +0xA8
    Class_Scroller* m_Scroller;             // +0xAC
    Class_005E1BB0* m_MixScrollBar;         // +0xB0
    Class_005E1BB0* m_LibraryScrollBar;     // +0xB4
};

void HUDTapePlayer::vfunc_00(int key, const Class_PostData* const data)
{
    if (key == 0xD5) {
        vfunc_36(data->m_Value > 0);
    } else if (key == 0x77) {
        bool play = (data->m_Value == 0 ? false : true);
        sub_005CD9F0(play);
    }
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_60 (0x005CE900, 202 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CE900
// verify: --match 'vfunc_60@HUDTapePlayer@'
// what: HUDTapePlayer plays a mix: a random song of it when shuffling, otherwise the next one (wrapping at the
// what: end of the mix), through play a song; the library stands in for no mix.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

#define _DLL
#include <stdlib.h>

const char* __cdecl sub_004922D0(const char* text, int a2 = 0, int a3 = 0, int a4 = 0, int a5 = -1);     // the console's evaluate

class SoundManager
{
public:
    static bool __cdecl sub_0049ACB0();     // is the tape player's song active
};

class DataBroker
{
public:
    static DataBroker* __cdecl sub_00430570();          // the instance
    int sub_00430580(int key, int a2 = 0);              // get as int
};

// The engine's frame-time record.
struct Class_FrameTime
{
    unsigned int m_Microseconds;    // +0x00
    unsigned int m_Milliseconds;    // +0x04
};

struct Class_PostData
{
    char m_Pad00[8];
    int m_Value;        // +0x08
};

class Class_Sprite
{
public:
    void sub_00438270(float degrees);       // rotate about the centre
};

class Class_MenuClient
{
public:
    virtual ~Class_MenuClient();
    virtual void vfunc_01(const Class_FrameTime& time);
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void* vfunc_08(int index);
    int GetSelectedDataIndex() const { return m_Field28 + m_Field38; }
    char m_Pad04[0x24];
    int m_Field28;      // +0x28
    char m_Pad2C[0xC];
    int m_Field38;      // +0x38
};

class Class_Scroller
{
public:
    virtual ~Class_Scroller();
    virtual void vfunc_01(const Class_FrameTime& time, int a2 = 0);
};

// A scroll bar: its destructor is the shared empty function.
class Class_005E1BB0
{
public:
    ~Class_005E1BB0();
    int m_Field00;
};

struct Class_TapeItem
{
    char m_Pad00[8];
    int m_Mix;          // +0x08
    int m_BibleSong;    // +0x0C
    int m_Song;         // +0x10
};

// The save-game record that holds the mixes.
class Class_MixRecord
{
public:
    static Class_MixRecord* __cdecl sub_005CD6D0();     // the instance
    char m_Pad00[0xC];
    signed char m_Mixes[13][108];   // +0x0C
};

unsigned int __cdecl sub_00401330(unsigned int minimum, unsigned int maximum);     // a random unsigned in a range

// HUDElement2, named for its constructor and destructor.
class Class_005A37F0_and_005A4720
{
public:
    Class_005A37F0_and_005A4720(const char* name, int allocator);
    virtual ~Class_005A37F0_and_005A4720();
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
    virtual void vfunc_36(bool activated, bool a2 = true);
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool sub_005A44F0(bool autoVisible);
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void sub_005A3990(const Class_FrameTime& time);
    char m_Pad04[0x5C];
    unsigned char m_Update : 1;     // +0x60
};

class Class_DataBrokerSubscriber
{
public:
    virtual void vfunc_00(int key, const Class_PostData* const data);
};

class Class_GenericScroller
{
public:
    virtual void vfunc_00();
};

class HUDTapePlayer : public Class_005A37F0_and_005A4720, public Class_DataBrokerSubscriber, public Class_GenericScroller
{
public:
    HUDTapePlayer(const char* name, int allocator = 0);
    virtual ~HUDTapePlayer();
    virtual bool sub_005A44F0(bool autoVisible);
    virtual void sub_005A3990(const Class_FrameTime& time);
    virtual void vfunc_00(int key, const Class_PostData* const data);
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60(int mix);
    virtual void vfunc_61(unsigned int fade = 500, bool resetMix = false, bool playSound = true);
    virtual bool vfunc_62() { return DAT_00828958 == 3; }
    virtual int vfunc_63() { return DAT_007D5C94; }
    virtual int vfunc_64() { return DAT_007D5C94; }
    void sub_005CE3D0();                    // load the hard-coded mixes
    void sub_005CE110(int mix, int song);   // play a song
    void sub_005BA050(const Class_FrameTime& time);
    void sub_005BA5E0();
    void sub_005CD9F0(bool play);
    static void SetShuffle(bool shuffle) { DAT_00828954 = shuffle; }
    static bool DAT_00828954;               // shuffle
    static bool DAT_00828955;               // playing in the car
    static int DAT_00828958;                // play state
    static bool DAT_0082895C;               // start a new song when done stopping
    static Class_MenuClient* DAT_00828960;  // the current menu client
    static float DAT_00828968;              // elapsed time
    static int DAT_007D5C90;                // the current song in the mix
    static int DAT_007D5C94;                // the current mix
    static bool DAT_007D5C98;               // should play
    void* m_Background;                     // +0x6C
    void* m_LeftPane;                       // +0x70
    void* m_RightPane;                      // +0x74
    void* m_TapePane;                       // +0x78
    void* m_Artist;                         // +0x7C
    void* m_Track;                          // +0x80
    void* m_Details;                        // +0x84
    void* m_AddRemove;                      // +0x88
    void* m_PlayStop;                       // +0x8C
    void* m_Shuffle;                        // +0x90
    void* m_MixBackground;                  // +0x94
    void* m_LibraryBackground;              // +0x98
    Class_Sprite* m_LeftSprocket;           // +0x9C
    Class_Sprite* m_RightSprocket;          // +0xA0
    Class_MenuClient* m_MixMenu;            // +0xA4
    Class_MenuClient* m_LibraryMenu;        // +0xA8
    Class_Scroller* m_Scroller;             // +0xAC
    Class_005E1BB0* m_MixScrollBar;         // +0xB0
    Class_005E1BB0* m_LibraryScrollBar;     // +0xB4
};

void HUDTapePlayer::vfunc_60(int mix)
{
    int song;
    if (14 == mix) {
        mix = 13;
    }
    if (DAT_00828954) {
        song = -1;
        int row;
        if (mix == 13) {
            row = 0;
        } else {
            row = mix;
        }
        while (-1 != Class_MixRecord::sub_005CD6D0()->m_Mixes[row][song + 1] && song < 107) {
            song++;
        }
        if (song > -1) {
            song = sub_00401330(0, song);
        }
    } else {
        song = DAT_007D5C90 + 1;
        int row;
        if (mix == 13) {
            row = 0;
        } else {
            row = mix;
        }
        if (song >= 108 || -1 == Class_MixRecord::sub_005CD6D0()->m_Mixes[row][song]) {
            song = 0;
        }
    }
    sub_005CE110(mix, song);
    DAT_007D5C90 = song;
}

// ============================================================================
// [VERIFIED] HUDTapePlayer::vfunc_01 (0x005CE9D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTapePlayer::vfunc_01 (0x005CE9D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005CE7D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDTapePlayer
{
public:
    virtual void vfunc_00();
    virtual HUDTapePlayer* vfunc_01(int a1);
};

HUDTapePlayer* HUDTapePlayer::vfunc_01(int a1)
{
    sub_005CE7D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

