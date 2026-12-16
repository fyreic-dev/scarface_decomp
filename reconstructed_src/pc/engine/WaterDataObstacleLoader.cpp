// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WaterDataObstacleLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WaterDataObstacleLoader::vfunc_06 (0x0055CCC0, 393 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads a name, position and radius, and creates a named node only if its horizontal circle clears all existing nodes by the required margin.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0055CCC0.cpp --va 0x0055CCC0 --bin pc --match sub_0055CCC0
// bin: pc
// what: Reads a name, position and radius, and creates a named node only if its horizontal circle clears all existing nodes by the required margin.
// va: 0x0055CCC0
// tool: floor-recovery
// how: read

struct Stream{void sub_006EB050(void*,int,int,int);};
struct Vec2{float x,y;};
struct Vec3{float x,y,z;};
struct File{char pad[0x284];Stream*stream;
 unsigned char byte(){unsigned char b;stream->sub_006EB050(&b,1,1,1);return b;}
 void string(char*b){unsigned n=byte();stream->sub_006EB050(b,n,1,1);b[n]=0;}
 float scalar(){float f;stream->sub_006EB050(&f,1,4,1);return f;}
};
extern "C" void* OperatorNew_Lib(unsigned);
void operator delete(void*);
struct Class_0055DA90 {
 virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6(const char*);
 char pad[8];Vec2 pos;float radius;
 float getRadius()const{return radius;}
 float sum(float r)const{return (double)getRadius()+r;}
 Class_0055DA90(const Vec2&,int) throw(...);
 static void* operator new(unsigned n){return OperatorNew_Lib(n);}
 static void operator delete(void*p){::operator delete(p);}
};
typedef Class_0055DA90 Node;
struct Class_0055C310{
 Node**begin,**end,**cap;char pad[36];
 void sub_0055C1A0() throw(...);
 Class_0055C310(){sub_0055C1A0();}~Class_0055C310();
};
extern "C" Class_0055C310*sub_0055C440();

extern "C" float DAT_007644E4;
void __stdcall sub_0055CCC0(Node**out,int ignored,File*file,int unused){
 char name[256];file->string(name);
 Vec3 v;file->stream->sub_006EB050(&v,3,4,1);
 float radius;file->stream->sub_006EB050(&radius,1,4,1);
 Vec2 pos={v.x,v.z};
 Node**it=sub_0055C440()->begin;
 for(;;){
  static Class_0055C310 DAT_00825104;
  if(it==DAT_00825104.end)break;
  Node*n=*it;
  double r=(double)n->sum(radius)+DAT_007644E4;
  float y=n->pos.y-pos.y;
  float x=n->pos.x-pos.x;
  if(x*x+y*y<r*r)return;
  ++it;
 }
 Node*n=new Node(pos,*(int*)&radius);
 n->f6(name);
 *out=n;
}

