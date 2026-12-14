// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/WorldCollisionObjectLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ravenphysics::WorldCollisionObjectLoader::vfunc_06 (0x006D9960, 318 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads named chunk data, constructs an object from two temporary tables, assigns its name key and scale, and writes object and key outputs.
// ============================================================================
// bin: pc
// va: 0x006D9960
// what: Reads named chunk data, constructs an object from two temporary tables, assigns its name key and scale, and writes object and key outputs.
// tool: gpt-6.1-sol
// how: read

struct StreamIO { void sub_006EB050(void*,int,int,int); };
struct Stream {
 char pad[0x284]; StreamIO* io;
 bool sub_006EB110(); void sub_006EB150(); int sub_006EB350(); void sub_006EB300();
};
struct Str { int value; Str* sub_00668440(char*); void sub_005E1BB0(); void sub_00668370(Str*); };
struct Manager { int sub_006C4C70(); };
struct Obj {
 char pad[0x34]; unsigned char flags; char pad2[0x27]; Str name;
 Obj* sub_006C5930(void*,void*,int); void sub_006C5440(int);
};
extern "C" void sub_006D9530(Stream*,void*,void*,int*);
extern "C" void* OperatorNew_Lib(unsigned);
extern "C" Manager* sub_006C4C80();
extern "C" void __stdcall sub_006D9960(Obj** out, int* out2, Stream* stream, int unused) {
 unsigned char n; struct {Str local; int count;} vars; char name[256]; char a[800],b[800];
 stream->io->sub_006EB050(&n,1,1,1);
 unsigned len=n;
 stream->io->sub_006EB050(name,len,1,1);
 name[len]=0;
 stream->io->sub_006EB050(&vars.local,1,4,1);
 vars.count=0;
 while(stream->sub_006EB110()) {
  stream->sub_006EB150();
  if(stream->sub_006EB350()==0x7010001) sub_006D9530(stream,b,a,&vars.count);
  stream->sub_006EB300();
 }
 Obj* obj=(Obj*)OperatorNew_Lib(0x60);
 if(obj) obj=obj->sub_006C5930(b,a,vars.count); else obj=0;
 Str* p=vars.local.sub_00668440(name);
 obj->name.sub_00668370(p);
 vars.local.sub_005E1BB0();
 obj->flags|=1;
 obj->sub_006C5440(sub_006C4C80()->sub_006C4C70());
 *out=obj; *out2=obj->name.value;
}

