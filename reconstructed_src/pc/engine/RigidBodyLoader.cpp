// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/RigidBodyLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ravenphysics::RigidBodyLoader::vfunc_06 (0x006C88C0, 1146 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads mass, position, and inertia data from chunks, builds the named physics asset, marks it ready, and clears both output values.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006C88C0.cpp --va 0x006C88C0 --bin pc --match sub_006C88C0
// bin: pc
// what: Loads mass, position, and inertia data from chunks, builds the named physics asset, marks it ready, and clears both output values.
// va: 0x006C88C0
// tool: gpt-6.1-sol
// how: read

struct Stream{void sub_006EB050(void*,unsigned,unsigned,int);};
struct Reader{char pad[0x284];Stream*s;bool sub_006EB110();void sub_006EB150();unsigned sub_006EB350();void sub_006EB300();};
struct Vec{float x,y,z;};
struct Sym{float a,b,c,d,e,f;void sub_006CCC90();};
struct Asset;
struct Builder{char data[0x11c];Builder*sub_006C7ED0(const Vec*,const Sym*,float,Asset*);};
struct Heap{void sub_006C50F0(const Builder*);};
struct Asset{char pad[0x2c];Heap*data;char p30[2];unsigned short ready;};
struct Key{const void*type;Key*set(const void*p){type=p;return this;}};
struct Factory{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual Asset*make(Key*,unsigned);};
extern "C"{unsigned sub_006683B0(const char*);void*OperatorNew(unsigned);extern char DAT_00732B84[];}
struct Work{
 char pad[3];unsigned char len;
 union{unsigned discarded;Key key;};
 float mass,latest,time;
 Sym inertia;
 float v[11];
 Vec pos;
 float params[5];
 char name[256],name2[256];
 Builder builder;
};
void __stdcall sub_006C88C0(unsigned*out1,unsigned*out2,Reader*r,Factory*factory){
 Work f;
 r->s->sub_006EB050(&f.len,1,1,1);
 unsigned n1=f.len;
 r->s->sub_006EB050(f.name,n1,1,1);f.name[n1]=0;
 r->s->sub_006EB050(&f.mass,1,4,1);
 r->s->sub_006EB050(&f.len,1,1,1);
 unsigned n2=f.len;
 r->s->sub_006EB050(f.name2,n2,1,1);f.name2[n2]=0;
 r->s->sub_006EB050(&f.mass,1,4,1);
 r->s->sub_006EB050(&f.mass,1,4,1);
 r->s->sub_006EB050(&f.discarded,1,4,1);
 f.latest=0;f.pos.x=0;f.pos.y=0;f.pos.z=0;
 while(r->sub_006EB110()){
  r->sub_006EB150();
  switch(r->sub_006EB350()){
  case 0x7011020:
   r->s->sub_006EB050(&f.params[0],1,4,1);
   r->s->sub_006EB050(&f.time,1,4,1);
   if(f.time>f.latest){
    f.latest=f.time;
    r->s->sub_006EB050(&f.params[3],1,4,1);
    r->s->sub_006EB050(&f.params[1],1,4,1);
    r->s->sub_006EB050(&f.params[2],1,4,1);
    r->s->sub_006EB050(&f.params[4],1,4,1);
    f.inertia.sub_006CCC90();
    while(r->sub_006EB110()){
     r->sub_006EB150();
     switch(r->sub_006EB350()){
     case 0x7011002:
      r->s->sub_006EB050(&f.pos,3,4,1);
      break;
     case 0x7011001:
      r->s->sub_006EB050(&f.v[1],1,4,1);f.inertia.a=f.v[1];
      r->s->sub_006EB050(&f.v[5],1,4,1);f.inertia.b=f.v[5];
      r->s->sub_006EB050(&f.v[7],1,4,1);f.inertia.c=f.v[7];
      r->s->sub_006EB050(&f.v[2],1,4,1);f.inertia.d=f.v[2];
      r->s->sub_006EB050(&f.v[9],1,4,1);f.inertia.e=f.v[9];
      r->s->sub_006EB050(&f.v[10],1,4,1);f.inertia.f=f.v[10];
      break;
     }
     r->sub_006EB300();
    }
   }
   break;
  case 0x7011002:
   r->s->sub_006EB050(&f.pos,3,4,1);
   break;
  case 0x7011001:
   r->s->sub_006EB050(&f.v[4],1,4,1);f.inertia.a=f.v[4];
   r->s->sub_006EB050(&f.v[8],1,4,1);f.inertia.b=f.v[8];
   r->s->sub_006EB050(&f.v[6],1,4,1);f.inertia.c=f.v[6];
   r->s->sub_006EB050(&f.v[0],1,4,1);f.inertia.d=f.v[0];
   r->s->sub_006EB050(&f.v[3],1,4,1);f.inertia.e=f.v[3];
   r->s->sub_006EB050(&f.discarded,1,4,1);f.inertia.f=*(float*)&f.discarded;
   break;
  }
  r->sub_006EB300();
 }
 unsigned hash=sub_006683B0(f.name);
 Asset*asset=factory->make(f.key.set(DAT_00732B84),hash);
 Heap*heap=(Heap*)OperatorNew(0x11c);
 heap->sub_006C50F0(f.builder.sub_006C7ED0(&f.pos,&f.inertia,f.mass,asset));
 asset->data=heap;asset->ready=1;
 *out1=0;*out2=0;
}

