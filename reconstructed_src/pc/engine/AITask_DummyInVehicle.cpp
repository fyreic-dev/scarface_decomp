// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_DummyInVehicle.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_DummyInVehicle::vfunc_41 (0x00513890, 204 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: When a trigger and timer permit, sends a flagged event to the actor if its linked target differs, then resets a random delay.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00513890.cpp --va 0x00513890 --bin pc --match sub_00513890@Self
// bin: pc
// what: When a trigger and timer permit, sends a flagged event to the actor if its linked target differs, then resets a random delay.
// va: 0x00513890
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007400C8[];
extern "C" void sub_0049BB10(void*,const char*);
struct Class_0041A6E0{
 char pad[0x28];int flag;
 __forceinline Class_0041A6E0(const char*s){sub_0049BB10(this,s);}
 ~Class_0041A6E0();
};
struct Actor;
struct C3{Actor*sub_00637370();};
struct C2{C3*sub_00636650(int);};
struct Actor{C2*sub_005755D0();void sub_00571F50(Class_0041A6E0*);};
struct Trigger{bool sub_005293B0(int);char pad[12];};
struct Timer{bool sub_00401220();void sub_00401460(int,int);};
struct Self{
 char pad[0x4c];Trigger trigger;bool flag58;char gap[0x13];Timer timer;
 Actor*sub_0050D6B0();void sub_00513890();
};
void Self::sub_00513890(){
 if(trigger.sub_005293B0(2000)){
 flag58=false;
 if(timer.sub_00401220()){
 Actor*e=sub_0050D6B0();
 C2*a=e->sub_005755D0();
 if(a&&a->sub_00636650(0)->sub_00637370()!=e){
 Class_0041A6E0 event(DAT_007400C8);
 event.flag=1;
 e->sub_00571F50(&event);
 timer.sub_00401460(10000,15000);
 }
 }
 }
}

// ============================================================================
// [VERIFIED] AITask_DummyInVehicle::vfunc_00 (0x00514BB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_DummyInVehicle::vfunc_00 (0x00514BB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824374[];

class AITask_DummyInVehicle
{
public:
    virtual void* vfunc_00();
};

void* AITask_DummyInVehicle::vfunc_00()
{
    return DAT_00824374;
}

// ============================================================================
// [VERIFIED] AITask_DummyInVehicle::vfunc_01 (0x00514F40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_DummyInVehicle::vfunc_01 (0x00514F40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00514B40(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_DummyInVehicle
{
public:
    virtual void vfunc_00();
    virtual AITask_DummyInVehicle* vfunc_01(int a1);
};

AITask_DummyInVehicle* AITask_DummyInVehicle::vfunc_01(int a1)
{
    sub_00514B40();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

