// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ScriptFileHandler.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ScriptFileHandler::vfunc_04 (0x00480540, 708 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads a file into a null-terminated buffer, reuses cached storage or wraps it in a stream, and sets the result status.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00480540.cpp --va 0x00480540 --bin pc --match sub_00480540
// bin: pc
// what: Reads a file into a null-terminated buffer, reuses cached storage or wraps it in a stream, and sets the result status.
// va: 0x00480540
// tool: floor-recovery
// how: read

/* @region-policy size=60 */
extern "C" {void*sub_006E97E0(unsigned,int);}
inline void*operator new(unsigned n,int pool){return sub_006E97E0(n,pool);}
struct File{virtual void addRef();virtual void release();virtual void v2();virtual void v3();virtual void read(char*,unsigned,int);virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual unsigned size();virtual unsigned alignment();virtual void v18();virtual void v19();virtual void v20();virtual bool ready();virtual void v22();virtual void v23();virtual bool ok();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void mode(int);};
struct Cache{int a,b;File*file;bool sub_0068CA10(char**,unsigned*);};
struct Info{int id;bool reuse;};
struct Request{char pad[0x100];Cache*cache;int f104,pool;Info*info;bool noWait;int sub_006EB440();};
struct Class_0043C710_and_0043C730{int value;Class_0043C710_and_0043C730(int);void sub_0043C730();~Class_0043C710_and_0043C730();};typedef Class_0043C710_and_0043C730 Guard;
struct Class_004897C0{virtual void addRef();virtual void release();char pad[12];Class_004897C0();void sub_00489720(char*,unsigned);};
struct Class_006E9970{virtual void addRef();virtual void release();char pad[16];Class_006E9970(int);void sub_006E9A10(int,Class_004897C0*);};
struct Result{void sub_006EB5D0(int);void sub_006EB4B0(Class_006E9970*);};
struct Global{bool sub_0047BEF0();};
extern "C" {void sub_006DCAE0(File**,Request*,int,int,int,int,int,int);void sub_006EA560();void sub_006DECB0(const char*,Request*);extern char DAT_00738958[];unsigned sub_006DEBB0(unsigned,unsigned);char*sub_006DC3E0(int,unsigned,int);void sub_00491C80(Request*,unsigned,unsigned,int);Global*sub_0047BDB0();int sub_006DC230(Request*,int);}
void __stdcall sub_00480540(Request*req,Result*result){/* @region R0000 */
 if(!req||!result)return;/* @endregion *//* @region R0065 */
 Guard guard(req->pool);/* @endregion *//* @region R00B8 */Cache*cache=req->cache;/* @endregion *//* @region R012F */File*file=0;/* @endregion *//* @region R015B */
 if(cache){file=cache->file;file->addRef();}else sub_006DCAE0(&file,req,0,0,1,0,1,1);/* @endregion *//* @region R01C7 */
 while(!file->ready()){if(!req->noWait)sub_006EA560();}/* @endregion *//* @region R01F0 */
 if(!file->ok()){result->sub_006EB5D0(5);file->release();file=0;sub_006DECB0(DAT_00738958,req);return;}/* @endregion *//* @region R025E */
 unsigned length=file->size();file->mode(2);unsigned bytes=length+1;
 char*data=0;unsigned capacity=0;bool reuse=false;int id=-1;
 unsigned rounded=sub_006DEBB0(bytes,file->alignment());
 if(cache){
  Info* info=req->info;
  if(info){
   id=info->id;
   reuse=info->reuse;
   bool existing=cache->sub_0068CA10(&data,&capacity);
   if(reuse&&existing)goto readFile;
  }
 }
 data=sub_006DC3E0(req->pool,rounded,16);
 readFile:
 file->read(data,rounded,1);
 while(!file->ready()){if(!req->noWait)sub_006EA560();}
 data[length]=0;file->release();
 if(reuse&&id!=-1){sub_00491C80(req,(unsigned)data,length,id);result->sub_006EB4B0(0);}
 else{
 Class_006E9970*stream=new(1) Class_006E9970(2);stream->addRef();
 Class_004897C0*buffer=new(req->pool) Class_004897C0();
 struct BufferMethods { void (__fastcall *acquire)(Class_004897C0*, BufferMethods*); void (__fastcall *release)(Class_004897C0*, BufferMethods*); };
 BufferMethods* methods=*reinterpret_cast<BufferMethods**>(buffer);
 methods->acquire(buffer,methods);
 unsigned size=bytes;
 char* contents=data;
 buffer->sub_00489720(contents,size);
 int name;if(!sub_0047BDB0()->sub_0047BEF0())name=sub_006DC230(req,0);else name=req->sub_006EB440();
 stream->sub_006E9A10(name,buffer);result->sub_006EB4B0(stream);
 methods=*reinterpret_cast<BufferMethods**>(buffer);
 methods->release(buffer,methods);
 struct StreamMethods { void (__fastcall *acquire)(Class_006E9970*); void (__fastcall *release)(Class_006E9970*); };
 StreamMethods* streamMethods=*reinterpret_cast<StreamMethods**>(stream);
 streamMethods->release(stream);
 }
 result->sub_006EB5D0(3);
/* @endregion */}

