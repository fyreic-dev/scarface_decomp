// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AnimationLoaderObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AnimationLoaderObject::vfunc_00 (0x0056DA00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationLoaderObject::vfunc_00 (0x0056DA00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00825920[];

class AnimationLoaderObject
{
public:
    virtual void* vfunc_00();
};

void* AnimationLoaderObject::vfunc_00()
{
    return DAT_00825920;
}

// ============================================================================
// [VERIFIED] AnimationLoaderObject::vfunc_01 (0x0056DA80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationLoaderObject::vfunc_01 (0x0056DA80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0056DA10(void);
extern "C" void __cdecl sub_0043CE70(int);

class AnimationLoaderObject
{
public:
    virtual void vfunc_00();
    virtual AnimationLoaderObject* vfunc_01(int a1);
};

AnimationLoaderObject* AnimationLoaderObject::vfunc_01(int a1)
{
    sub_0056DA10();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AnimationLoaderObject::vfunc_14 (0x0056DCA0, 156 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Removes this object from a sorted shared list, notifies a service, and releases an eligible resource while clearing its flag.
// ============================================================================
// bin: pc
// va: 0x0056DCA0
// what: Removes this object from a sorted shared list, notifies a service, and releases an eligible resource while clearing its flag.
// tool: gpt-6.1-sol
// how: read

struct Self;
struct Range{Self** volatile begin;Self** volatile end;};
struct Service{void sub_0040A580();int sub_004F1D90();};
struct Obj{bool sub_006E98D0();};
extern "C" Range*DAT_0082591C;
extern "C" Service*DAT_00822C18;
extern "C" int __cdecl sub_0046A550(const void*,const void*);
extern "C" void*(__cdecl *DAT_0072F1D8)(const void*,const void*,unsigned,unsigned,int(__cdecl*)(const void*,const void*));
extern "C" Service* __stdcall sub_0040A540(int);
extern "C" Obj*sub_0047E700(int);
extern "C" void sub_0047FB70(int);
struct Self{char pad[0x24];bool flag;void sub_0056DCA0();};
void Self::sub_0056DCA0(){
 Self*self=this;
 Self**last=DAT_0082591C->end;
 Self**first=DAT_0082591C->begin;
 Self**found=(Self**)DAT_0072F1D8(&self,first,last-first,4,sub_0046A550);
 sub_0040A540(5)->sub_0040A580();
 Self***endPtr=(Self***)&DAT_0082591C->end;
 Self**end=*endPtr;
 Self**src=found+1;
 Self**dst=found;
 if(src!=end){int diff=(char*)dst-(char*)src;do{*(Self**)((char*)src+diff)=*src;++src;}while(src!=end);}
 --*endPtr;
 int value=DAT_00822C18->sub_004F1D90();
 Obj*p=sub_0047E700(value);
 if(p&&p->sub_006E98D0()){sub_0047FB70(value);flag=false;}
}

