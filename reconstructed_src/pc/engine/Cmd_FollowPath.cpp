// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Cmd_FollowPath.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommands::Cmd_FollowPath::vfunc_04 (0x0053C2F0, 169 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a type-specific behaviour flag for an active linked actor, or a fallback task's check when no actor is linked.
// ============================================================================
// bin: pc
// va: 0x0053C2F0
// what: Returns a type-specific behaviour flag for an active linked actor, or a fallback task's check when no actor is linked.
// tool: gpt-6.1-sol
// how: read

struct Object {bool sub_005137E0();bool sub_0054BDE0();int sub_005724F0();int sub_005755D0();};
extern "C" char DAT_007C89A0[];
extern "C" char DAT_007C91FC[];
extern "C" int __cdecl sub_00542360(int,int);
extern "C" int __cdecl sub_00542540(int,int);
extern "C" int __cdecl sub_00542740(int,int);
extern "C" int __cdecl sub_007027CC(int,int,int,int,int);
bool __stdcall sub_0053C2F0(int a1,int a2) {
bool res=false;Object*o=(Object*)a2;
int r=o->sub_005755D0();
if(r!=0) {
if(*(int*)(a2+744)==3) {
switch(*(int*)(r+200)) {
case 1:res=*(bool*)(sub_00542360(a2,1)+125);break;
case 2:res=((Object*)sub_00542540(a2,1))->sub_0054BDE0();break;
case 3:res=*(bool*)(sub_00542740(a2,1)+95);break;
default:break;
}
}
}else {
int p=o->sub_005724F0();
int q=sub_007027CC(p,0,(int)DAT_007C89A0,(int)DAT_007C91FC,0);
if(q!=0)res=((Object*)p)->sub_005137E0();
}
return res;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_FollowPath::vfunc_05 (0x0053C3A0, 77 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0053C3A0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0053C3A0 (PC 0x0053C3A0, 77 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00514420(int, int, int, bool, bool, bool, bool);
};

extern "C" char DAT_007C89A0[];
extern "C" char DAT_007C91FC[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class Class_0053C3A0
{
public:
    bool sub_0053C3A0(int a1, int a2, int a3);
    char m_pad00[0x8];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
    bool m_Field14; // +0x14
    bool m_Field15; // +0x15
    bool m_Field16; // +0x16
    bool m_Field17; // +0x17
};

bool Class_0053C3A0::sub_0053C3A0(int a1, int a2, int a3)
{
    if (sub_007027CC(a3, 0, (int)DAT_007C89A0, (int)DAT_007C91FC, 0)) {
        ((Object*)a3)->sub_00514420(m_Field08, m_Field0C, m_Field10, m_Field14, m_Field15, m_Field16, m_Field17);
    }
    return true;
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_FollowPath::vfunc_03 (0x0053C3F0, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommands::Cmd_FollowPath::vfunc_03 (0x0012E8B0), which was matched first;
// its addresses and names were swapped for this function's.
// AICommands::Cmd_FollowPath::vfunc_03 (0x0053C3F0, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00574010();
};

namespace AICommands {

class Cmd_FollowPath
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1, int a2);
    char m_pad04[0x15];
    bool m_Field19; // +0x19
};

void Cmd_FollowPath::vfunc_03(int a1, int a2)
{
    *(bool*)(((Object*)a2)->sub_00574010() + 1355) = m_Field19;
}

}

