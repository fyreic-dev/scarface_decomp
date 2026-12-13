// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GameLoadingManager.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameLoadingManager::vfunc_02 (0x004EF340, 208 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a state machine and switches the game to state 64 when the readiness checks pass.
// ============================================================================
// bin: pc
// va: 0x004EF340
// what: Advances a state machine and switches the game to state 64 when the readiness checks pass.
// how: read
// tool: gpt-6.1-sol
extern "C" void sub_005EEB40();
extern "C" bool sub_0047F9C0(int),sub_004B4BE0(int,int),sub_005EE6D0();
extern "C" void sub_005720B0(),sub_0056F830(void*);
struct Manager {void sub_00436610(int);};
extern "C" int DAT_0073BD14;
extern "C" void* DAT_00825A78;
extern "C" Manager*DAT_0080AC04;
extern "C" char DAT_0073D020[],DAT_0073D030[];
extern "C" const char*DAT_007C7B84[];
namespace Con {const char*evaluate(const char*,int,int,int,int);}
struct Root {int pad,state;void sub_004EF340(int,int,int);};
void Root::sub_004EF340(int,int,int) {
 sub_005EEB40();
 if(state<13){
 if(sub_0047F9C0(255)&&sub_004B4BE0(15,DAT_0073BD14)){
 char*p=DAT_0073D020;
 do{if(*(int*)(p-4)==state)(*(void(__cdecl**)())p)();p+=8;}while((int)p<(int)DAT_0073D030);
 Con::evaluate(DAT_007C7B84[state],0,0,0,-1);++state;
 }
 }else {
 if(sub_0047F9C0(255)&&sub_004B4BE0(15,DAT_0073BD14)&&sub_005EE6D0()){
 sub_005720B0();sub_0056F830(DAT_00825A78);DAT_0080AC04->sub_00436610(64);state=0;
 }
 }
}

// ============================================================================
// [VERIFIED] GameLoadingManager::vfunc_00 (0x004EF700, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GameLoadingManager::vfunc_00 (0x004EF700, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004EF320(void);
extern "C" void __cdecl sub_0043CE70(int);

class GameLoadingManager
{
public:
    virtual GameLoadingManager* vfunc_00(int a1);
};

GameLoadingManager* GameLoadingManager::vfunc_00(int a1)
{
    sub_004EF320();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GameLoadingManager::vfunc_01 (0x004EF720, 89 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004EF720.cpp --va 0x004EF720 --bin pc --match 'vfunc_01@GameLoadingManager@@|vfunc_01@GameLoadingManager@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004EF720
// unit: same source as xb 0x0022B370 (GameLoadingManager::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GameLoadingManager::vfunc_01 (0x0022B370, 91 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007C7B7C;
extern "C" bool DAT_00822C02;
extern "C" void __cdecl sub_00464E00(int, int);
extern "C" void __cdecl sub_005EF240(void);
extern "C" void __cdecl sub_004EF410(void);

class GameLoadingManager
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1, int a2);
    int m_Field04; // +0x04
};

int GameLoadingManager::vfunc_01(int a1, int a2)
{
    int r_eax;

    r_eax = m_Field04;
    if (!r_eax) {
        sub_00464E00(1, 1);
        sub_005EF240();
        m_Field04 += 1;
    }
    if (m_Field04 == 1) {
        sub_004EF410();
        m_Field04 += 1;
    }
    r_eax = 2;
    if (m_Field04 == 2) {
        if (DAT_00822C02) {
            if (DAT_007C7B7C == -1) goto L_57;
        }
        m_Field04 = 0;
        r_eax = 1;
    }
L_57:
    return r_eax;
}

// ============================================================================
// [VERIFIED] GameLoadingManager::vfunc_03 (0x004EF780, 67 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably runs a stop routine, then either finishes a pending action or evaluates a script command.
// ============================================================================
// bin: pc
// va: 0x004EF780
// what: Probably runs a stop routine, then either finishes a pending action or evaluates a script command.
// tool: claude-haiku
extern "C" char DAT_0073D208[];
extern "C" int DAT_00822B98;
extern "C" bool DAT_00822C02;
extern "C" void __cdecl sub_004F1DA0(void);
extern "C" void __cdecl sub_005E1BB0(void);

struct Obj {
    void sub_004EF5E0();
};

struct Con {
    static void __cdecl evaluate(int, int, int, int, int);
};

int __stdcall sub_004EF780(int a1, int a2)
{
    sub_005E1BB0();
    if (DAT_00822C02) {
        sub_004F1DA0();
        return 1;
    }
    ((Obj*)DAT_00822B98)->sub_004EF5E0();
    Con::evaluate((int)DAT_0073D208, 0, 0, 0, -1);
    return 1;
}

