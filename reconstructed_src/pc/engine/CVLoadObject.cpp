// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CVLoadObject.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CVLoadObject::vfunc_01 (0x005F7B00, 222 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles operation codes that change flags, resolve an entry or release the current item.
// ============================================================================
// bin: pc
// va: 0x005F7B00
// what: Handles operation codes that change flags, resolve an entry or release the current item.
// how: read
// tool: gpt-6.1-sol
struct Obj;
struct Item{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();char pad[0x1c];unsigned short id;char pad22[14];Obj* owner;void sub_00444DE0();};
struct Key{char pad[0x1c];unsigned short id;};
struct Ref{char pad[12];int id;};
struct Obj{int u;int id;Key* key;Item* item;char pad10[6];unsigned char flags;void sub_005F7B00(unsigned,int);};
extern "C" Ref* __cdecl sub_004ED280(int,unsigned short);
extern "C" Item* __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_005EA9B0(unsigned short);
extern "C" void __cdecl sub_005E9880(unsigned short);
void Obj::sub_005F7B00(unsigned op,int unused){
 switch(op){
 case 0:case 1:flags=(flags&0x82)|2;break;
 case 3:{
  unsigned short tag=key->id;
  Ref* r=sub_004ED280(id,tag);
  if(r){
   item=sub_00443A00(r->id);
   item->id=key->id;
   item->owner=this;
   item->v10();
   sub_005EA9B0(key->id);
   flags&=0x80;
  }
  break;
 }
 case 8:flags=(flags&0x81)|1;break;
 case 9:
  sub_005E9880(key->id);
  item->v11();
  item->sub_00444DE0();
  item=0;break;
 }
}

