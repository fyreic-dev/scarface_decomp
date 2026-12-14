// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionVarVolume.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionVarVolume::vfunc_00 (0x006F9250, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionVarVolume::vfunc_00 (0x006F9250, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F78A4[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionVarVolume
{
public:
    virtual SeqActionVarVolume* vfunc_00(int a1);
};

SeqActionVarVolume* SeqActionVarVolume::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F78A4, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionVarVolume::vfunc_06 (0x006F9310, 19 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F9310
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F9310.cpp --va 0x006F9310 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@SeqActionVarVolume@audio@@|vfunc_06@SeqActionVarVolume@audio@' --size 19

// Same machine code as audio::SeqActionVarVolume::vfunc_06 (0x002DB6D0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionVarVolume::vfunc_06 (0x006F9310, 19 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace audio {

struct Unk_006F9310_2 {
    char pad_00[0x20]; /* off 0x0 */
    int unk20;         /* off 0x20 */
};

struct Unk_006F9310 {
    char pad_00[0x4];      /* off 0x0 */
    Unk_006F9310_2 *unk04; /* off 0x4 */
};

class SeqActionVarVolume {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int a1);
    int m_Field04; // +0x04
};

void SeqActionVarVolume::vfunc_06(int arg0) {
    int value = m_Field04 + 8;
    Unk_006F9310 *ptr = (Unk_006F9310 *)arg0;

    ptr->unk04->unk20 = value;
}

} // namespace audio

