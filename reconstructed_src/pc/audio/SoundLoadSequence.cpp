// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SoundLoadSequence.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SoundLoadSequence::vfunc_01 (0x004A7290, 27 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Decrements the count and invokes a virtual cleanup method when it reaches zero.
// ============================================================================
// bin: pc
// va: 0x004A7290
// what: Decrements the count and invokes a virtual cleanup method when it reaches zero.
// how: read
// tool: gpt-6.1-sol
struct __single_inheritance O;
typedef void (O::*Fn)(int);
struct VT { Fn slots[4]; };
struct O {VT* volatile vt;char pad[48];unsigned short count;void sub_004A7290();};
void O::sub_004A7290() {
 count+=0xffff;
 if(count==0) {
  *(volatile unsigned short*)&count=20000;
  VT* v=vt;
  (this->*v->slots[3])(1);
 }
}

// ============================================================================
// [VERIFIED] SoundLoadSequence::vfunc_02 (0x004A72B0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundLoadSequence::vfunc_02 (0x000830E0), which was matched first;
// its addresses and names were swapped for this function's.
// SoundLoadSequence::vfunc_02 (0x004A72B0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class SoundLoadSequence
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    char m_pad04[0x30];
    unsigned short m_Field34; // +0x34
};

int SoundLoadSequence::vfunc_02()
{
    return m_Field34;
}

// ============================================================================
// [VERIFIED] SoundLoadSequence::vfunc_03 (0x004A7340, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BoatSoundPlayer::vfunc_00 (0x00079FD0), which was matched first;
// its addresses and names were swapped for this function's.
// SoundLoadSequence::vfunc_03 (0x004A7340, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007C6084[];
extern "C" void __cdecl sub_004A72C0(void);
extern "C" void __cdecl sub_006EE890(int, int);

class SoundLoadSequence
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SoundLoadSequence* vfunc_03(int a1);
};

SoundLoadSequence* SoundLoadSequence::vfunc_03(int a1)
{
    sub_004A72C0();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007C6084, (int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] SoundLoadSequence::vfunc_00 (0x006FD9F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FD9F0
// what: 
// tool: the portal's starter code (no AI)

// SoundLoadSequence::vfunc_00 (PC 0x006FD9F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class SoundLoadSequence
{
public:
    virtual void vfunc_00();
    char m_pad04[0x30];
    unsigned short m_Field34; // +0x34
};

void SoundLoadSequence::vfunc_00()
{
    m_Field34 += 1;
}

