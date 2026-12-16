// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/MetaType_GlobalVehicleSound_.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::MetaType<GlobalVehicleSound>::vfunc_00 (0x00480820, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as om::EntityType<GlobalVehicleSound>::vfunc_00 (0x000653D0), which was matched first;
// its addresses and names were swapped for this function's.
// om::MetaType<GlobalVehicleSound>::vfunc_00 (0x00480820, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006EC7B0(int);
extern "C" void __cdecl sub_00480840(void);

class GlobalVehicleSound;

namespace om { 
template <class T0> class MetaType
{
public:
    virtual MetaType<GlobalVehicleSound>* vfunc_00(int a1);
};
}

template <> om::MetaType<GlobalVehicleSound>* om::MetaType<GlobalVehicleSound>::vfunc_00(int a1)
{
    sub_00480840();
    if (a1 & 1) {
        sub_006EC7B0((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] om::MetaType<GlobalVehicleSound>::vfunc_01 (0x006EC890, 199 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true if the optional object, all first-collection objects, and flagged second-collection objects accept both arguments.
// ============================================================================
// bin: pc
// va: 0x006EC890
// what: Returns true if the optional object, all first-collection objects, and flagged second-collection objects accept both arguments.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006EC890.cpp --va 0x006EC890 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_006EC890

struct Object;
struct It { int p; };
struct Field14
{
    int sub_006F2470(It);
    int sub_006F2450();
    Object* first(); Object* next(Object*);
};
struct Object
{
    virtual void vfunc_00();
    virtual bool vfunc_01(int, int);
};
inline Object* Field14::first(){int r=sub_006F2450();Object* p;if(r){p=(Object*)(r-4);}else{p=0;}return p;}
inline Object* Field14::next(Object* o){It it; it.p=(int)o+4; int r=sub_006F2470(it);Object*p;if(r){p=(Object*)(r-4);}else{p=0;}return p;}
class Class_006EC890
{
public:
    bool sub_006EC890(int a1, int a2);
    char m_pad00[0x14];
    Field14 m_Field14; // +0x14
    char m_pad15[0x27];
    Field14 m_Field3C; // +0x3C
    char m_pad3D[0x17];
    Object* m_Field54; // +0x54
};
bool Class_006EC890::sub_006EC890(int a1, int a2)
{
    Object* p;
    Object* o;
    Field14* f;
    o = m_Field54;
    if (o) {
        if (!o->vfunc_01(a1, a2)) return false;
    }
    f = &m_Field14;
    p=f->first();
    while (p) {
        if (!p->vfunc_01(a1, a2)) return false;
        p=f->next(p);
    }
    f = &m_Field3C;
    p=f->first();
    while (p) {
        if (*((char*)p + 0x20)) {
            if (!p->vfunc_01(a1, a2)) return false;
        }
        p=f->next(p);
    }
    return true;
}

// ============================================================================
// [VERIFIED] om::MetaType<GlobalVehicleSound>::vfunc_02 (0x006EC960, 199 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks the optional object, every first-collection object, and flagged second-collection objects, returning false on the first rejected call.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006EC960.cpp --va 0x006EC960 --bin pc --match sub_006EC960@Cls
// bin: pc
// what: Checks the optional object, every first-collection object, and flagged second-collection objects, returning false on the first rejected call.
// va: 0x006EC960
// tool: claude-opus
// how: read

struct Link { Link* next; };
struct It { Link* p; };
struct INode {
  virtual void v0();
  virtual void v1();
  virtual bool v2(void*, void*);
};
struct Cont {
  void* sub_006F2450();
  void* sub_006F2470(It);
 INode* first(){void*p=sub_006F2450();INode*r;if(p){r=(INode*)((int)p-4);}else{r=0;}return r;}
 INode* next(INode*n){It it; it.p=(Link*)((char*)n+4); void*p=sub_006F2470(it);INode*r;if(p){r=(INode*)((int)p-4);}else{r=0;}return r;}
};

class Cls {
public:
  bool sub_006EC960(void* a1, void* a2);
};

bool Cls::sub_006EC960(void* a1, void* a2) {
  INode* esi;
  Cont* c;
  char* p54 = *(char**)((char*)this + 0x54);
  if (p54) {
    bool r = ((INode*)p54)->v2(a1, a2);
    if (!r) return r;
  }
  c = (Cont*)((char*)this + 0x14);
  esi=c->first();
  while (esi) {
    if (!esi->v2(a1, a2)) return false;
    esi=c->next(esi);
  }
  c = (Cont*)((char*)this + 0x3c);
  esi=c->first();
  while (esi) {
    if (((unsigned char*)esi)[0x20]) {
      if (!esi->v2(a1, a2)) return false;
    }
    esi=c->next(esi);
  }
  return true;
}

