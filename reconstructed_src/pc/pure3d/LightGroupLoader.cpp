// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/LightGroupLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::LightGroupLoader::vfunc_06 (0x0069B730, 380 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads a named light group, hashes its name, resolves and retains each named child, and records how many children were found.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069B730.cpp --va 0x0069B730 --bin pc --match sub_0069B730@16
// bin: pc
// what: Loads a named light group, hashes its name, resolves and retains each named child, and records how many children were found.
// va: 0x0069B730
// tool: gpt-6.1-sol
// how: read

struct Item {virtual void v0();};
struct Vector {Item**begin;int x,y;void sub_00468D60(int, const int&);};
struct Object {
 virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6(const char*);
 char pad4[8];int count,actual;Vector children;
 Object* sub_006891A0();
};
struct Stream {void sub_006EB050(void*,unsigned,unsigned,unsigned);};
struct Source {char pad[0x284];Stream*stream;};
struct Library {virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual Item* v4(const char**,unsigned);};
template<class T> __forceinline T read(Stream*s){T v;s->sub_006EB050(&v,1,sizeof(T),1);return v;}
extern "C" void* OperatorNew_Lib(unsigned);
extern "C" unsigned sub_006DC230(const char*,int);
extern "C" unsigned sub_006683B0(const char*);
extern "C" char DAT_00768FB8;
extern "C" void __stdcall sub_0069B730(Object**out,unsigned*hash,Source*src,Library*lib) {
 char buf[256];
 void*mem=OperatorNew_Lib(32);
 Object*o=mem?((Object*)mem)->sub_006891A0():0;
 *out=o;
 unsigned len=read<unsigned char>(src->stream);
 src->stream->sub_006EB050(buf,len,1,1);buf[len]=0;
 o->v6(buf);*hash=sub_006DC230(buf,0);
 int n=read<int>(src->stream);
 o->count=n;o->actual=n;
 o->children.sub_00468D60(n,0);
 int found=0;
 for(int index=0;index<o->count;++index) {
  len=read<unsigned char>(src->stream);
  src->stream->sub_006EB050(buf,len,1,1);buf[len]=0;
  unsigned key=sub_006683B0(buf);
  const char*name=&DAT_00768FB8;
  Item**slot=&o->children.begin[index];
  *slot=lib->v4(&name,key);
  Item*p=o->children.begin[index];
  if(p){++found;p->v0();}
 }
 o->actual=found;
}

