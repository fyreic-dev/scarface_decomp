// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StatePropObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropObject::vfunc_64 (0x00609860, 64 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00609860
// what: Makes a sound player for a state prop (0x004A66A0): the sound named, at the position and with the
// what: velocity given, not one that can always play.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

#include <string.h>

namespace math { struct Vector { float x; float y; float z; }; }

struct Class_00609860_Description
{
    const math::Vector* m_Position;     // +0x00
    const math::Vector* m_Velocity;     // +0x04
    const char* m_Name;                 // +0x08
    bool m_CanAlwaysPlay;               // +0x0C
};

extern "C" void* __cdecl sub_004A66A0(Class_00609860_Description* description);

class StatePropObject
{
public:
    void* sub_00609860(const char* name, const math::Vector* position, const math::Vector* velocity);
};

void* StatePropObject::sub_00609860(const char* name, const math::Vector* position, const math::Vector* velocity)
{
    Class_00609860_Description description;
    memset(&description, 0, sizeof(description));
    description.m_Name = name;
    description.m_Position = position;
    description.m_Velocity = velocity;
    description.m_CanAlwaysPlay = false;
    return sub_004A66A0(&description);
}

// ============================================================================
// [VERIFIED] StatePropObject::vfunc_04 (0x0060B760, 710 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves the source object, refreshes its handle and loaded resource, applies its name and duration, and registers the updated object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060B760.cpp --va 0x0060B760 --bin pc --match sub_0060B760@Target
// bin: pc
// what: Resolves the source object, refreshes its handle and loaded resource, applies its name and duration, and registers the updated object.
// va: 0x0060B760
// tool: gpt-6.1-sol
// how: read

struct Class_0043C730 {int v;void sub_0043C710(unsigned);Class_0043C730(unsigned x){sub_0043C710(x);}~Class_0043C730();};
struct Info {char p[0x14];void**begin,**end;int size(){return end-begin;}};
struct Object {char p[0x30];unsigned id;char p34[0x14];Info*info;char p4c[0xc];const char*file;char p5c[0xb4];float duration;char p114[0x18];const char*name;char p130[0x43];unsigned char flags;void sub_00630A60();};
struct Handle {unsigned value;void sub_004BF5B0(Object*);};
extern "C" unsigned DAT_007C6480;
extern "C" Object*DAT_0082CCA0;
extern "C" int DAT_0082CBA4;
extern "C" char DAT_007DDA84[],DAT_007B8C70[],DAT_007D9D38[],DAT_0073BB18[];
extern "C" Object*sub_00443A00(unsigned);
extern "C" unsigned sub_006DC190(const char*,unsigned);
extern "C" Object*sub_005EA010(unsigned);
extern "C" void*sub_00444540(unsigned,int);
extern "C" void*sub_007027CC(void*,int,void*,void*,int);
extern "C" void sub_0049AEC0(void*);
extern "C" bool sub_005EC7C0();
struct System {void sub_00528AD0(void*);};
extern "C" System*DAT_00824978;
struct Target {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual void v57();virtual void v58();virtual void v59();virtual void v60();virtual void v61();virtual void v62();virtual void v63();virtual void*Load(const char*,void*,int);
int x4;const char*name;char pc[0x58];char matrix[64];char pa4[0x14];const char*source;unsigned id;Handle handle;char pc4[0x14];unsigned resource;char pdc[0x20];void*obj;char p100[8];void*loaded;char p10c[0x1d];unsigned char flags;
void sub_004453D0(const char*,int,const char*);void sub_004430D0(int);void sub_0060AA40();void sub_0060A370(float);void sub_0060ADC0(bool);void sub_0060B760(int);
};
void Target::sub_0060B760(int arg){
Class_0043C730 guard(DAT_007C6480);
if(source){
if(!sub_00443A00(handle.value)){
DAT_0082CCA0=sub_005EA010(sub_006DC190(source,0));
if(DAT_0082CCA0){handle.sub_004BF5B0(DAT_0082CCA0);id=sub_00443A00(handle.value)->id;DAT_0082CCA0->sub_00630A60();}
else flags|=4;
}
}else if(id){
DAT_0082CCA0=(Object*)sub_007027CC(sub_00444540(id,0),0,DAT_007B8C70,DAT_007DDA84,0);
if(DAT_0082CCA0){handle.sub_004BF5B0(DAT_0082CCA0);sub_00443A00(handle.value)->sub_00630A60();}
}
if((!name||!*name)&&sub_00443A00(handle.value)){
const char*n=sub_00443A00(handle.value)->name;if(n&&*n)sub_004453D0(DAT_0073BB18,0,n);
}
sub_004430D0(arg);obj=0;
if(loaded){sub_0049AEC0(loaded);loaded=0;}
if(resource)obj=sub_007027CC(sub_00444540(resource,0),0,DAT_007B8C70,DAT_007D9D38,0);
if(sub_00443A00(handle.value)&&sub_00443A00(handle.value)->file&&*sub_00443A00(handle.value)->file)loaded=Load(sub_00443A00(handle.value)->file,matrix,0);
sub_0060AA40();
Object*current=sub_00443A00(handle.value);DAT_0082CCA0=current;
if(current){
if((current->flags&0x20)&&!(flags&0x40)){flags|=0x40;DAT_0082CBA4++;}
Info*p=current->info;
if(p&&p->size()<2){float duration=current->duration;if(duration>0)sub_0060A370(duration);}
}
sub_0060ADC0(sub_005EC7C0());DAT_00824978->sub_00528AD0(this);
}

// ============================================================================
// [VERIFIED] StatePropObject::vfunc_01 (0x0060C3F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// StatePropObject::vfunc_01 (0x0060C3F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0060B430(void);
extern "C" void __cdecl sub_0043CE70(int);

class StatePropObject
{
public:
    virtual void vfunc_00();
    virtual StatePropObject* vfunc_01(int a1);
};

StatePropObject* StatePropObject::vfunc_01(int a1)
{
    sub_0060B430();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

