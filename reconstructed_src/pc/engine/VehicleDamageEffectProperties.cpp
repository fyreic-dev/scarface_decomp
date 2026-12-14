// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleDamageEffectProperties.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleDamageEffectProperties::vfunc_00 (0x0062D3B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleDamageEffectProperties::vfunc_00 (0x0062D3B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DD48[];

class VehicleDamageEffectProperties
{
public:
    virtual void* vfunc_00();
};

void* VehicleDamageEffectProperties::vfunc_00()
{
    return DAT_0082DD48;
}

// ============================================================================
// [VERIFIED] VehicleDamageEffectProperties::vfunc_01 (0x0062D980, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleDamageEffectProperties::vfunc_01 (0x0062D980, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062D350(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleDamageEffectProperties
{
public:
    virtual void vfunc_00();
    virtual VehicleDamageEffectProperties* vfunc_01(int a1);
};

VehicleDamageEffectProperties* VehicleDamageEffectProperties::vfunc_01(int a1)
{
    sub_0062D350();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleDamageEffectProperties::vfunc_04 (0x0062EE20, 227 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Refreshes a ratio, resolves five configured references and a named handle, and runs a final embedded update.
// ============================================================================
// bin: pc
// va: 0x0062EE20
// what: Refreshes a ratio, resolves five configured references and a named handle, and runs a final embedded update.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00762ddc[],DAT_00762dbc[],DAT_00762d9c[],DAT_00762d84[],DAT_00762d64[],DAT_007d3ac8[],DAT_007b8c70[];
extern "C" void __cdecl sub_0062E260(int,void*,void*,const char*);
extern "C" void __cdecl sub_0062E2E0(int,void*,void*,const char*);
extern "C" void* __cdecl sub_00444540(const char*,int);
extern "C" void* __cdecl sub_007027CC(void*,int,void*,void*,int);
extern "C" void* __cdecl sub_00443A00(int);
struct Part { void sub_004CDAF0(); void sub_005E1BB0(); };
struct Handle { int value; void sub_004BF5B0(void*); };
struct Obj {
 char pad[32];
 int f20,f24,f28,f2c,f30,f34,f38,f3c,f40,f44,f48,f4c,f50,f54,f58,f5c,f60,f64;
 const char* f68; Handle f6c;int f70,f74,f78,f7c;
 void sub_004444D0(int);
 void sub_0062EE20(int);
};
void Obj::sub_0062EE20(int arg) {
 sub_004444D0(arg);
 ((Part*)&f58)->sub_004CDAF0();
 sub_0062E260(f40,&f44,&f24,DAT_00762ddc);
 sub_0062E260(f48,&f4c,&f2c,DAT_00762dbc);
 sub_0062E260(f50,&f54,&f30,DAT_00762d9c);
 const char* name=f68;
 Handle* h=&f6c;
 h->sub_004BF5B0(0);
 if(name && *name) {
  void* p=sub_00444540(name,0);
  h->sub_004BF5B0(sub_007027CC(p,0,DAT_007b8c70,DAT_007d3ac8,0));
  sub_00443A00(h->value);
 }
 sub_0062E260(f70,&f74,&f38,DAT_00762d84);
 sub_0062E2E0(f78,&f7c,&f3c,DAT_00762d64);
 ((Part*)&f20)->sub_005E1BB0();
}

