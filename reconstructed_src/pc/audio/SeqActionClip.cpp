// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionClip.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionClip::vfunc_02 (0x006FB7E0, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears a counter when the flag is set, then calls a routine with the argument, unless a lock flag is set.
// ============================================================================
// bin: pc
// va: 0x006FB7E0
// what: Clears a counter when the flag is set, then calls a routine with the argument, unless a lock flag is set.
// tool: claude-haiku
struct Obj {
    char pad[0x14];
    int i14;
    char pad2[0x8];
    unsigned char b20;
    void sub_006F57A0(int x, int y);
    void sub_006FB7E0(int a, unsigned char b);
};

void Obj::sub_006FB7E0(int a, unsigned char b)
{
    if (b20 != 0) {
        return;
    }
    if (b != 0) {
        i14 = 0;
    }
    sub_006F57A0(1, a);
}

// ============================================================================
// [VERIFIED] audio::SeqActionClip::vfunc_03 (0x006FB810, 54 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FB810
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FB810.cpp --va 0x006FB810 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@SeqActionClip@audio@@|vfunc_03@SeqActionClip@audio@' --size 54

// Same machine code as audio::SeqActionClip::vfunc_03 (0x002DDC10), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionClip::vfunc_03 (0x006FB810, 54 bytes)

extern "C" void __cdecl sub_006EFC90(int);
extern "C" int __cdecl sub_006EFCE0(int);

namespace audio {

class SeqActionClip {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
    void sub_006F57A0(int, int);
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
};

void SeqActionClip::vfunc_03(int arg0) {
    if (m_Field1C && sub_006EFCE0(m_Field1C) == 1) {
        sub_006EFC90(m_Field1C);
    }
    sub_006F57A0(4, arg0);
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqActionClip::vfunc_04 (0x006FB850, 54 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FB850
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FB850.cpp --va 0x006FB850 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@SeqActionClip@audio@@|vfunc_04@SeqActionClip@audio@' --size 54

// Same machine code as audio::SeqActionClip::vfunc_04 (0x002DDC50), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionClip::vfunc_04 (0x006FB850, 54 bytes)

extern "C" void __cdecl sub_006EFC90(int);
extern "C" int __cdecl sub_006EFCE0(int);

namespace audio {

class SeqActionClip {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_006F57A0(int, int);
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
};

void SeqActionClip::vfunc_04(int arg0) {
    if (m_Field1C && sub_006EFCE0(m_Field1C) == 1) {
        sub_006EFC90(m_Field1C);
    }
    sub_006F57A0(5, arg0);
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqActionClip::vfunc_00 (0x006FB9B0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionClip::vfunc_00 (0x006FB9B0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F7EB4[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionClip
{
public:
    virtual SeqActionClip* vfunc_00(int a1);
};

SeqActionClip* SeqActionClip::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7EB4, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionClip::vfunc_01 (0x006FBF40, 105 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FBF40
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FBF40.cpp --va 0x006FBF40 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@SeqActionClip@audio@@|vfunc_01@SeqActionClip@audio@' --size 105

extern "C" void __cdecl sub_006EFCB0(int);
extern "C" void __cdecl sub_006EFD30(int, bool);
extern "C" void __stdcall sub_006FB9E0(int, int);

struct Unk_006FBF40 {
    char pad_00[0xC]; /* off 0x0 */
    bool unk0C;       /* off 0xC */
};

namespace audio {

class SeqActionCrossFade {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
    void sub_006F57A0(int, int);
    void sub_006FB890(int);
    void sub_006FBB60(int);
    int m_Field04; // +0x04
    char m_pad08[0x10];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

void SeqActionCrossFade::vfunc_01(int arg0) {
    if (m_Field18 && m_Field1C) {
        sub_006FB9E0(arg0, 1);
        sub_006FBB60(arg0);
        sub_006FB890(arg0);
        Unk_006FBF40 *ptr = (Unk_006FBF40 *)m_Field04;
        sub_006EFD30(m_Field1C, ptr->unk0C);
        sub_006EFCB0(m_Field1C);
        sub_006F57A0(3, arg0);
        return;
    }
    sub_006F57A0(5, arg0);
}

} // namespace audio

