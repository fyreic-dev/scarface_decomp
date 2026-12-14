// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Targeting.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] Targeting::vfunc_00 (0x00610B70, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// Targeting::vfunc_00 (0x00610B70, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082CD18[];

class Targeting
{
public:
    virtual void* vfunc_00();
};

void* Targeting::vfunc_00()
{
    return DAT_0082CD18;
}

// ============================================================================
// [VERIFIED] Targeting::vfunc_04 (0x00610B80, 91 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DanceState::vfunc_04 (PC 0x0056DE40), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x00610B80
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// Targeting::vfunc_04 (PC 0x00610B80, 91 bytes)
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

class Targeting
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_004444D0(int);
};

void Targeting::vfunc_04(int a1)
{
    Class_0043C730 local_10(10);
    sub_004444D0(a1);
}

// ============================================================================
// [VERIFIED] Targeting::vfunc_09 (0x00610BE0, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00610BE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00610BE0.cpp --va 0x00610BE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@Targeting@@|vfunc_09@Targeting@' --size 46

// unit: same source as xb 0x001F6250 (Targeting::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// Targeting::vfunc_09 (0x001F6250, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_00615050();
};

extern "C" int DAT_00825A78;
extern "C" int __cdecl sub_00613670(void);

class Targeting {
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
    virtual void vfunc_09(int a1);
    char m_pad04[0x141];
    bool m_Field145; // +0x145
    bool m_Field146; // +0x146
};

void Targeting::vfunc_09(int arg0) {
    int value;

    value = DAT_00825A78;
    if (value) {
        value = sub_00613670();
        if (value) {
            ((Object *)value)->sub_00615050();
        }
        m_Field145 = true;
        m_Field146 = true;
    }
}

// ============================================================================
// [VERIFIED] Targeting::vfunc_01 (0x00610DB0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// Targeting::vfunc_01 (0x00610DB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00610B60(void);
extern "C" void __cdecl sub_0043CE70(int);

class Targeting
{
public:
    virtual void vfunc_00();
    virtual Targeting* vfunc_01(int a1);
};

Targeting* Targeting::vfunc_01(int a1)
{
    sub_00610B60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] Targeting::vfunc_08 (0x00612880, 413 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Validates the current target, records changes and time, dispatches a mode-specific selection update, and notifies the player controller.
// ============================================================================
// bin: pc
// va: 0x00612880
// what: Validates the current target, records changes and time, dispatches a mode-specific selection update, and notifies the player controller.
// tool: gpt-6.1-sol
// how: read

struct Info;
struct Node {void sub_0040D150(int);};
struct Owner {char pad[0x178];Node*node;};
struct Sub {void sub_00570BB0();};
struct Resource {char pad[0x20];void*handle;};
struct Provider {Resource*sub_00636740();};
struct Global {char pad[0x1ac];Owner*owner;Sub embedded;Provider*sub_005755D0();bool sub_005729C0();};
struct Clock {char pad[0x2c];unsigned time;};
extern "C" Global*DAT_00825A78;
extern "C" Clock*DAT_0080AC04;
extern "C" Info*sub_00443A00(unsigned);
extern "C" bool sub_006134E0(Info*),sub_00612DB0(Info*);
extern "C" void sub_00420830(void*,int);
struct Self {
 char pad[0xe0];unsigned id;char more[0x28];int mode;Info*cached;unsigned time;char extra[0x2b];bool flag;
 void sub_00611070(int);void sub_00610E40();bool sub_00611130(Info*);bool sub_00610FD0();void sub_00611300();void sub_00611E00();void sub_00611580();void sub_00612780();void sub_00612880(int);
};
void Self::sub_00612880(int arg){
 Global*g=DAT_00825A78;
 if(!g){sub_00611070(0);return;}
 Sub*p=&g->embedded;if(p)p->sub_00570BB0();
 sub_00610E40();
 if(!sub_00443A00(id)||!sub_00611130(sub_00443A00(id))||sub_00610FD0())sub_00611070(0);
 if(!sub_006134E0(sub_00443A00(id)) && cached!=sub_00443A00(id)){cached=sub_00443A00(id);time=DAT_0080AC04->time;}
 sub_00611300();
 switch(mode){
 case 0:if(!g->sub_005729C0())sub_00611580();break;
 case 1:sub_00611E00();break;
 case 2:{
  void*h=0;
  if(g->sub_005755D0()&&g->sub_005755D0()->sub_00636740()){
   h=g->sub_005755D0()->sub_00636740()->handle;
   if(h)sub_00420830(h,0);
  }
  flag=sub_00612DB0(sub_00443A00(id));
  if(h)sub_00420830(h,1);
  break;
 }}
 sub_00612780();
 Owner*o=g->owner;if(o){Node*n=o->node;if(n)n->sub_0040D150(arg);}
}

