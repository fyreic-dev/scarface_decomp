// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CameraState.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CameraState::vfunc_04 (0x0056EFC0, 91 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0056EFC0
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// CameraState::vfunc_04 (PC 0x0056EFC0, 91 bytes)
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

class CameraState
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_004444D0(int);
};

void CameraState::vfunc_04(int a1)
{
    Class_0043C730 local_10(10);
    sub_004444D0(a1);
}

// ============================================================================
// [VERIFIED] CameraState::vfunc_01 (0x0056F270, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CameraState::vfunc_01 (0x0056F270, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0056EFB0(void);
extern "C" void __cdecl sub_0043CE70(int);

class CameraState
{
public:
    virtual void vfunc_00();
    virtual CameraState* vfunc_01(int a1);
};

CameraState* CameraState::vfunc_01(int a1)
{
    sub_0056EFB0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CameraState::vfunc_08 (0x0056F290, 284 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Queries the new state under a scoped guard, reports the transition and dispatches state-specific operations or manager mode changes.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0056F290.cpp --va 0x0056F290 --bin pc --match sub_0056F290@Self
// bin: pc
// what: Queries the new state under a scoped guard, reports the transition and dispatches state-specific operations or manager mode changes.
// va: 0x0056F290
// tool: gpt-6.1-sol
// how: read

void sub_005E1BB0(...);
struct Scope { Scope(){sub_005E1BB0(5);} ~Scope(){sub_005E1BB0();} };
struct Manager { void sub_00563360();void sub_00564F30(int); };
Manager* sub_00564F80();
struct Self {
 char pad[0x30];unsigned state;
 unsigned sub_0056F020();void sub_0056F180(unsigned,unsigned);void sub_0056F1E0();void sub_0056F230();void sub_0056F250();
 void sub_0056F290(int);
};
void Self::sub_0056F290(int) {
 Scope scope;
 Manager* p=sub_00564F80();
 if(!p)return;
 unsigned old=state;
 state=sub_0056F020();sub_0056F180(state,old);
 switch(state) {
 case 0:sub_0056F1E0();break;
 case 1:{Manager* p1=sub_00564F80();p1->sub_00564F30(1);break;}
 case 2:sub_0056F230();break;
 case 3:{Manager* p2=sub_00564F80();if(p2)p2->sub_00564F30(2);break;}
 case 4:sub_0056F250();break;
 case 5:if(old!=5)p->sub_00563360();p->sub_00564F30(5);break;
 case 6:p->sub_00564F30(4);break;
 case 8:p->sub_00564F30(6);break;
 case 9:p->sub_00564F30(3);break;
 }
}

