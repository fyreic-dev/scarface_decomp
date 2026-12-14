// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/VehicleWorldCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleWorldCollisionBroker::vfunc_00 (0x00636C30, 98 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries an active linked entity, notifies it with the same argument and returns the query result, or false when no entity is available.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00636C30.cpp --va 0x00636C30 --bin pc --match sub_00636C30@4
// bin: pc
// what: Queries an active linked entity, notifies it with the same argument and returns the query result, or false when no entity is available.
// va: 0x00636C30
// tool: gpt-6.1-sol
// how: read

extern "C" void _ReadWriteBarrier();
struct Arg;
struct Iface{
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();
 virtual bool query(Arg*);virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void notify(Arg*);
};
struct Entity{
 char pad0[0xac];int active;char padb0[0x14];Iface*iface;
 __forceinline bool query(Arg*a){if(active){Iface*c=iface;if(c)return c->query(a);}return false;}
 __forceinline void notify(Arg*a){if(active){Iface*c=iface;if(c)c->notify(a);}}
};
struct Owner{Entity* sub_004D1690();};
struct Model{char pad[0x14];Owner*owner;};
struct Arg{Model* sub_00673C00();};
extern "C" bool __stdcall sub_00636C30(Arg*a){
 bool result=false;
 Model*m=a->sub_00673C00();
 if(m->owner){
 Entity*e=m->owner->sub_004D1690();
 if(e){result=e->query(a);e->notify(a);}
 }
 _ReadWriteBarrier();
 return result;
}

