// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/StatePropFightVolumeCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropFightVolumeCollisionBroker::vfunc_00 (0x0042A600, 584 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Applies or queues an actor-derived amount and scaled vector on a resolved entry, returning true only when lookup reports no entry.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0042A600.cpp --va 0x0042A600 --bin pc --match sub_0042A600
// bin: pc
// what: Applies or queues an actor-derived amount and scaled vector on a resolved entry, returning true only when lookup reports no entry.
// va: 0x0042A600
// tool: claude-opus
// how: read

struct Vec {float x,y,z;};
struct Value {int sub_0060D6D0();};
struct Actor {char p0[0x10];int token;char p1[0x54-0x14];Vec vector;Value* sub_00575CE0();};
struct State {char p0[0x14];Actor* actor;};
struct Request {State* sub_004979A0();void* sub_00673C00();char* sub_00426BA0();};
struct Sub {virtual void v0();virtual void v1();virtual void* v2();};
struct Queue {char p0[0xc];float qty;int token;bool flag;char pad[3];Vec vector;};
struct Result {char p0[0xa8];Sub sub;char p1[0xc0-0xac];int handle;char p2[4];int live;char p3[0x11c-0xcc];Queue*queue;void sub_0060A880(float,int);void sub_0060A960(const Vec*,int);};
struct Render {char p0[0xf8];unsigned flags;char p1[0x170-0xfc];unsigned state;};
extern "C" {
 Result* __cdecl sub_00609C40(void*,int,bool*,int);
 Render* __cdecl sub_00443A00(int);
 bool __cdecl sub_004A62C0(void*);
 void __cdecl sub_004A6460(void*,const char*);
 void __cdecl sub_004A4580(const char*,const char*);
 extern char DAT_0073312C[],DAT_00733128[],DAT_00732D94[];
 extern float DAT_0072F994,DAT_00733110,DAT_00733114,DAT_0074660C,DAT_0073310C;
}
template<class T> inline T Clamp(const T&v,const T&lo,const T&hi){if(v>=lo&&v<=hi)return v;return v>hi?hi:lo;}
bool __stdcall sub_0042A600(Request*request) {
 Actor*actor=request->sub_004979A0()->actor;
 bool ok=false;
 Result*r=sub_00609C40(request->sub_00673C00(),1,&ok,0x820);
 if(r) {
  bool active=false;
  void* item=r->sub.v2();
  if(item) {
   active=sub_004A62C0(item);
   if(active)sub_004A6460(item,DAT_0073312C);
  }
  int value=10,token;
  if(actor) {
   Value*v=actor->sub_00575CE0();
   if(v) {
    value=v->sub_0060D6D0();
    if(!active)sub_004A4580(DAT_00733128,request->sub_00426BA0());
   } else {
    if(!active)sub_004A4580(DAT_00732D94,request->sub_00426BA0());
   }
   token=actor->token;
  }else token=0;
  int amount=(sub_00443A00(r->handle)->flags&0x800)?value:0;
  if(actor) {
   bool flag=(sub_00443A00(r->handle)->state>>5)&1;
   Vec v=actor->vector;
   float qty=(float)amount;
   float scale=(Clamp(qty,DAT_0072F994,DAT_00733110)*DAT_00733114+DAT_0074660C)*DAT_0073310C;
   v.x*=scale;v.y*=scale;v.z*=scale;
   Queue*q=r->queue;
   if(r->live) {
    r->sub_0060A880(qty,token);
    if(flag)r->sub_0060A960(&v,0);
   }
   else if(q) {
    if(flag){q->flag=true;*(int*)&q->vector.x=*(int*)&v.x;*(int*)&q->vector.y=*(int*)&v.y;*(int*)&q->vector.z=*(int*)&v.z;}
    q->qty=qty;q->token=token;
   }
  }
 }
 else if(ok)return true;
 return false;
}

