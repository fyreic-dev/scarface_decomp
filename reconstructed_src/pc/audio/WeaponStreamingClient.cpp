// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/WeaponStreamingClient.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WeaponStreamingClient::vfunc_04 (0x004E7CC0, 155 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Chooses one of two keys from the supplied type and submits it with this object's identifier and a fixed value.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004E7CC0.cpp --va 0x004E7CC0 --bin pc --match sub_004E7CC0@Self
// bin: pc
// what: Chooses one of two keys from the supplied type and submits it with this object's identifier and a fixed value.
// va: 0x004E7CC0
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_0073CC24[],DAT_0073CC1C[];
struct Class_00668370{
 unsigned value;
 void sub_00668440(const char*);void sub_006683C0(const char*);void sub_00668370(const Class_00668370*);
 Class_00668370(const char*p){sub_00668440(p);}
 Class_00668370(const Class_00668370&p);
 ~Class_00668370();
};
struct Manager{bool sub_004BAB90(unsigned,Class_00668370,unsigned);};
extern "C" Manager* __cdecl sub_004B9900();
struct Self{bool sub_004E7CC0(int*);unsigned sub_00673C00();};
bool Self::sub_004E7CC0(int*p){
 int type=*p;
 Class_00668370 key(DAT_0073CC24);
 if(type==1)key.sub_006683C0(DAT_0073CC1C);
 sub_004B9900()->sub_004BAB90(sub_00673C00(),key,50);
 return true;
}

// ============================================================================
// [VERIFIED] WeaponStreamingClient::vfunc_03 (0x004E7D60, 26 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as WeaponStreamingClient::vfunc_02 (Proto 0x000DB8F0), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponStreamingClient::vfunc_03 (Proto 0x004E7D60, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004B9BF0();
};

extern "C" int __stdcall sub_00673C00(int);
extern "C" int __stdcall sub_004B9900(int);

class WeaponStreamingClient
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
};

void WeaponStreamingClient::vfunc_03(int a1)
{
    ((Object*)sub_004B9900(sub_00673C00(a1)))->sub_004B9BF0();
}

// ============================================================================
// [VERIFIED] WeaponStreamingClient::vfunc_02 (0x004E7D80, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as WeaponStreamingClient::vfunc_02 (0x000EED60), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponStreamingClient::vfunc_02 (0x004E7D80, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040A4A0(void);
extern "C" void __cdecl sub_0058B580(void);

class WeaponStreamingClient
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual bool vfunc_02();
};

bool WeaponStreamingClient::vfunc_02()
{
    sub_0040A4A0();
    sub_0058B580();
    return true;
}

// ============================================================================
// [VERIFIED] WeaponStreamingClient::vfunc_00 (0x004E8350, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponStreamingClient::vfunc_00 (0x004E8350, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004E82B0(void);
extern "C" void __cdecl sub_0043CE70(int);

class WeaponStreamingClient
{
public:
    virtual WeaponStreamingClient* vfunc_00(int a1);
};

WeaponStreamingClient* WeaponStreamingClient::vfunc_00(int a1)
{
    sub_004E82B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

