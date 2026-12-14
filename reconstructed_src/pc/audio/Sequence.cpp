// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/Sequence.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::Sequence::vfunc_12 (0x006ED590, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryAllocatorMalloc::vfunc_12 (0x0028D100), which was matched first;
// its addresses and names were swapped for this function's.
// audio::Sequence::vfunc_12 (0x006ED590, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00811D78;

namespace audio {

class Sequence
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
    virtual int vfunc_12();
};

int Sequence::vfunc_12()
{
    return DAT_00811D78;
}

}

// ============================================================================
// [VERIFIED] audio::Sequence::vfunc_05 (0x006ED6E0, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::Sequence::vfunc_05 (0x002CFC80), which was matched first;
// its addresses and names were swapped for this function's.
// audio::Sequence::vfunc_05 (0x006ED6E0, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field44
{
    void sub_006ED630();
};

extern "C" void __cdecl sub_006ED6A0(void);

namespace audio {

class Sequence
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
    virtual void vfunc_06(int);
    char m_pad04[0x40];
    Field44 m_Field44; // +0x44
};

void Sequence::vfunc_05(int a1)
{
    sub_006ED6A0();
    m_Field44.sub_006ED630();
    vfunc_06(a1);
}

}

// ============================================================================
// [VERIFIED] audio::Sequence::vfunc_03 (0x006ED900, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably constructs this object, zeroing its trailing fields, and registers it with a global when the flag bit is set.
// ============================================================================
// bin: pc
// va: 0x006ED900
// what: Probably constructs this object, zeroing its trailing fields, and registers it with a global when the flag bit is set.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_0077261C[];
extern "C" int DAT_00811D78;
extern "C" void __cdecl sub_006ED6A0(void);
extern "C" void __cdecl sub_006EE890(int, int);

class Class_006ED630
{
public:
    void sub_006ED630();
};

class Class_006ED0C0
{
public:
    void sub_006ED0C0();
};

class Class_006ED900
{
public:
    Class_006ED900* sub_006ED900(int a1);
    int m_Field00; // +0x00
    char m_pad04[0x40];
    int m_Field44; // +0x44
    char m_pad48[0x10];
    int m_Field58; // +0x58
    int m_Field5C; // +0x5C
};

Class_006ED900* Class_006ED900::sub_006ED900(int a1)
{
    m_Field00 = (int)DAT_0077261C;
    sub_006ED6A0();
    ((Class_006ED630*)&m_Field44)->sub_006ED630();
    m_Field58 = 0;
    m_Field5C = 0;
    ((Class_006ED0C0*)this)->sub_006ED0C0();
    if (a1 & 1) {
        int t = DAT_00811D78;
        int v = t ? t + 4 : 0;
        sub_006EE890(v, (int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] audio::Sequence::vfunc_07 (0x006ED960, 64 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006ED960
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006ED960.cpp --va 0x006ED960 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@Sequence@audio@@|vfunc_07@Sequence@audio@' --size 64

// Same machine code as audio::Sequence::vfunc_09 (Proto 0x002947D0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::Sequence::vfunc_07 (Proto 0x006ED960, 64 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006F33F0(int, int);

namespace audio {

class Sequence {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07(int a1);
    bool sub_006ED5C0(int);
    bool sub_006ED820(int);
};

int Sequence::vfunc_07(int arg0) {
    if (sub_006F33F0(arg0, 1) && sub_006ED820(arg0) && sub_006ED5C0(arg0)) {
        return 1;
    }
    return 0;
}

} // namespace audio

