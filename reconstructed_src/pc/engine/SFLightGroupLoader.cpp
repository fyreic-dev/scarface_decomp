// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SFLightGroupLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::SFLightGroupLoader::vfunc_06 (0x00470280, 519 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads names, mode and reference count from a stream, resolves references through the manager, and constructs an object while setting its key.
// ============================================================================
// bin: pc
// va: 0x00470280
// what: Reads names, mode and reference count from a stream, resolves references through the manager, and constructs an object while setting its key.
// tool: gpt-6.2-sol
// how: read

void* __cdecl operator new(unsigned) throw(...);
void __cdecl operator delete(void*) throw();
struct Stream { void sub_006EB050(void*,int,int,int); };
struct File { char pad[0x284]; Stream* stream; };
struct Manager {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void* v4(const char**,unsigned);
};
struct Class_0046FF10 {
 char data[0xa4];
 Class_0046FF10(void*,void**,int,int) throw(...);
};
typedef Class_0046FF10 sub_0046FF10;
extern "C" unsigned sub_006DC230(const char*,int);
extern "C" unsigned sub_006683B0(const char*);
extern "C" char DAT_00737888, DAT_00737EA4;
void __stdcall sub_00470280(sub_0046FF10** out,unsigned* key,File* file,Manager* manager)
{
 __declspec(align(8)) char name[256] = "";
 char other[512];
 unsigned char len;
 int mode;
 union { const char* type; int count; } temp;

 void* array[5];
 file->stream->sub_006EB050(&len,1,1,1);
 unsigned n=len;
 file->stream->sub_006EB050(name,n,1,1);
 name[n]=0;
 *key=sub_006DC230(name,0);
 file->stream->sub_006EB050(&len,1,1,1);
 n=len;
 file->stream->sub_006EB050(name,n,1,1);
 name[n]=0;
 Stream* modeStream=file->stream;
 modeStream->sub_006EB050(&mode,1,4,1);
 unsigned id=sub_006683B0(name);
 void* ref;
 temp.type=&DAT_00737888;
 ref=manager->v4(&temp.type,id);
 Stream* countStream=file->stream;
 countStream->sub_006EB050(&temp.count,1,4,1);
 for(int i=0;i<temp.count;i++){
  file->stream->sub_006EB050(&len,1,1,1);
  unsigned itemLength=len;
  file->stream->sub_006EB050(other,itemLength,1,1);
  unsigned end=len;
  char* itemName=other;
  itemName[end]=0;
  unsigned item=sub_006683B0(itemName);
  const char* itemType=&DAT_00737EA4;
  array[i]=manager->v4(&itemType,item);
 }
 *out=new sub_0046FF10(ref,array,temp.count,mode);
}

