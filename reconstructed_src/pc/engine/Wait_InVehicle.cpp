// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Wait_InVehicle.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_InVehicle::vfunc_01 (0x00547A70, 155 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks a supplied or resolved object's linked actor for presence, absence, or a matching type number.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00547A70.cpp --va 0x00547A70 --bin pc --match sub_00547A70@Class_00547A70
// bin: pc
// what: Checks a supplied or resolved object's linked actor for presence, absence, or a matching type number.
// va: 0x00547A70
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007B8CBC[];
extern "C" int __cdecl sub_00443A30(int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct Obj {
    int sub_005755D0();
};

class Class_00547A70 {
public:
    bool sub_00547A70(int a1, int a2);
    __forceinline bool eval(Obj* o) {
      if(m_Field0C==5)return o->sub_005755D0()!=0;
      if(m_Field0C==0)return o->sub_005755D0()==0;
      if(o->sub_005755D0()) { int x=o->sub_005755D0(); if(*(int*)(x+0xc8)==m_Field0C)return true; }
      return false;
    }
    char m_pad00[0xc];
    int m_Field0C;
    int m_Field10;
};

bool Class_00547A70::sub_00547A70(int a1, int a2) {
    bool result = false;
    int value = m_Field10;
    int ptr;
    if (value == -1) {
        ptr = a2;
    } else {
        int handle = sub_00443A30(value, 0);
        ptr = sub_007027CC(handle, 0, (int)DAT_007B8C70, (int)DAT_007B8CBC, 0);
    }
    if (ptr != 0) {
        result=eval((Obj*)ptr);
    }
    return result;
}

