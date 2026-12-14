// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ZonePkgRenderable.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::ZonePkgRenderable::vfunc_08 (0x00471BC0, 75 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the argument to the ninth virtual method of every object in the list.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00471BC0.cpp --va 0x00471BC0 --bin pc --match sub_00471BC0@C
// bin: pc
// what: Passes the argument to the ninth virtual method of every object in the list.
// va: 0x00471BC0
// tool: gpt-6.1-sol
// how: read

struct Object { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(int); };

struct Vec {Object**begin,**end;unsigned size()const{return end-begin;}Object*operator[](unsigned i){return begin[i];}};
struct C{char pad[0x84];Vec arr;void sub_00471BC0(int a1);};
void C::sub_00471BC0(int a1){for(unsigned i=0;i<arr.size();++i)arr[i]->v08(a1);}

// ============================================================================
// [VERIFIED] renderer::ZonePkgRenderable::vfunc_03 (0x00471E70, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::ZonePkgRenderable::vfunc_03 (0x00471E70, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00471DA0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class ZonePkgRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ZonePkgRenderable* vfunc_03(int a1);
};

ZonePkgRenderable* ZonePkgRenderable::vfunc_03(int a1)
{
    sub_00471DA0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

