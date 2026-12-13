// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SniperState.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SniperState::vfunc_04 (0x0058ACD0, 91 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DanceState::vfunc_04 (PC 0x0056DE40), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x0058ACD0
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// SniperState::vfunc_04 (PC 0x0058ACD0, 91 bytes)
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

class SniperState
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_004444D0(int);
};

void SniperState::vfunc_04(int a1)
{
    Class_0043C730 local_10(10);
    sub_004444D0(a1);
}

// ============================================================================
// [VERIFIED] SniperState::vfunc_08 (0x0058B040, 339 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves a named object on demand and updates a timed state with an optional notification.
// ============================================================================
// bin: pc
// va: 0x0058B040
// what: Resolves a named object on demand and updates a timed state with an optional notification.
// how: read
// tool: gpt-6.1-sol
struct Handle { int value; void sub_004BF5B0(int); };
struct Input { char pad[12]; float dt; };
struct State {
 char pad[0x1b0]; short keys[32];
 bool sub_00572C30(); bool sub_00572E30(); bool sub_00575670(int); bool sub_00572880();
};
struct Obj {
 char pad[0x30]; Handle handle; int mode; float value; char gap[8]; float speed;
 void sub_0058AE70(float,int); void sub_0058AD50(); void sub_0058ADB0(int);
 void sub_0058B040(Input*);
};
extern "C" {
 void* sub_00443A00(int);
 int sub_00444540(const char*,int);
 bool sub_005865E0();
 void sub_004A4500(const char*);
 extern const char DAT_00745E04[], DAT_00749A4C[];
 extern State* DAT_00825A78;
}
void Obj::sub_0058B040(Input* arg) {
 float dt=arg->dt;
 if (!sub_00443A00(handle.value)) {
  handle.sub_004BF5B0(sub_00444540(DAT_00745E04,0));
  if (!sub_00443A00(handle.value)) return;
 }
 if (DAT_00825A78->sub_00572C30() || DAT_00825A78->sub_00572E30() || sub_005865E0() ||
   (!DAT_00825A78->sub_00575670(15) && !DAT_00825A78->sub_00575670(16)) ||
   DAT_00825A78->sub_00572880()) { sub_0058AD50(); return; }
 short* keys=DAT_00825A78->keys;
 if (mode==1) {
  if (keys[23]==2) sub_0058AE70(value-dt*speed,1);
  else if(keys[24]==2) sub_0058AE70(value+dt*speed,1);
 }
 if(keys[15]==1) {
  if(mode==1) {
   ((char*)sub_00443A00(handle.value))[0x2a1]=1;
   sub_004A4500(DAT_00749A4C);
   sub_0058AD50();
  } else sub_0058ADB0(1);
 }
}

// ============================================================================
// [VERIFIED] SniperState::vfunc_01 (0x0058B1A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SniperState::vfunc_01 (0x0058B1A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0058AFF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class SniperState
{
public:
    virtual void vfunc_00();
    virtual SniperState* vfunc_01(int a1);
};

SniperState* SniperState::vfunc_01(int a1)
{
    sub_0058AFF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

