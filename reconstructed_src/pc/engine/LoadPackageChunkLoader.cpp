// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LoadPackageChunkLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LoadPackageChunkLoader::vfunc_06 (0x005DD5B0, 1022 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads a load package and its child chunks, applies flags and properties, initializes it, and attaches it to the selected parent.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005DD5B0.cpp --va 0x005DD5B0 --bin pc --match sub_005DD5B0@16
// bin: pc
// what: Reads a load package and its child chunks, applies flags and properties, initializes it, and attaches it to the selected parent.
// va: 0x005DD5B0
// tool: gpt-6.2-sol
// how: read

typedef unsigned char U8;
struct Stream { void sub_006EB050(void*,int,int,int); };
struct Reader { char pad[0x284]; Stream* stream; bool sub_006EB110(); unsigned sub_006EB150(); void sub_006EB300(); };
struct Obj {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 char pad[0x48]; char* child; unsigned flags;
 virtual void v4(int); virtual void v5(int); virtual void v6();
 virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(Obj*);
 void sub_00445610(Reader*,const char*); void sub_004453D0(const char*,int,char*); void sub_00445470(const char*,int,bool); void sub_005DD210();
 Obj* sub_005DCCA0(char*,int); Obj* sub_005DC6D0(int,int);
};
struct Entry { char* name; };
struct List { Entry** begin; Entry** end; };
extern "C" {
void sub_004C1150(Reader*,char*,unsigned);
void* sub_0043CE20(unsigned,int);
void* FindEntryByName(char*,int);
Obj* sub_00444540(char*,int);
void sub_005DC8F0(bool);
List* sub_004B4A60(int);
extern Obj* DAT_0082A2B8;
extern Obj* DAT_0082A2B4;
extern char DAT_007570CC[], DAT_007570C0[], DAT_007570B0[], DAT_00748004[];
extern char DAT_007570A0[],DAT_00757090[],DAT_00757080[],DAT_00757070[],DAT_00757058[];
__declspec(dllimport) int __cdecl _strcmpi(const char*,const char*);
}
struct Work { bool flag; char unused5[3]; Obj* parent; int unusedC; char small[32]; char name[128]; };
static __forceinline bool readBool(Reader* r,U8&v,bool def) {r->stream->sub_006EB050(&v,1,1,1);return v==255?def:v!=0;}
extern "C" void __stdcall sub_005DD5B0(int a,int b,Reader* r,int d) {
 Work w; w.name[0]=0; for(unsigned i=1;i<128;++i)w.name[i]=0;
 sub_004C1150(r,w.name,128);
 bool initial;
 {
  U8 raw;
  r->stream->sub_006EB050(&raw,1,1,1);
  if(raw==255)initial=false;
  else initial=raw!=0;
 }
 U8 temp;
 bool second=readBool(r,temp,false);
 if(initial && !FindEntryByName(w.name,5))return;
 void*mem=sub_0043CE20(0x58,9); Obj*o=mem?((Obj*)mem)->sub_005DCCA0(w.name,9):0;
 if(initial)o->flags=(o->flags&0xffffffc1)|1;
 else if(second)o->flags=(o->flags&0xffffffc2)|2;
 o->sub_00445610(r,DAT_007570CC);
 sub_004C1150(r,w.name,128); sub_004C1150(r,w.small,32);
 w.parent=DAT_0082A2B8;
 if(!_strcmpi(w.small,DAT_007570C0)){w.parent=DAT_0082A2B4;w.small[0]=0;}
 else if(w.name[0])w.parent=sub_00444540(w.name,0);
 o->sub_004453D0(DAT_007570B0,0,w.small);
 sub_004C1150(r,w.name,128);sub_004C1150(r,w.name,128);sub_004C1150(r,w.name,128);sub_004C1150(r,w.name,128);sub_004C1150(r,w.name,128);
 w.flag=readBool(r,temp,true);
 o->sub_00445470(DAT_00748004,0,w.flag);
 second=readBool(r,temp,false);
 if(second)o->flags=(o->flags&0xffffffcc)|12;
 w.flag=readBool(r,temp,false);
 sub_004C1150(r,w.name,128);
 r->stream->sub_006EB050(&w.unusedC,1,4,1);
 while(r->sub_006EB110()){
  if(r->sub_006EB150()==0x8800106){
   void*m=sub_0043CE20(0x2c,9);Obj*c=m?((Obj*)m)->sub_005DC6D0(0,9):0;
   c->sub_00445610(r,DAT_007570A0);c->sub_00445610(r,DAT_00757090);c->sub_00445610(r,DAT_00757080);c->sub_00445610(r,DAT_00757070);c->sub_00445610(r,DAT_00757058);
   c->v4(0);c->v5(0);o->v29(c);c->v6();
  }
  r->sub_006EB300();
 }
 sub_005DC8F0(w.flag);o->v4(1);sub_005DC8F0(false);
 if(o->child && second){
  Entry**begin=sub_004B4A60(1)->begin;Entry**end=sub_004B4A60(1)->end;
  unsigned long i=0;
  for(;begin!=end;++begin,++i){
   char*s=(*begin)->name;
   if(s && s[0] && !_strcmpi(w.name,s)){*(short*)(o->child+0x1a)=i;break;}
  }
 }
 o->v5(1);o->sub_005DD210();w.parent->v29(o);
}

