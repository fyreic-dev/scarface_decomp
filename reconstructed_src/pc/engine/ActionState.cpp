// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ActionState.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ActionState::vfunc_04 (0x0056B7D0, 91 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | 1 external relocation(s) unchecked
// ============================================================================
// ActionState::vfunc_04 (PC 0x0056B7D0, 91 bytes)
//
// What the code shows:
//   1. A 4-byte local object is set up with the constant 10 (sub_0043C710).
//   2. The single argument is forwarded unchanged to the non-virtual member
//      sub_004444D0 on the same 'this'.
//   3. The local object is torn down again (sub_0043C730). This also happens
//      on unwind, which is why the function carries an EH frame.
//
// Nothing here shows what the constant 10, the scoped object or the forwarded
// call mean, so those keep their stand-in names.

// 4-byte helper object that lives on the stack for the duration of the call.
// Stand-in name kept: only its size and its two calls are visible here.
struct Object
{
    int m_Field00;              // only field; never read here, purpose unknown

    void sub_0043C710(int);     // called first, with 10
    void sub_0043C730();        // called last, and on unwind
};

// RAII wrapper: sub_0043C710 runs in the constructor and sub_0043C730 in the
// destructor, so the pair brackets the body of the scope.
struct ScopedObject
{
    Object m_Object;

    ScopedObject(int value) { m_Object.sub_0043C710(value); }
    ~ScopedObject() { m_Object.sub_0043C730(); }
};

class ActionState
{
public:
    virtual void vfunc_00();
    // The matched ActionState::vfunc_01 is the scalar deleting destructor
    // (it frees 'this' when flags & 1). The stand-in name is kept so it stays
    // the same as in the other matched functions of this class.
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int forwardedArg);

    // Non-virtual member that does the real work; its purpose is not visible here.
    void sub_004444D0(int);
};

// forwardedArg: named for what the code does with it, since it is only passed
// straight through to sub_004444D0.
void ActionState::vfunc_04(int forwardedArg)
{
    // Alive for the whole call; destroyed on normal exit and on unwind.
    ScopedObject scope(10);

    sub_004444D0(forwardedArg);
}

// ============================================================================
// [VERIFIED] ActionState::vfunc_01 (0x0056BBE0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ActionState::vfunc_01 (0x0056BBE0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0056B780(void);
extern "C" void __cdecl sub_0043CE70(int);

class ActionState
{
public:
    virtual void vfunc_00();
    virtual ActionState* vfunc_01(int a1);
};

ActionState* ActionState::vfunc_01(int a1)
{
    sub_0056B780();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ActionState::vfunc_08 (0x0056D3C0, 528 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Processes input button transitions through a timed state machine, starts or cancels context actions, and updates actor flags.
// ============================================================================
// bin: pc
// va: 0x0056D3C0
// what: Processes input button transitions through a timed state machine, starts or cancels context actions, and updates actor flags.
// tool: gpt-6.1-sol
// how: read

typedef unsigned U32;
struct Child {void sub_0040B250();};
struct Linked {char pad[376];Child* child;};
struct Buttons {char pad[28];short a;char pad2[28];short b;};
struct Input {
 char pad[428];Linked* linked;Buttons buttons;
 bool sub_00572C30();bool sub_00572E30();bool sub_00572880();
 bool sub_00572CA0();bool sub_00572CB0();
 void sub_00574990(int);int sub_00572250();
};
struct Context{
 char pad[48];int state;
 bool sub_0056C130();void sub_0056C420();void sub_0056C5F0();bool sub_0056B940();
};
struct Timer{char pad[44];U32 now;};
struct Delta{int pad;U32 dt;};
extern "C" Input* DAT_00825A78;
extern "C" Timer* DAT_0080AC04;
extern "C" U32 DAT_008258F0,DAT_007CF298;
extern "C" int DAT_007CF5B8;
extern "C" Context* __cdecl sub_0056C6E0();
struct Obj{
 char pad[48];U32 state,time,timer;bool flag1,flag2;
 void sub_0056BC00(int,Buttons*,Input*);
 void sub_0056D3C0(Delta*);
};
void Obj::sub_0056D3C0(Delta* dt){
 Input* input=DAT_00825A78;
 if(!input || input->sub_00572C30()) return;
 Buttons* buttons=&input->buttons;
 bool held=input->sub_00572E30();
 if(input->sub_00572880() || held){
 if(held && buttons->a==1)sub_0056BC00(2,buttons,input);
 state=0;
 return;
 }
 switch(state){
 case 0:{
 bool valid=false;
 Context* ctx=sub_0056C6E0();
 if(ctx && ctx->sub_0056C130()) valid=true;
 U32 now=DAT_0080AC04->now;
 if(valid){
 if(buttons->b==1)time=now;
 if(time+250>now && buttons->b==3){
 if(ctx){state=1;ctx->sub_0056C420();}
 return;
 }
 }
 if(buttons->a==1)sub_0056BC00(0,buttons,input);
 break;}
 case 1:{
 Context* ctx=sub_0056C6E0();
 if(!ctx)return;
 if(!ctx->state)state=0;
 if(buttons->b==1){state=0;ctx->sub_0056C5F0();}
 if(!ctx->sub_0056B940()){state=0;ctx->sub_0056C5F0();}
 break;}
 case 2:
 case 3:
 timer+=dt->dt;
 if(!flag2 && timer>=DAT_008258F0){
 flag1=true;
 if(input->sub_00572CA0() || input->sub_00572CB0()){
 flag2=true;
 input->sub_00574990(0);
 state=3;
 Linked* l=input->linked;
 if(l && l->child)l->child->sub_0040B250();
 }
 }
 if(state==3){if(timer>DAT_007CF298)state=0;}
 else if(timer>DAT_007CF298 && input->sub_00572250()>=DAT_007CF5B8)state=0;
 break;
 }
}

