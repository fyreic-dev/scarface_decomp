// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/PointCamera.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::PointCamera::vfunc_03 (0x0068B8B0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LOSManager::LOSManagerFlowClient::vfunc_00 (0x000179C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PointCamera::vfunc_03 (0x0068B8B0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0076A684[];
extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_0069E240(void);

namespace pure3d {

class PointCamera
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual PointCamera* vfunc_03(int a1);
};

PointCamera* PointCamera::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076A684;
    sub_0069E240();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::PointCamera::vfunc_30 (0x0068BA30, 415 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Rebuilds view and inverse matrices from position, target, up vector, and roll, choosing a fallback up axis and incrementing a version.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068BA30.cpp --va 0x0068BA30 --bin pc --match sub_0068BA30@Self
// bin: pc
// what: Rebuilds view and inverse matrices from position, target, up vector, and roll, choosing a fallback up axis and incrementing a version.
// va: 0x0068BA30
// tool: gpt-6.1-sol
// how: read

struct Vec3{float x,y,z;Vec3(){}Vec3(float a,float b,float c):x(a),y(b),z(c){}
Vec3&operator=(const Vec3&v){x=v.x;y=v.y;z=v.z;return*this;}void sub_00660640();
 float dot(const Vec3&b)const{return z*b.z+y*b.y+x*b.x;}};
namespace math {struct Matrix{
 float m[16];
 void sub_006608C0();
 void sub_00660D10(const Vec3&,const Vec3&);
 void sub_00660A30(float);
 void sub_006614D0(const Matrix*,const Matrix*);
 void sub_00660F70();
};}
extern "C" const float DAT_00763FFC,DAT_0076A668,DAT_0072F994;
struct Self{
 char p0[0x4c];math::Matrix inv,world;unsigned char dirty;
 char pcd[0xd8-0xcd];int version;Vec3 pos,target,up;float roll;
 void sub_0068BA30();
};
void Self::sub_0068BA30(){
 if(!dirty){
  math::Matrix a;a.sub_006608C0();
  Vec3 v;
  v.x=target.x-pos.x;v.y=target.y-pos.y;v.z=target.z-pos.z;
  v.sub_00660640();
  union{float f;unsigned i;} u;
  u.f=v.dot(up);
  u.i&=0x7fffffff;
  u.f-=DAT_00763FFC;
  u.i&=0x7fffffff;
  if(u.f<=DAT_0076A668){
   if(v.y==DAT_0072F994 && v.z==DAT_0072F994){
    a.sub_00660D10(v,Vec3(DAT_0072F994,1,DAT_0072F994));
   }else{
    a.sub_00660D10(v,Vec3(1,DAT_0072F994,DAT_0072F994));
   }
  }else a.sub_00660D10(v,up);
  math::Matrix b;b.sub_006608C0();
  b.sub_00660A30(roll);
  world.sub_006614D0(&b,&a);
  *(Vec3*)&world.m[12]=pos;
  inv=world;
  inv.sub_00660F70();
  ++version;
 }
 dirty=1;
}

