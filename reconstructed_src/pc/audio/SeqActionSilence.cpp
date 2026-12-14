// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionSilence.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionSilence::vfunc_02 (0x006FA650, 33 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FA650
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FA650.cpp --va 0x006FA650 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@SeqActionSilence@audio@@|vfunc_02@SeqActionSilence@audio@' --size 33

// unit: same source as xb 0x002DCAA0 (audio::SeqActionSilence::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// audio::SeqActionSilence::vfunc_02 (0x002DCAA0, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_006F57A0(int, int);

namespace audio {

class SeqActionSilence {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1, bool a2);
    char m_pad04[0x10];
    int m_Field14; // +0x14
};

void SeqActionSilence::vfunc_02(int a1, bool a2) {
    sub_006F57A0(2, a1);
    if (a2) {
        m_Field14 = 0;
    }
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqActionSilence::vfunc_01 (0x006FA680, 29 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqActionSilence::vfunc_01 (0x002DCAD0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionSilence::vfunc_01 (0x006FA680, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_006DC040(void);

namespace audio {

class SeqActionSilence
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
    void sub_006F57A0(int, int);
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
};

void SeqActionSilence::vfunc_01(int a1)
{
    m_Field1C = sub_006DC040();
    sub_006F57A0(3, a1);
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionSilence::vfunc_05 (0x006FA6C0, 113 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: While in state three, accumulates elapsed milliseconds and invokes the completion operation when the configured limit is reached.
// ============================================================================
// bin: pc
// va: 0x006FA6C0
// what: While in state three, accumulates elapsed milliseconds and invokes the completion operation when the configured limit is reached.
// tool: gpt-6.1-sol
// how: read

extern "C" unsigned __cdecl sub_006DC040();
struct Self {
 char pad[12];int state;int pad10;unsigned elapsed;float limit;unsigned last;
 void sub_006F57A0(int,int);
 void sub_006FA6C0(int);
};
void Self::sub_006FA6C0(int arg) {
 if(state==3){
 unsigned t=sub_006DC040();
 unsigned d=t-last;
 elapsed+=d;
 last=t;
 if((float)elapsed>=limit) {
 elapsed=(unsigned)limit;
 sub_006F57A0(0,arg);
 }
 }
}

// ============================================================================
// [VERIFIED] audio::SeqActionSilence::vfunc_00 (0x006FA780, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionSilence::vfunc_00 (0x006FA780, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F7C54[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionSilence
{
public:
    virtual SeqActionSilence* vfunc_00(int a1);
};

SeqActionSilence* SeqActionSilence::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7C54, (int)this);
    }
    return this;
}

}

