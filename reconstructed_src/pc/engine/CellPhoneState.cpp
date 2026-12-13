// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CellPhoneState.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CellPhoneState::vfunc_04 (0x0056F3F0, 91 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DanceState::vfunc_04 (PC 0x0056DE40), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x0056F3F0
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// CellPhoneState::vfunc_04 (PC 0x0056F3F0, 91 bytes)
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

class CellPhoneState
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_004444D0(int);
};

void CellPhoneState::vfunc_04(int a1)
{
    Class_0043C730 local_10(10);
    sub_004444D0(a1);
}

// ============================================================================
// [VERIFIED] CellPhoneState::vfunc_01 (0x0056F480, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CellPhoneState::vfunc_01 (0x0056F480, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0056F3E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class CellPhoneState
{
public:
    virtual void vfunc_00();
    virtual CellPhoneState* vfunc_01(int a1);
};

CellPhoneState* CellPhoneState::vfunc_01(int a1)
{
    sub_0056F3E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CellPhoneState::vfunc_08 (0x0056F670, 244 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks the current actor's state before updating it and sending a script notification.
// ============================================================================
// bin: pc
// va: 0x0056F670
// what: Checks the current actor's state before updating it and sending a script notification.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0056F670.cpp --va 0x0056F670 --bin pc --match 'sub_0056F670' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x00161840 (sub_00161840): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// sub_0056F670 (0x00161840, 246 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    bool sub_005721D0();
    bool sub_00572880();
    void sub_00572150();
    bool sub_00572C30();
    bool sub_00572E30();
};

extern "C" char DAT_00747AC8[];
extern "C" char DAT_00747B04[];
extern "C" int DAT_00825A78;
extern "C" void __cdecl sub_00492520(int, int, int);

class Class_0056F670
{
public:
    void sub_0056F670(int a1);
    void sub_0056F5C0();
    void sub_0056F450();
    char m_pad00[0x30];
    int m_Field30; // +0x30
    bool m_Field34; // +0x34
};

void Class_0056F670::sub_0056F670(int a1){
 Object*o=(Object*)DAT_00825A78;
 if(!o||!m_Field30)return;
 if(o->sub_00572C30()||o->sub_00572E30()||o->sub_00572880())goto reset;
 switch(m_Field30){
 case 3:
  if(!o->sub_005721D0())sub_0056F450();
  return;
 case 2:
  if(m_Field34){
   unsigned short w=*(unsigned short*)((char*)o+0x1e2);
   if(w==1||w==2){sub_00492520((int)o,1,(int)DAT_00747B04);sub_0056F5C0();}
  }
  return;
 case 1:
  if(!o->sub_005721D0())m_Field30=2;
  return;
 default:return;
 }
reset:
 m_Field30=0;
 Object*p=(Object*)DAT_00825A78;
 if(*(int*)((char*)p+0x1ac))p->sub_00572150();
 sub_00492520((int)p,1,(int)DAT_00747AC8);
}

