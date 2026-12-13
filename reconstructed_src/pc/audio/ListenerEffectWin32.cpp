// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/ListenerEffectWin32.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::ListenerEffectWin32::vfunc_12 (0x006F6830, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryAllocatorMalloc::vfunc_12 (0x0028D100), which was matched first;
// its addresses and names were swapped for this function's.
// audio::ListenerEffectWin32::vfunc_12 (0x006F6830, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00811DAC;

namespace audio {

class ListenerEffectWin32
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

int ListenerEffectWin32::vfunc_12()
{
    return DAT_00811DAC;
}

}

// ============================================================================
// [VERIFIED] audio::ListenerEffectWin32::vfunc_03 (0x006F6840, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs base cleanup and optionally returns the object to its allocator.
// ============================================================================
// bin: pc
// va: 0x006F6840
// what: Runs base cleanup and optionally returns the object to its allocator.
// how: read
// tool: gpt-6.1-sol
extern "C" void __fastcall sub_006ED0C0(void* self);
extern "C" void __cdecl sub_006EE890(void* a, void* b);
extern "C" char* DAT_00811DAC;

struct Obj {
    Obj* sub_006F6840(int flags);
};

Obj* Obj::sub_006F6840(int flags)
{
    sub_006ED0C0(this);
    if (flags & 1) {
        char* p = DAT_00811DAC;
        void* arg = p ? p+4 : 0;
        sub_006EE890(arg,this);
    }
    return this;
}

