// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/RageState.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] RageState::vfunc_00 (0x005862B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// RageState::vfunc_00 (0x005862B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827174[];

class RageState
{
public:
    virtual void* vfunc_00();
};

void* RageState::vfunc_00()
{
    return DAT_00827174;
}

// ============================================================================
// [VERIFIED] RageState::vfunc_04 (0x005862C0, 91 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DanceState::vfunc_04 (PC 0x0056DE40), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x005862C0
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// RageState::vfunc_04 (PC 0x005862C0, 91 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C730
{
public:
    Class_0043C730(int a1) { sub_0043C710(a1); }
    void sub_0043C710(int);
    ~Class_0043C730();
    char m_pad00[0x4];
};

class RageState
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_004444D0(int);
};

void RageState::vfunc_04(int a1)
{
    Class_0043C730 local_10(10);
    sub_004444D0(a1);
}

// ============================================================================
// [VERIFIED] RageState::vfunc_01 (0x00586B50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// RageState::vfunc_01 (0x00586B50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00586A10(void);
extern "C" void __cdecl sub_0043CE70(int);

class RageState
{
public:
    virtual void vfunc_00();
    virtual RageState* vfunc_01(int a1);
};

RageState* RageState::vfunc_01(int a1)
{
    sub_00586A10();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] RageState::vfunc_08 (0x00586BF0, 732 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances an input-driven state machine with hold timers, threshold notifications and timed transitions, then updates a handler and scalar.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00586BF0.cpp --va 0x00586BF0 --bin pc --match sub_00586BF0@Obj
// bin: pc
// what: Advances an input-driven state machine with hold timers, threshold notifications and timed transitions, then updates a handler and scalar.
// va: 0x00586BF0
// tool: claude-haiku
// how: read

typedef unsigned U32;
extern "C" char DAT_007496EC[];
extern "C" U32 DAT_007CF8D4,DAT_007CF8D8;
struct Delta{int pad;U32 dt;};
struct Class_006EBBD0{ char pad[12]; ~Class_006EBBD0(); };
struct Class_006EB7A0 : Class_006EBBD0 { Class_006EB7A0(const char*,int); };
struct Class_0041A6E0{
 char pad[40];int flag;
 void sub_0041A5A0();void sub_006EB9D0(const Class_006EBBD0&);
 __forceinline Class_0041A6E0(){sub_0041A5A0();}~Class_0041A6E0();
};
struct Input{char pad[172];int active;char pad2[300];short button;bool sub_00572880();void sub_00571F50(const Class_0041A6E0&);};
struct Key{int sub_00430580();float sub_00430590();};
extern "C" Key* __stdcall sub_00430570(int,int);
extern "C" Input* DAT_00825A78;
struct Link{char pad[48];int state;};
struct Links{Link* sub_004BF5D0(int);};
extern "C" Links DAT_00825F00;
extern "C" int DAT_00825F04;
extern "C" bool __cdecl sub_005EE430();
struct Obj{
 char pad[48];U32 state;int pad34;U32 timer;char pad3c[16];float threshold;char pad50[136];U32 hold,stateTimer;bool flag0,flag1,pressed;
 bool sub_00586510();void sub_00586A60();bool sub_00586430();void sub_00586330();void sub_00586B70();void sub_005867F0();void sub_005867B0(Delta*);void sub_005863B0();
 void sub_00586BF0(Delta*);
};
void Obj::sub_00586BF0(Delta* dt){
 Input* input=DAT_00825A78;
 if(!input){sub_005867F0();return;}
 if(input->sub_00572880() || !input->active || sub_00430570(149,0)->sub_00430580()){
 if(DAT_00825F00.sub_004BF5D0(DAT_00825F04)->state)sub_005867F0();
 return;
 }
 float value=sub_00430570(73,0)->sub_00430590();
 if(state)stateTimer+=dt->dt;
 switch(state){
 case 0:
 if(sub_00586510()){
 if(input->button==2 && !pressed){pressed=true;hold=0;}
 if(pressed){
 hold+=dt->dt;
 if(hold>500){sub_00586A60();pressed=false;hold=0;}
 if(input->button==3){pressed=false;hold=0;}
 }
 }else{pressed=false;hold=0;}
 if(!flag0 && sub_00586430()){
 flag0=true;
 if(sub_005EE430()){
 Class_0041A6E0 q;
 { Class_006EB7A0 t(DAT_007496EC,0); q.sub_006EB9D0(t); }
 q.flag=1;
 input->sub_00571F50(q);
 }
 }else if(threshold>value)flag0=false;
 break;
 case 1:
 timer+=dt->dt;if(timer>DAT_007CF8D4)sub_00586330();break;
 case 2:
 if(!flag1 && value<1.0f)sub_00586B70();
 if(input->button==1){pressed=true;hold=0;}
 if(pressed){
 hold+=dt->dt;
 if(hold>500){sub_00586B70();pressed=false;hold=0;}
 if(input->button==3){pressed=false;hold=0;}
 }
 break;
 case 4:
 timer+=dt->dt;if(timer>DAT_007CF8D8)sub_005867F0();break;
 }
 sub_005867B0(dt);sub_005863B0();
}

