// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/LayerTemplate.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::LayerTemplate::vfunc_06 (0x006F0400, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::LayerTemplate::vfunc_06 (0x002D1CF0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x006F0400
// what: Loads the audio layer template's data, then stores the name key of its name string.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_006DC190(...);
struct C_006eb6d0 { int sub_006EB6D0(); };
struct C_006eccf0 { bool sub_006ECCF0(unsigned int); };

extern "C" bool __fastcall sub_006F0400(char* value, int unused, int value2)
{
    bool result = ((C_006eccf0*)(int)value)->sub_006ECCF0((unsigned int)value2);
    int value3 = (int)((C_006eb6d0*)((int)value + 60))->sub_006EB6D0();
    *(int*)((char*)(int)value + 0x6c) = (int)sub_006DC190((unsigned int)value3, (unsigned int)0);
    return result;
}

// ============================================================================
// [VERIFIED] audio::LayerTemplate::vfunc_12 (0x006F04A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryAllocatorMalloc::vfunc_12 (0x0028D100), which was matched first;
// its addresses and names were swapped for this function's.
// audio::LayerTemplate::vfunc_12 (0x006F04A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00811D7C;

namespace audio {

class LayerTemplate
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

int LayerTemplate::vfunc_12()
{
    return DAT_00811D7C;
}

}

// ============================================================================
// [VERIFIED] audio::LayerTemplate::vfunc_03 (0x006F0610, 99 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Unregisters a member, runs cleanup and optionally frees the object.
// ============================================================================
// bin: pc
// va: 0x006F0610
// what: Unregisters a member, runs cleanup and optionally frees the object.
// how: read
// tool: gpt-6-luna
struct Scar; struct Part { void sub_006EBBD0(); }; struct Mid { void sub_006F2C40(void*); };
extern "C" int DAT_00811d7c; extern "C" char DAT_0085d13c; extern "C" char DAT_007728e0;
extern "C" void __cdecl sub_006EE890(int,Scar*);
struct Scar { int vt; char pad[0x24]; void sub_006ED0C0(); Scar* sub_006F0610(int); };
Scar* Scar::sub_006F0610(int flag) {
 vt=(int)&DAT_007728e0;
 ((Mid*)&DAT_0085d13c)->sub_006F2C40((char*)this+0x28);
 ((Part*)((char*)this+0x3c))->sub_006EBBD0();
 ((Part*)((char*)this+0x30))->sub_006EBBD0();
 sub_006ED0C0();
 if(flag&1) {
  int p=DAT_00811d7c;
  sub_006EE890(p ? p+4 : 0,this);
 }
 return this;
}

