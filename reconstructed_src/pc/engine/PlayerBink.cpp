// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PlayerBink.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 12 of 13 functions matched (92.31%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_11 (0x00701060, 113 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00701060
// what: Sets the movie's volume: keeps it, and when a movie is open gives each of its sound tracks the
// what: volume squared, on a scale of 65536.
// tool: Claude Fable 5.2

// movie::PlayerBink::vfunc_11 (PC 0x00701060, 113 bytes)
extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, unsigned int track, int volume);

namespace movie {

class PlayerBink
{
public:
    void vfunc_11(float volume);
    char m_pad00[0x1C];
    void* m_Bink;               // +0x1C
    float m_Volume;             // +0x20
    int m_Field24;              // +0x24
    unsigned int m_TrackCount;  // +0x28
    unsigned int m_Tracks[8];   // +0x2C
};

void PlayerBink::vfunc_11(float volume)
{
    m_Volume = volume;
    if (m_Bink) {
        float squared = volume * volume;
        int level = (int)(squared * 65536.0f);
        for (unsigned int i = 0; i < m_TrackCount; i++) {
            BinkSetVolume(m_Bink, m_Tracks[i], level);
        }
    }
}

}

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_14 (0x007010E0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007010E0
// what: 
// tool: the portal's starter code (no AI)

// movie::PlayerBink::vfunc_14 (PC 0x007010E0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace movie {

class PlayerBink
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
    virtual bool vfunc_14(int a1);
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
};

bool PlayerBink::vfunc_14(int a1)
{
    if (m_Field1C) {
        *(int*)(a1 + 4) = *(int*)m_Field1C;
        *(int*)a1 = *(int*)(m_Field1C + 4);
        return true;
    }
    return false;
}

}

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_15 (0x00701110, 54 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00701110
// what: The movie's frame rate: the Bink file's frame rate over its divisor, or 0 when no movie is open.
// tool: Claude Fable 5.2

// movie::PlayerBink::vfunc_15 (PC 0x00701110, 54 bytes)
namespace movie {

// The part of Bink's own record this reads.
struct Bink
{
    char m_pad00[0x14];
    unsigned int m_FrameRate;      // +0x14
    unsigned int m_FrameRateDiv;   // +0x18
};

class PlayerBink
{
public:
    float vfunc_15();
    char m_pad00[0x1C];
    Bink* m_Bink;   // +0x1C
};

float PlayerBink::vfunc_15()
{
    return m_Bink ? (float)m_Bink->m_FrameRate / (float)m_Bink->m_FrameRateDiv : 0.0f;
}

}

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_16 (0x00701150, 14 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00701150
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00701150.cpp --va 0x00701150 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_16@PlayerBink@movie@@|vfunc_16@PlayerBink@movie@' --size 14

// movie::PlayerBink::vfunc_16 (Proto 0x002AFEE0), same machine code.
// movie::PlayerBink::vfunc_16 (0x00701150, 14 bytes)

namespace movie {

class PlayerBink {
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
    virtual int vfunc_16();
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
};

struct Unk_00701150 {
    char pad_00[0xC]; /* off 0x0 */
    int unk0C;        /* off 0xC */
};

int PlayerBink::vfunc_16() {
    Unk_00701150 *obj;

    obj = (Unk_00701150 *)m_Field1C;
    if (obj) {
        return obj->unk0C;
    }
    return 0;
}

} // namespace movie

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_04 (0x00701230, 75 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00701230
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00701230.cpp --va 0x00701230 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@PlayerBink@movie@@|vfunc_04@PlayerBink@movie@' --size 75

// Same machine code as movie::PlayerBink::vfunc_04 (Proto 0x002AFFC0), which was matched first;
// its addresses and names were swapped for this function's.
// movie::PlayerBink::vfunc_04 (Proto 0x00701230, 75 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace movie {

class PlayerBink {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1, int a2, int a3);
    char m_pad04[0xC];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
};

void PlayerBink::vfunc_04(int a1, int a2, int a3) {
    int value;

    value = m_Field10;
    if (value != a1) {
        m_Field10 = a1;
        if (a1) {
            ((Object *)a1)->vfunc_00();
        }
        if (value) {
            ((Object *)value)->vfunc_01();
        }
    }
    value = m_Field14;
    if (value != a2) {
        m_Field14 = a2;
        if (a2) {
            ((Object *)a2)->vfunc_00();
        }
        if (value) {
            ((Object *)value)->vfunc_01();
        }
    }
}

} // namespace movie

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_05 (0x00701280, 12 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as movie::PlayerBink::vfunc_05 (Proto 0x002B0010), which was matched first;
// its addresses and names were swapped for this function's.
// movie::PlayerBink::vfunc_05 (Proto 0x00701280, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field14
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
};

namespace movie {

class PlayerBink
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    char m_pad04[0x10];
    Field14* m_Field14; // +0x14
    char m_pad18[0xC];
    bool m_Field24; // +0x24
};

void PlayerBink::vfunc_05()
{
    m_Field24 = false;
    m_Field14->vfunc_09();
}

}

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_06 (0x00701290, 196 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00701290
// what: Opens a movie: picks the sound tracks to play (through DirectSound, or none), sets Bink's file
// what: reader, opens the file paused, sets the volume and tells the renderer the picture's size. The
// what: player ends up ready (state 3), or idle (state 0) when the file did not open.
// tool: Claude Fable 5.2

// movie::PlayerBink::vfunc_06 (PC 0x00701290, 196 bytes)
// The part of Bink's own record this reads.
struct Bink
{
    unsigned int m_Width;    // +0x00
    unsigned int m_Height;   // +0x04
    char m_pad08[0xC8];
    int m_NumTracks;         // +0xD0
};

extern "C" {
__declspec(dllimport) Bink* __stdcall BinkOpen(const char* name, unsigned int flags);
__declspec(dllimport) void __stdcall BinkSetIO(void* reader);
__declspec(dllimport) void __stdcall BinkSetSoundTrack(unsigned int count, unsigned int* tracks);
__declspec(dllimport) int __stdcall BinkSetSoundSystem(void* open, unsigned int param);
__declspec(dllimport) void* __stdcall BinkOpenDirectSound(unsigned int param);
__declspec(dllimport) int __stdcall BinkPause(Bink* bink, int pause);
void __cdecl sub_00702530();             // the game's file reader for Bink
unsigned int __cdecl sub_006EF8F0();     // the game's DirectSound object
extern int DAT_0085D5A4;
}

namespace movie {

class Class_00701290
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(unsigned int width, unsigned int height, int a3, int a4);   // +0x1C
};

class PlayerBink
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name, int a2, int a3, int a4);
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11(float volume);   // +0x2C
    void sub_00701160(int a1);
    int m_Field04;                // +0x04
    int m_Field08;                // +0x08
    char m_pad0C[0x8];
    Class_00701290* m_Renderer;   // +0x14
    int m_State;                  // +0x18
    Bink* m_Bink;                 // +0x1C
    float m_Volume;               // +0x20
    bool m_Field24;               // +0x24
    unsigned int m_TrackCount;    // +0x28
    unsigned int m_Tracks[8];     // +0x2C
};

