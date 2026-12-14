// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionWaitBeat.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionWaitBeat::vfunc_00 (0x006F7C10, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWaitBeat::vfunc_00 (0x006F7C10, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F7478[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionWaitBeat
{
public:
    virtual SeqActionWaitBeat* vfunc_00(int a1);
};

SeqActionWaitBeat* SeqActionWaitBeat::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7478, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionWaitBeat::vfunc_02 (0x006F7E80, 60 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F7E80
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F7E80.cpp --va 0x006F7E80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@SeqActionWaitBeat@audio@@|vfunc_02@SeqActionWaitBeat@audio@' --size 60

// Same machine code as audio::SeqActionWaitBeat::vfunc_02 (0x002DA2A0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWaitBeat::vfunc_02 (0x006F7E80, 60 bytes)

struct Unk_006F7E80_6 {
    char pad_00[0x38]; /* off 0x0 */
    int unk38;         /* off 0x38 */
};

struct Unk_006F7E80_5 {
    Unk_006F7E80_6 *sub_006F0D00(int);
};

struct Unk_006F7E80_4 {
    char pad_00[0x2C];    /* off 0x0 */
    Unk_006F7E80_5 unk2C; /* off 0x2C */
};

struct Unk_006F7E80_3 {
    char pad_00[0x34];     /* off 0x0 */
    Unk_006F7E80_4 *unk34; /* off 0x34 */
};

struct Unk_006F7E80_2 {
    char pad_00[0x24];     /* off 0x0 */
    Unk_006F7E80_3 *unk24; /* off 0x24 */
};

struct Unk_006F7E80 {
    char pad_00[0x14];     /* off 0x0 */
    Unk_006F7E80_2 *unk14; /* off 0x14 */
};

namespace audio {

class SeqActionWaitBeat {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1, int a2);
    void sub_006F57A0(int, int);
    int m_Field04; // +0x04
    char m_pad08[0xC];
    int m_Field14; // +0x14
    int m_Field18; // +0x18
};

void SeqActionWaitBeat::vfunc_02(int arg0, int arg1) {
    Unk_006F7E80 *argPtr = (Unk_006F7E80 *)arg0;
    Unk_006F7E80_6 *ptr;

    ptr = ((Unk_006F7E80_5 *)&argPtr->unk14->unk24->unk34->unk2C)->sub_006F0D00(m_Field04 + 16);
    m_Field18 = (int)ptr;
    if (ptr) {
        m_Field14 = ptr->unk38;
    }
    sub_006F57A0(2, arg0);
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqActionWaitBeat::vfunc_03 (0x006FA6A0, 15 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqActionWaitBeat::vfunc_03 (Proto 0x002A41A0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWaitBeat::vfunc_03 (Proto 0x006FA6A0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_006F57A0(int, int);

namespace audio {

class SeqActionWaitBeat
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
};

void SeqActionWaitBeat::vfunc_03(int a1)
{
    sub_006F57A0(2, a1);
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionWaitBeat::vfunc_04 (0x006FA6B0, 15 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::SpriteObject::vfunc_31 (Proto 0x0021E500), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWaitBeat::vfunc_04 (Proto 0x006FA6B0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_006F57A0(int, int);

namespace audio {

class SeqActionWaitBeat
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
};

void SeqActionWaitBeat::vfunc_04(int a1)
{
    sub_006F57A0(0, a1);
}

}

