// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleDamageProperties.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleDamageProperties::vfunc_00 (0x0062D2A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleDamageProperties::vfunc_00 (0x0062D2A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DCF0[];

class VehicleDamageProperties
{
public:
    virtual void* vfunc_00();
};

void* VehicleDamageProperties::vfunc_00()
{
    return DAT_0082DCF0;
}

// ============================================================================
// [VERIFIED] VehicleDamageProperties::vfunc_01 (0x0062D940, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleDamageProperties::vfunc_01 (0x0062D940, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062D240(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleDamageProperties
{
public:
    virtual void vfunc_00();
    virtual VehicleDamageProperties* vfunc_01(int a1);
};

VehicleDamageProperties* VehicleDamageProperties::vfunc_01(int a1)
{
    sub_0062D240();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleDamageProperties::vfunc_04 (0x0062EB10, 637 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resolves three named object handles and initializes a set of keyed values from the stored strings and linked object fields.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0062EB10.cpp --va 0x0062EB10 --bin pc --match sub_0062EB10@Target
// bin: pc
// what: Resolves three named object handles and initializes a set of keyed values from the stored strings and linked object fields.
// va: 0x0062EB10
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007D9C00[],DAT_007B8C70[],DAT_007E9348[];
extern "C" char*sub_00443A00(unsigned);
extern "C" void*sub_00444540(const char*,int);
extern "C" void*sub_007027CC(void*,int,void*,void*,int);
struct Token {int value;void sub_005E1BB0();};
struct Handle {unsigned value;void sub_004BF5B0(void*);
__forceinline void*Load(const char*name,void*type){sub_004BF5B0(0);if(name&&*name){void*p=sub_00444540(name,0);sub_004BF5B0(sub_007027CC(p,0,DAT_007B8C70,type,0));return sub_00443A00(value);}return 0;}
};
extern "C" void sub_0062DDE0(const char*,int*,Token*,const char*);
extern "C" void sub_0062DE60(const char*,int*,Token*,const char*);
extern "C" void sub_0062DEE0(const char*,int*,Token*,const char*);
extern "C" void sub_0061C1F0(const char*,int*,Token*,const char*);
extern "C" void sub_0062DF60(const char*,int*,Token*,const char*);
extern "C" void sub_0062DD60(const char*,int*,Token*,const char*);
extern "C" void sub_0062DFE0(const char*,int*,Token*,const char*);
extern "C" void sub_0062E060(const char*,int*,Token*,const char*);
extern "C" void sub_0062E0E0(const char*,int*,Token*,const char*);
extern "C" void sub_0062E160(const char*,int*,Token*,const char*);
extern "C" void sub_0062E1E0(const char*,int*,Token*,const char*);
extern "C" char DAT_00762D44[];
extern "C" char DAT_00762D1C[];
extern "C" char DAT_00762CF4[];
extern "C" char DAT_00762CD0[];
extern "C" char DAT_00762CA8[];
extern "C" char DAT_00762C8C[];
extern "C" char DAT_00762C6C[];
extern "C" char DAT_00762C50[];
extern "C" char DAT_00762C34[];
extern "C" char DAT_00762C0C[];
extern "C" char DAT_00762BF0[];
extern "C" char DAT_00762BD4[];
struct Target{char pad[0x20];Token vals[14];Handle h58;int p5c;Handle h60,h64;const char*strings[15];int keys[12];void sub_004444D0(int);void sub_0062EB10(int);};
void Target::sub_0062EB10(int arg){sub_004444D0(arg);h60.Load(strings[0],DAT_007D9C00);h64.Load(strings[1],DAT_007D9C00);sub_0062DDE0(strings[2],&keys[0],&vals[0],DAT_00762D44);sub_0062DE60(strings[3],&keys[1],&vals[1],DAT_00762D1C);sub_0062DEE0(strings[4],&keys[2],&vals[2],DAT_00762CF4);h58.Load(strings[5],DAT_007E9348);if(sub_00443A00(h58.value)){vals[3].value=(int)(sub_00443A00(h58.value)+0x20);vals[4].value=(int)(sub_00443A00(h58.value)+0x58);}sub_0061C1F0(strings[6],&keys[3],&vals[5],DAT_00762CD0);sub_0061C1F0(strings[7],&keys[4],&vals[6],DAT_00762CA8);sub_0062DF60(strings[8],&keys[5],&vals[7],DAT_00762C8C);sub_0062DD60(strings[9],&keys[6],&vals[8],DAT_00762C6C);sub_0062DFE0(strings[10],&keys[7],&vals[9],DAT_00762C50);sub_0062E060(strings[11],&keys[8],&vals[10],DAT_00762C34);sub_0062E0E0(strings[12],&keys[9],&vals[11],DAT_00762C0C);sub_0062E160(strings[13],&keys[10],&vals[12],DAT_00762BF0);sub_0062E1E0(strings[14],&keys[11],&vals[13],DAT_00762BD4);vals[0].sub_005E1BB0();}

