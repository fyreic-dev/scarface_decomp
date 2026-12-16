// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PoiMarkerObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PoiMarkerObject::vfunc_04 (0x005E7300, 283 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes object state, resolves two missing object references, and passes a resource name hash to the first resolved object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E7300.cpp --va 0x005E7300 --bin pc --match sub_005E7300@Obj
// bin: pc
// what: Initializes object state, resolves two missing object references, and passes a resource name hash to the first resolved object.
// va: 0x005E7300
// tool: gemini-4 (high effort)
// how: read

struct Target {void sub_0060A780(void*);};
extern "C" Target* __cdecl sub_00443A00(int);
extern "C" void* __cdecl sub_00443A30(int,int);
extern "C" void* __cdecl sub_007027CC(void*,int,const void*,const void*,int);
extern "C" void* __cdecl sub_006DC190(int,int);
extern "C" char DAT_007b8c70[],DAT_007b8c8c[],DAT_007ba6c8[];
struct Slot {int id;Target* get()const{return sub_00443A00(id);}void sub_004BF5B0(void*);};
struct V {float x,y,z;void sub_006607E0();};
struct Obj {char pad[168];int a;Slot sa;int b;Slot sb;char gap[12];V v;int resource;
 void sub_004430D0(int);void sub_005E7300(int);
};
void Obj::sub_005E7300(int arg){
 sub_004430D0(arg);
 if(a!=0){
  if(sa.get()==0){
   int id = a;
   void* base = sub_00443A30(id, 0);
   sa.sub_004BF5B0(sub_007027CC(base, 0, DAT_007b8c70, DAT_007ba6c8, 0));
  }
 }
 if(b!=0){
  if(sb.get()==0){
   int id = b;
   void* base = sub_00443A30(id, 0);
   sb.sub_004BF5B0(sub_007027CC(base, 0, DAT_007b8c70, DAT_007b8c8c, 0));
  }
  if(b!=0)v.sub_006607E0();
 }
 if(resource!=0){
  if(sa.get()!=0){
   void* p=sub_006DC190(resource,0);
   if(sa.get()!=0)sa.get()->sub_0060A780(p);
  }
 }
}

// ============================================================================
// [VERIFIED] PoiMarkerObject::vfunc_09 (0x005E7420, 263 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Deletes itself if a required handle expires, otherwise updates linked visibility and applies an offset position and translation matrix.
// ============================================================================
// bin: pc
// va: 0x005E7420
// what: Deletes itself if a required handle expires, otherwise updates linked visibility and applies an offset position and translation matrix.
// tool: gpt-6.1-sol
// how: read

extern "C" void __fastcall sub_00444DE0(void*);
struct Vec { float x,y,z; };
namespace math { struct Matrix { float f[16]; void sub_006608C0(); void sub_00660C90(const Vec&); }; }

struct Unk_005E7420 {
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
virtual void v17(int);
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
virtual void v29(const Vec&);
virtual void v30();
virtual void v31();
virtual void v32(const math::Matrix&);
    char pad_04[0xa8];   /* off 0x4 */
    int unkac;           /* off 0xac */
    int unkb0;           /* off 0xb0 */
    int unkb4;           /* off 0xb4 */
    float unkb8;         /* off 0xb8 */
    float unkbc;         /* off 0xbc */
    float unkc0;         /* off 0xc0 */
};

extern "C" Unk_005E7420* sub_00443A00(int);
extern "C" char* DAT_0080ECF4;

struct Unk_0080ECF4 {
    char pad_00[0x270]; /* off 0x0 */
    int unk270;         /* off 0x270 */
};

struct Helper { void sub_005E7100(Vec*); };

extern "C" void __fastcall sub_005E7420(Unk_005E7420* self, void*, int unused) {
 if (self->unkb0 && !sub_00443A00(self->unkb4)) { sub_00444DE0(self); return; }
 if (sub_00443A00(self->unkac)) {
  if (((Unk_0080ECF4*)DAT_0080ECF4)->unk270) sub_00443A00(self->unkac)->v17(0);
  else sub_00443A00(self->unkac)->v17(1);
 }
 Vec v; math::Matrix m;
 ((Helper*)self)->sub_005E7100(&v);
 m.sub_006608C0();
 v.x += self->unkb8; v.y += self->unkbc; v.z += self->unkc0;
 m.sub_00660C90(v);
 if (sub_00443A00(self->unkac)) sub_00443A00(self->unkac)->v32(m);
 self->v29(v);
}

// ============================================================================
// [VERIFIED] PoiMarkerObject::vfunc_00 (0x005E7900, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PoiMarkerObject::vfunc_00 (0x005E7900, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082ACF4[];

class PoiMarkerObject
{
public:
    virtual void* vfunc_00();
};

void* PoiMarkerObject::vfunc_00()
{
    return DAT_0082ACF4;
}

// ============================================================================
// [VERIFIED] PoiMarkerObject::vfunc_01 (0x005E7B60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PoiMarkerObject::vfunc_01 (0x005E7B60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E7860(void);
extern "C" void __cdecl sub_0043CE70(int);

class PoiMarkerObject
{
public:
    virtual void vfunc_00();
    virtual PoiMarkerObject* vfunc_01(int a1);
};

PoiMarkerObject* PoiMarkerObject::vfunc_01(int a1)
{
    sub_005E7860();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

