// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ShaftAndDiscMarker.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ShaftAndDiscMarker::vfunc_04 (0x005E7530, 316 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Casts downward from the current position, adjusts its height to the hit or zero, and updates linked and local transforms.
// ============================================================================
// bin: pc
// va: 0x005E7530
// what: Casts downward from the current position, adjusts its height to the hit or zero, and updates linked and local transforms.
// tool: gpt-6.1-sol
// how: read

extern "C" void* __cdecl memset(void*,int,unsigned);
struct Vec3 {float x,y,z;};
namespace math {struct Matrix {float m[16];void sub_006608C0();void sub_00660C90(Vec3*);};}
struct Hit {int a,b;Vec3 point;char rest[28];};
struct V {
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29(Vec3*);
virtual void v30();virtual void v31();virtual void v32(math::Matrix*);
};
struct Obj:V {char pad[0xa8];void*f_ac;int f_b0,f_b4,f_b8,f_bc,f_c0;char pad1[0x14];int f_d8;unsigned char f_dc;
void sub_005E7300(int);void sub_005E7100(Vec3*);void sub_005E7530(int);
};
extern "C" V*sub_00443A00(void*);
extern "C" bool sub_004258B0(Vec3*,Vec3*,float,int,unsigned,Hit*,int);
extern "C" float DAT_007D9A18,DAT_007D9A14,DAT_0072F994;
struct Frame {Vec3 v,start,dir;Hit hit;math::Matrix mat;};
void Obj::sub_005E7530(int a) {
 Frame f;
 sub_005E7300(a);
 sub_005E7100(&f.v);
 f.mat.sub_006608C0();
 int zero=0;
 f.start.x=f.v.x;f.start.y=DAT_007D9A18+f.v.y;f.start.z=f.v.z;
 f.dir.x=0.f;f.dir.y=-1.f;f.dir.z=0.f;
 if(sub_004258B0(&f.start,&f.dir,DAT_007D9A14+DAT_007D9A18,zero,0x80000000,&f.hit,1)) {
  if(f.hit.point.y<DAT_0072F994)*(int*)&f.v.y=zero;
  else f.v.y=f.hit.point.y;
  f_dc=1;
 }else f_dc=(unsigned char)zero;
 f.mat.sub_00660C90(&f.v);
 if(sub_00443A00(f_ac))sub_00443A00(f_ac)->v32(&f.mat);
 v29(&f.v);
 if(f_d8==zero){f_c0=zero;f_bc=zero;f_b8=zero;}
}

// ============================================================================
// [VERIFIED] ShaftAndDiscMarker::vfunc_09 (0x005E7670, 370 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Chooses linked display values and visibility from distance thresholds, releases itself on an expired required handle, and updates position.
// ============================================================================
// bin: pc
// va: 0x005E7670
// what: Chooses linked display values and visibility from distance thresholds, releases itself on an expired required handle, and updates position.
// tool: gpt-6.1-sol
// how: read

struct Widget{
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();
 virtual void v17(bool);
 bool sub_0060A6C0(int);void sub_0060A780(int);
};
extern "C" Widget* sub_00443A00(int);
extern "C" float DAT_007D9A20,DAT_007D9A1C;
extern "C" int DAT_0082ACE4,DAT_0082ACE0,DAT_0082ACEC,DAT_0082ACE8;
struct Manager{char pad[0x270];int flag;};
extern "C" Manager* DAT_0080ECF4;
struct Self{
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4(int);
 char pad4[0xa8];int ac,b0,b4;char padb8[0x20];int d8;bool dc,dd;
 void sub_00444DE0();float sub_005E7170();void sub_005E7420(int);void sub_005E7670(int);
};
void Self::sub_005E7670(int arg){
 if(b0 && !sub_00443A00(b4)){sub_00444DE0();return;}
 if(!dc)v4(0);
 float f=sub_005E7170();
 int a=0,b=0;bool active=true;
 if(f>=DAT_007D9A20 && !dd){b=DAT_0082ACE4;a=DAT_0082ACE0;}
 else if(f>=DAT_007D9A1C){b=DAT_0082ACEC;a=DAT_0082ACE8;}
 else if(!d8)active=false;
 if(sub_00443A00(ac) && a && b){
  if(DAT_0080ECF4->flag)sub_00443A00(ac)->v17(false);
  else{
   sub_00443A00(ac)->v17(active);
   if(!sub_00443A00(ac)->sub_0060A6C0(a) && !sub_00443A00(ac)->sub_0060A6C0(b))
     sub_00443A00(ac)->sub_0060A780(b);
  }
 }
 if(!d8)sub_005E7420(arg);
}

// ============================================================================
// [VERIFIED] ShaftAndDiscMarker::vfunc_00 (0x005E7BC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ShaftAndDiscMarker::vfunc_00 (0x005E7BC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AD4C[];

class ShaftAndDiscMarker
{
public:
    virtual void* vfunc_00();
};

void* ShaftAndDiscMarker::vfunc_00()
{
    return DAT_0082AD4C;
}

// ============================================================================
// [VERIFIED] ShaftAndDiscMarker::vfunc_01 (0x005E7BD0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ShaftAndDiscMarker::vfunc_01 (0x005E7BD0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E7BF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class ShaftAndDiscMarker
{
public:
    virtual void vfunc_00();
    virtual ShaftAndDiscMarker* vfunc_01(int a1);
};

ShaftAndDiscMarker* ShaftAndDiscMarker::vfunc_01(int a1)
{
    sub_005E7BF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