void PlayerBink::vfunc_06(const char* name, int a2, int a3, int a4)
{
    sub_00701160(a2);
    m_Field24 = false;
    if (m_TrackCount > 0) {
        BinkSetSoundSystem(BinkOpenDirectSound, sub_006EF8F0());
        BinkSetSoundTrack(m_TrackCount, m_Tracks);
    } else {
        BinkSetSoundTrack(0, 0);
    }
    DAT_0085D5A4 = m_Field08;
    BinkSetIO(sub_00702530);
    m_Bink = BinkOpen(name, 0x0A004000);
    if (m_Bink) {
        BinkPause(m_Bink, 1);
        if (m_Bink->m_NumTracks <= 0) {
            m_TrackCount = 0;
        }
        vfunc_11(m_Volume);
        m_Renderer->vfunc_07(m_Bink->m_Width, m_Bink->m_Height, a3, a4);
        m_State = 3;
    } else {
        m_State = 0;
    }
}

}

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_08 (0x00701360, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00701360
// what: 
// tool: the portal's starter code (no AI)

// movie::PlayerBink::vfunc_08 (PC 0x00701360, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F2FC;

namespace movie {

class PlayerBink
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
    char m_pad04[0x14];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

void PlayerBink::vfunc_08()
{
    if (m_Field18) {
        ((void (__stdcall*)(int))DAT_0072F2FC)(m_Field1C);
        m_Field1C = 0;
        m_Field18 = 0;
    }
}

}

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_09 (0x00701390, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00701390
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00701390.cpp --va 0x00701390 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@PlayerBink@movie@@|vfunc_09@PlayerBink@movie@' --size 46

// origin-what:
// origin-tool: the portal's starter code (no AI)

// movie::PlayerBink::vfunc_09 (PC 0x00701390, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F2E0;

namespace movie {

class PlayerBink {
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
    virtual int vfunc_09();
    char m_pad04[0x14];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

int PlayerBink::vfunc_09() {
    int value;

    value = m_Field18;
    if (value == 3) {
        value = m_Field1C;
        value = ((int(__stdcall *)(int, int))DAT_0072F2E0)(value, 0);
        m_Field18 = 4;
        return value;
    }
    if (value == 1) {
        m_Field18 = 2;
    }
    return value;
}

} // namespace movie

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_10 (0x007013C0, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007013C0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_007013C0.cpp --va 0x007013C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@PlayerBink@movie@@|vfunc_10@PlayerBink@movie@' --size 46

// origin-what:
// origin-tool: the portal's starter code (no AI)

// movie::PlayerBink::vfunc_10 (PC 0x007013C0, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F2E0;

namespace movie {

class PlayerBink {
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
    virtual int vfunc_10();
    char m_pad04[0x14];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

int PlayerBink::vfunc_10() {
    int result;

    result = m_Field18;
    if (result == 4) {
        result = m_Field1C;
        result = ((int(__stdcall *)(int, int))DAT_0072F2E0)(result, 1);
        m_Field18 = 3;
        return result;
    }
    if (result == 2) {
        m_Field18 = 1;
    }
    return result;
}

} // namespace movie

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_00 (0x00701580, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// movie::PlayerBink::vfunc_00 (0x00701580, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x00701630. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace movie {
class ControllerSystemXBox_Base0 { public: virtual void sub_00701630(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_00701630(); };

class PlayerBink : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    PlayerBink();
    virtual void sub_00701630();          // the real function; the thunk jumps here
};

PlayerBink::PlayerBink() {}                  // building one is what makes the compiler write its tables and the thunk
}

// ============================================================================
// [VERIFIED] movie::PlayerBink::vfunc_03 (0x00701630, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// movie::PlayerBink::vfunc_03 (0x00701630, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_00701590(void);

namespace movie {

class PlayerBink
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual PlayerBink* vfunc_03(int a1);
};

PlayerBink* PlayerBink::vfunc_03(int a1)
{
    sub_00701590();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

