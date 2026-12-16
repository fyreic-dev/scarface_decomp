// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SoundPlayAction.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SoundPlayAction::vfunc_03 (0x0041A9E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SoundPlayAction::vfunc_03 (0x0041A9E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041A670(void);
extern "C" void __cdecl sub_0043CE70(int);

class SoundPlayAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SoundPlayAction* vfunc_03(int a1);
};

SoundPlayAction* SoundPlayAction::vfunc_03(int a1)
{
    sub_0041A670();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] SoundPlayAction::vfunc_07 (0x0041AA00, 430 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls state-specific handlers with the holder's name, enabling extra options for state five, and always returns false.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041AA00.cpp --va 0x0041AA00 --bin pc --match sub_0041AA00@Self
// bin: pc
// what: Calls state-specific handlers with the holder's name, enabling extra options for state five, and always returns false.
// va: 0x0041AA00
// tool: floor-recovery
// how: read

struct Key{int value;Key* sub_004182B0(const char*);};
struct Class_006EBBD0{int data[3];void sub_006EB7A0(const char*,int);void sub_006EB9D0(const Class_006EBBD0&);__forceinline Class_006EBBD0(const char*s,int n){sub_006EB7A0(s,n);}void sub_006EBBD0(); ~Class_006EBBD0() { sub_006EBBD0(); }};
struct Class_0041A6E0{int data[11];void sub_0041A5A0();__forceinline Class_0041A6E0(){sub_0041A5A0();}~Class_0041A6E0();};
struct Manager{bool sub_004019A0();void sub_00571F50(Class_0041A6E0*);};
struct Other{char pad[0x50];Manager*manager;char p54[0x3c];char p90[0xe4];int enabled;};
struct Container{char pad[12];Other*other;};
struct Holder{int sub_0041EF40();const char* sub_0041EE10();};
extern "C" {extern char DAT_00731190[],DAT_00731198[],DAT_00731170[],DAT_0073117C[];void sub_004A3590(const Key&,void*,bool);void sub_0049CD90(const char*,const char*,const char*);}
struct Self{char pad[8];Holder*holder;Container*container;bool sub_0041AA00(int);
__forceinline bool Valid(){return container&&holder;}};
bool Self::sub_0041AA00(int unused){
if(!Valid()) return false;
int state=holder->sub_0041EF40();
if(state==0){
Other*other=container->other;
if(other&&other->enabled){Key key;sub_004A3590(*key.sub_004182B0(holder->sub_0041EE10()),other->p90,other->manager->sub_004019A0());return false;}
}else if(state==1||state==5){
Other*other=container->other;
if(other){Class_0041A6E0 opts;((Class_006EBBD0*)&opts)->sub_006EB9D0(Class_006EBBD0(holder->sub_0041EE10(),1));if(state==5){opts.data[3]=1;opts.data[10]=1;}other->manager->sub_00571F50(&opts);}
}else if(state==2){}
else if(state==3){sub_0049CD90(DAT_00731190,DAT_00731198,holder->sub_0041EE10());return false;}
else if(state==4){sub_0049CD90(DAT_00731170,DAT_0073117C,holder->sub_0041EE10());return false;}
return false;
}

