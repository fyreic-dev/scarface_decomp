// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ProjectLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::frontend::ProjectLoader::vfunc_06 (0x00677950, 764 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads a named model and its dimensions, loads supported asset chunks into a pool, attaches selected items, and outputs the model and name.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00677950.cpp --va 0x00677950 --bin pc --match sub_00677950@Loader
// bin: pc
// what: Reads a named model and its dimensions, loads supported asset chunks into a pool, attaches selected items, and outputs the model and name.
// va: 0x00677950
// tool: gpt-6.3-astra
// how: read

struct Reader {void sub_006EB050(void*,unsigned,unsigned,int);};
struct Stream {char pad[0x284];Reader*reader;bool sub_006EB110();int sub_006EB150();void sub_006EB300(); __forceinline int Read(){int x; reader->sub_006EB050(&x,1,4,1);return x;}};
struct Item {char pad[8];int id;};
struct Model {char pad[0x8c];unsigned short width,height;Model*sub_00678EA0(const char*,int);void sub_0067A530(Item*);};
struct Pool {void sub_006E9A10(int,Item*);};
struct Global {char pad[0x28];Model*current;};
extern "C" {
 extern int DAT_007F2B20;extern char DAT_0076978C[];
 int sub_006DC360(int);
 void*sub_006E97E0(unsigned,int);
 Global*sub_00678E30();
 const char*sub_006DC230(const char*,int);
 __declspec(dllimport) char*__cdecl strrchr(const char*,int);
 __declspec(dllimport) int __cdecl sprintf(char*,const char*,...);
}
struct Loader {char pad[0x14];int heap;Item*sub_00677800(Stream*,Pool*);Item*sub_006770C0(Stream*,Pool*);void sub_00677950(Model**,const char**,Stream*,Pool*);};
void Loader::sub_00677950(Model**out,const char**outName,Stream*s,Pool*pool){
 char err[100];
 if(DAT_007F2B20!=129){
 if(DAT_007F2B20>=0&&DAT_007F2B20<128)heap=sub_006DC360(DAT_007F2B20);
 else sprintf(err,DAT_0076978C,DAT_007F2B20);
 }
 unsigned char len;char name[256];char scratch[256];int kind,w,h;
 s->reader->sub_006EB050(&len,1,1,1);
 unsigned n=len;s->reader->sub_006EB050(name,n,1,1);name[n]=0;
 Model*mem=(Model*)sub_006E97E0(476,DAT_007F2B20);
 Model*model;
 if(mem){char*base=strrchr(name,'\\');if(!base)base=name;model=mem->sub_00678EA0(base,DAT_007F2B20);}else model=0;
 sub_00678E30()->current=model;
 kind=s->Read();
 w=s->Read();
 h=s->Read();
 model->width=(unsigned short)w;model->height=(unsigned short)h;
 if(kind==1){
 s->reader->sub_006EB050(&len,1,1,1);n=len;s->reader->sub_006EB050(scratch,n,1,1);scratch[n]=0;
s->reader->sub_006EB050(&len,1,1,1);n=len;s->reader->sub_006EB050(scratch,n,1,1);scratch[n]=0;
s->reader->sub_006EB050(&len,1,1,1);n=len;s->reader->sub_006EB050(scratch,n,1,1);scratch[n]=0;
s->reader->sub_006EB050(&len,1,1,1);n=len;s->reader->sub_006EB050(scratch,n,1,1);scratch[n]=0;
 }
 while(s->sub_006EB110()){
 int type=s->sub_006EB150();
 if(type==0x18002){Item*i=sub_00677800(s,pool);pool->sub_006E9A10(i->id,i);}
 else if(type==0x18001){Item*i=sub_006770C0(s,pool);model->sub_0067A530(i);pool->sub_006E9A10(i->id,i);}
 s->sub_006EB300();
 }
 sub_00678E30()->current=0;
 *out=model;
 char*base=strrchr(name,'\\');if(!base)base=name;
 *outName=sub_006DC230(base,0);
 if(heap!=129){sub_006DC360(heap);heap=129;}
}

