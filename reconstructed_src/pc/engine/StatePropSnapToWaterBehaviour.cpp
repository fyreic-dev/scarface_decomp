// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StatePropSnapToWaterBehaviour.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropSnapToWaterBehaviour::vfunc_00 (0x0060CC30, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// StatePropSnapToWaterBehaviour::vfunc_00 (0x0060CC30, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0060CC50(void);
extern "C" void __cdecl sub_0043CE70(int);

class StatePropSnapToWaterBehaviour
{
public:
    virtual StatePropSnapToWaterBehaviour* vfunc_00(int a1);
};

StatePropSnapToWaterBehaviour* StatePropSnapToWaterBehaviour::vfunc_00(int a1)
{
    sub_0060CC50();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] StatePropSnapToWaterBehaviour::vfunc_04 (0x0060D160, 426 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries surface height and gradually adjusts the active model's height, otherwise activating it near the surface or applying a vertical vector.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060D160.cpp --va 0x0060D160 --bin pc --match sub_0060D160@Self
// bin: pc
// what: Queries surface height and gradually adjusts the active model's height, otherwise activating it near the surface or applying a vertical vector.
// va: 0x0060D160
// tool: gpt-6-astra
// how: read

struct V3 {float x,y,z;}; struct Matrix {float v[16];};
struct Actor { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual bool v22(); char pad[0xbc]; unsigned id; void sub_0060A960(V3 const*,int); };
struct Model {char pad[0x54];Matrix matrix; Actor* sub_004AD0C0(); unsigned* sub_004ACDE0(); void sub_004AE1B0(int); void sub_004ADF20(Matrix const*);};
struct World { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(float,float,float*,V3*); };
struct Info { char pad[12]; int type;char more[0x58]; volatile float*value;};
extern "C" Info* sub_00443A00(unsigned);
extern "C" float DAT_0072F994,DAT_007644EC,DAT_0072F5A4,DAT_007DDBA8;
extern "C" int DAT_0082CCBC;
__forceinline float absf(float x){union {float f;unsigned u;} a;a.f=x;a.u&=0x7fffffff;return a.f;}
struct Self {int x;Model*model;float*speed;bool active;World*sub_0060AA90();void sub_0060D160(int);};
void Self::sub_0060D160(int) {
 struct Locals {float height;V3 impulse,normal;Matrix matrix;} l;
 if(!model || !speed) return;
 World*w=sub_0060AA90();if(!w)return;
 typedef void (World::*Fn)(float,float,float*,V3*);Fn*vt=*(Fn**)w;
 l.matrix=model->matrix;
 (w->*vt[64])(l.matrix.v[12],l.matrix.v[14],&l.height,&l.normal);
 if(!active) {
  Actor*a=model->sub_004AD0C0();
  if(l.matrix.v[13]<DAT_0072F994 || absf(l.matrix.v[13]-l.height)<DAT_007644EC){
   active=true;model->sub_004AE1B0(0);
  } else if(a && a->v22() && sub_00443A00(a->id)->type==DAT_0082CCBC && model->sub_004ACDE0() && (*model->sub_004ACDE0()&1)){
   l.impulse.y=*sub_00443A00(a->id)->value*DAT_0072F5A4;l.impulse.x=0;l.impulse.z=0;a->sub_0060A960(&l.impulse,0);
  }
 }
 if(active){
  l.height+=*speed;
  if(absf(l.height-l.matrix.v[13])>DAT_007DDBA8){
   if(l.height>l.matrix.v[13]) l.matrix.v[13]+=DAT_007DDBA8;
   else l.matrix.v[13]-=DAT_007DDBA8;
  }else l.matrix.v[13]=l.height;
  model->sub_004ADF20(&l.matrix);
 }
}

