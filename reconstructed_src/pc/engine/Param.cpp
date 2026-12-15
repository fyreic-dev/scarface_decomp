// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Param.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::Param::vfunc_03 (0x006433F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// fight::Param::vfunc_03 (0x006433F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006433E0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace fight {

class Param
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Param* vfunc_03(int a1);
};

Param* Param::vfunc_03(int a1)
{
    sub_006433E0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] fight::Param::vfunc_11 (0x006434A0, 175 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Checks the reader's name against the expected ID before loading the named record.
// ============================================================================
// bin: pc
// va: 0x006434A0
// what: Checks the reader's name against the expected ID before loading the named record.
// how: read
// tool: gpt-6.1-sol
extern "C" int __cdecl sub_006683B0(const char*);
extern "C" int DAT_007EB870;
namespace choreo {struct ScriptReader{
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();
 virtual bool ready();virtual const char* name();virtual void v6();
 virtual void start(const char*);virtual void end();virtual void v9();virtual void v10();
 virtual void read(int,char*,int,int);
 bool sub_00646620();
};}
struct Obj{
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();
 virtual void setName(char*);virtual int id();virtual void v8();virtual void v9();virtual void v10();virtual void v11();
 virtual void read(choreo::ScriptReader*);
 bool sub_006434A0(choreo::ScriptReader*);
};
bool Obj::sub_006434A0(choreo::ScriptReader* r){
 if(!r->ready())return false;
 const char* n=r->name();int h=sub_006683B0(n);
 if(h!=id())return false;
 r->start(n);
 __declspec(align(8)) char buffer[256]="";
 r->read(DAT_007EB870,buffer,256,0);
 setName(buffer);read(r);r->end();return r->sub_00646620();
}

