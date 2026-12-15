// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ParamVector_AnimationRetargetingTrack_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::ParamVector<AnimationRetargetingTrack>::vfunc_01 (0x0041C260, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: fight::ParamVector<AnimationRetargetingTrack>: Always returns 6.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041C260.cpp --va 0x0041C260 --bin pc --match 'vfunc_01@?$ParamVector@VAnimationRetargetingTrack@@@fight@@|vfunc_01@?$ParamVector@VAnimationRetargetingTrack@@@fight@|vfunc_01@?$ParamVector@UAnimationRetargetingTrack@@@fight@'
// bin: pc
// va: 0x0041C260
// what: fight::ParamVector<AnimationRetargetingTrack>: Always returns 6.
// how: twin
// unit: byte twin of xb 0x000E7A50 (fight::ParamVector<AnimationRetargetingTrack>::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as fight::ParamVector<AnimationRetargetingTrack>::vfunc_01 (Proto 0x0018B8B0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamVector<AnimationRetargetingTrack>::vfunc_01 (Proto 0x000E7A50, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AnimationRetargetingTrack;

namespace fight { 
template <class T0> class ParamVector
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
}

template <> int fight::ParamVector<AnimationRetargetingTrack>::vfunc_01()
{
    return 6;
}

// ============================================================================
// [VERIFIED] fight::ParamVector<AnimationRetargetingTrack>::vfunc_04 (0x00643A80, 269 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Reads a named three-component vector from a script, reporting errors for a missing name, then passes it to the handler.
// ============================================================================
// bin: pc
// va: 0x00643A80
// what: Reads a named three-component vector from a script, reporting errors for a missing name, then passes it to the handler.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00643A80.cpp --va 0x00643A80 --bin pc --match 'sub_00643A80@Owner'
namespace choreo {struct ScriptReader {
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual bool v4();virtual const char* v5();virtual const char* v6();virtual void v7(const char*);virtual void v8();virtual void v9();virtual void v10(const char*,float*,int);virtual void v11();virtual void v12();virtual void v13();virtual bool v14();
bool sub_00647DD0(const char*);__forceinline bool lookup(const char* n){return sub_00647DD0(n);}void sub_00646620();
};}
extern "C" char DAT_007662F4[],DAT_007662CC[],DAT_007662A4[],DAT_00751A48[],DAT_007662A0[],DAT_0076629C[];
extern "C" void __cdecl sub_006465A0(choreo::ScriptReader*,const char*,...);
struct Vec {float x,y,z;};
struct Owner {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5(void*,const Vec*);const char* name;void sub_00643A80(void*,choreo::ScriptReader*);};
void Owner::sub_00643A80(void* object,choreo::ScriptReader* s) {
if(!s->v4()){sub_006465A0(s,DAT_007662F4,name);s->sub_00646620();return;}
if(!s->lookup(name)) {
bool string=s->v14();const char* n=name;
if(string)sub_006465A0(s,DAT_007662CC,s->v6(),n);
else sub_006465A0(s,DAT_007662A4,s->v5(),n);
s->v9();s->sub_00646620();return;
}
s->v7(name);Vec v={0,0,0};
s->v10(DAT_00751A48,&v.x,0);s->v10(DAT_007662A0,&v.y,0);s->v10(DAT_0076629C,&v.z,0);
s->v8();v5(object,&v);s->sub_00646620();
}

