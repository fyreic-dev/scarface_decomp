// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StateManager.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StateManager::vfunc_00 (0x004F6510, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// StateManager::vfunc_00 (0x004F6510, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F62F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class StateManager
{
public:
    virtual StateManager* vfunc_00(int a1);
};

StateManager* StateManager::vfunc_00(int a1)
{
    sub_004F62F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] StateManager::vfunc_02 (0x004F6680, 216 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Uses input flags and current state to issue mode requests to a shared manager.
// ============================================================================
// bin: pc
// va: 0x004F6680
// what: Uses input flags and current state to issue mode requests to a shared manager.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_004F6680.cpp --va 0x004F6680 --bin pc --match sub_004F6680@CObj --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
class CSys {
public:
    bool sub_004E87C0();
};

class CGame {
public:
    char pad[0x2e8];
    int f2e8;
};

class CMgr {
public:
    int w[64];
    void sub_004F6320();
    void Add(int value) {
       int* pos=&w[15];
       ++*pos;
       int index=*pos;
       if(index<10) {
           w[5+index]=value;
           w[4]=value;
           sub_004F6320();
       }
    }
    void sub_004F6450(int x);
};

class CObj {
public:
    int sub_004F63E0(int x);
    void sub_004F6680(int a, int b, int c);
    char pad[4];
    unsigned char f04;
    char pad2[3];
    int f08;
    int f0c;
    int f10;
};

extern "C" CSys* DAT_00822af8;
extern "C" CMgr* DAT_008234e4;
extern "C" CGame* DAT_00825a78;

void CObj::sub_004F6680(int arg0, int arg1, int arg2) {
    unsigned char flags = (unsigned char)arg1;
    int value;
    if (flags & 0x4d) {
        if (f0c == 0) goto BLOCK;
        value = 0;
    } else if (flags & 0x10) {
        if (f0c == 1) goto BLOCK;
        value = 1;
    } else {
        if (flags & 0x20) {
            value = 2;
        } else {
            if (!(flags & 0x80)) goto BLOCK;
            value = 3;
        }
        if (f0c == value) goto BLOCK;
    }
    if (f10 != 4 || f08 != value) {
        sub_004F63E0(value);
    }
BLOCK:
    if (DAT_00822af8->sub_004E87C0()) {
        if (f04 == 0) {
            f04 = 1;
            DAT_008234e4->Add(8);
        }
    } else {
        if (f04 != 0 && f0c != 1) {
            f04 = 0;
            DAT_008234e4->sub_004F6450(8);
        }
    }
    if (f10 == 10 && DAT_00825a78 && DAT_00825a78->f2e8 == 0) {
        DAT_008234e4->sub_004F6450(10);
    }
}

