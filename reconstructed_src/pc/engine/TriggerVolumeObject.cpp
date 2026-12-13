// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TriggerVolumeObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TriggerVolumeObject::vfunc_00 (0x00631C20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// TriggerVolumeObject::vfunc_00 (0x00631C20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082E1D4[];

class TriggerVolumeObject
{
public:
    virtual void* vfunc_00();
};

void* TriggerVolumeObject::vfunc_00()
{
    return DAT_0082E1D4;
}

// ============================================================================
// [VERIFIED] TriggerVolumeObject::vfunc_01 (0x00631CF0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TriggerVolumeObject::vfunc_01 (0x00631CF0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00631BB0(void);
extern "C" void __cdecl sub_0043CE70(int);

class TriggerVolumeObject
{
public:
    virtual void vfunc_00();
    virtual TriggerVolumeObject* vfunc_01(int a1);
};

TriggerVolumeObject* TriggerVolumeObject::vfunc_01(int a1)
{
    sub_00631BB0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TriggerVolumeObject::vfunc_04 (0x00631D40, 212 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Validates the mode and replaces the current loader, binding the new one to its owner.
// ============================================================================
// bin: pc
// va: 0x00631D40
// what: Validates the mode and replaces the current loader, binding the new one to its owner.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00631D40.cpp --va 0x00631D40 --bin pc --match sub_00631D40@Manager
struct Vec { float x,y,z; Vec(float a,float b,float c):x(a),y(b),z(c){} };
struct Matrix {float data[9];};
struct Data {
 Vec pos;Matrix matrix;Vec size;
 Data(const Vec&p,const Matrix&m,const Vec&s):pos(p),matrix(m),size(s){}
};
struct Loader {
 char pad[0x70];void* owner;
 void sub_004BEB30(void*);
};
extern "C" void sub_004BDAF0(Loader*);
extern "C" Loader* sub_004BD9F0(Data*,int);
extern "C" float DAT_007644EC;
extern "C" Matrix DAT_007F1F48;
struct Manager {
 char pad0[0x54];int f54;char pad58[12];Vec pos;int f70;Loader* loader;
 float x,y,z;char pad84[16];int mode;
 void sub_004444D0(int);
 void sub_00631D40(int);
};
void Manager::sub_00631D40(int a) {
 sub_004444D0(a);
 int mode2=0;if(mode>=0 && mode<4)mode2=mode;
 if(loader){sub_004BDAF0(loader);loader=0;}
 Data data(pos,DAT_007F1F48,Vec(x*0.5f,y*0.5f,z*0.5f));
 Loader* made=sub_004BD9F0(&data,mode2);
 loader=made;
 if(made){made->owner=this;loader->sub_004BEB30(&f54);}
}

