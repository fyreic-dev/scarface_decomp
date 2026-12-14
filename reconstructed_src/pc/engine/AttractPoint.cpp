// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AttractPoint.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AttractPoint::vfunc_00 (0x005183E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AttractPoint::vfunc_00 (0x005183E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008240B4[];

class AttractPoint
{
public:
    virtual void* vfunc_00();
};

void* AttractPoint::vfunc_00()
{
    return DAT_008240B4;
}

// ============================================================================
// [VERIFIED] AttractPoint::vfunc_13 (0x00519590, 170 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets a flag, resolves a named configuration with fallback, registers the object, and computes a position offset by a scaled direction.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00519590.cpp --va 0x00519590 --bin pc --match sub_00519590@Self
// bin: pc
// what: Sets a flag, resolves a named configuration with fallback, registers the object, and computes a position offset by a scaled direction.
// va: 0x00519590
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00740FE4[];
struct Res{char pad[0x38];float f38;};
struct Self;
struct Mgr{Res* sub_00518D20(int);void sub_005188D0(Self*);};
extern "C" Mgr* GetInstance();
struct Vec{float x,y,z;Vec(){}Vec(float a,float b,float c):x(a),y(b),z(c){}Vec operator*(float k)const{return Vec(k*x,k*y,k*z);}Vec operator-(const Vec&b)const{return Vec(x-b.x,y-b.y,z-b.z);}Vec&operator=(const Vec&b){x=b.x;y=b.y;z=b.z;return*this;}};
struct Self{char pad0[0x1e];unsigned char b1e;char pad1[0x64-0x1f];Vec pos;int pad70;Vec out;int pad80;Res*p84;int sub_00673C00();Vec sub_00518430(int);void sub_00519590();};
void Self::sub_00519590(){
b1e|=2;p84=GetInstance()->sub_00518D20(sub_00673C00());
if(!p84)p84=GetInstance()->sub_00518D20((int)DAT_00740FE4);
GetInstance()->sub_005188D0(this);
float s=p84->f38;out=pos-sub_00518430(1)*s;
}

// ============================================================================
// [VERIFIED] AttractPoint::vfunc_01 (0x00519BF0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AttractPoint::vfunc_01 (0x00519BF0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00519500(void);
extern "C" void __cdecl sub_0043CE70(int);

class AttractPoint
{
public:
    virtual void vfunc_00();
    virtual AttractPoint* vfunc_01(int a1);
};

AttractPoint* AttractPoint::vfunc_01(int a1)
{
    sub_00519500();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

