// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/P3DFileHandler.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] content::P3DFileHandler::vfunc_04 (0x006E9B40, 809 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Opens or reuses a request stream, loads chunks with registered handlers, collects loaded objects, and notifies the listener.
// ============================================================================
// bin: pc
// va: 0x006E9B40
// what: Opens or reuses a request stream, loads chunks with registered handlers, collects loaded objects, and notifies the listener.
// tool: gpt-6.1-sol
// how: read

struct Context;struct Parser;struct radLoadUpdatableRequest;
struct Base{virtual void add();virtual void release();};
struct Stream:Base{
 Stream* sub_006EAEE0(Context*,radLoadUpdatableRequest*,int);bool sub_006EAF50();int sub_004979D0();
};
struct Buf:Base{
 Buf* sub_006E9970(int);void sub_006E9830(int);void sub_0067BFD0(void*);void sub_006E9A10(int,Base*);
};
struct radLoadUpdatableRequest{
 Stream* sub_0041EF40();void sub_006EB4E0(Stream*);void sub_006EB5D0(int);int sub_004979D0();void sub_006EB4B0(Buf*);
};
struct Context{char p[256];Stream* stream;void* param104;void* param108;};
struct Parser{
 char p[0x288];void sub_006EB370(Stream*);void sub_006EB0F0(Context*);bool sub_006EB110();void sub_006EB150();int sub_006EB350();void sub_006EB300();void sub_006EB0E0();
};
struct Handler:Base{virtual void f2();virtual void f3();virtual void load(Base**,int*,void*,void*,void*);};
struct StreamHandler:Handler{char pad[8];int code;Parser* parser;};
struct Listener{
 virtual void start(Context*,int);virtual void done(Context*);virtual void begin(int);virtual void end(int,Base*,int*);
};
struct Registry{Handler* sub_006EA150(int);};
extern "C" Registry* DAT_0085CE58;
extern "C" char DAT_007BE524,DAT_007BE548;
extern "C" void* __cdecl sub_006E97E0(int,int);
extern "C" int __cdecl sub_006DC360(int);
extern "C" void* __cdecl OperatorNew_Lib(unsigned);
extern "C" StreamHandler* __cdecl sub_007027CC(Handler*,int,void*,void*,int);
struct Self{char p[8];Listener* listener;void sub_006E9B40(Context*,radLoadUpdatableRequest*);};
void Self::sub_006E9B40(Context* ctx,radLoadUpdatableRequest* req){
 Stream* stream=req->sub_0041EF40();
 bool own=false;
 if(!stream){
  own=true;
  Stream* mem=(Stream*)sub_006E97E0(0x44,1);
  if(mem)stream=mem->sub_006EAEE0(ctx,req,1);else stream=0;
  req->sub_006EB4E0(stream);
 }
 if(!stream->sub_006EAF50()){
  if(own)req->sub_006EB4E0(0);
  req->sub_006EB5D0(5);
  return;
 }
 ctx->stream=stream;stream->add();
 if(listener)listener->start(ctx,stream->sub_004979D0());
 int old=sub_006DC360(1);
 Buf* mem=(Buf*)OperatorNew_Lib(0x14);
 Buf* buf;if(mem)buf=mem->sub_006E9970(0x400);else buf=0;
 sub_006DC360(old);
 buf->sub_006E9830(0);
 buf->sub_0067BFD0(ctx->param104);buf->add();
 req->sub_006EB4B0(buf);
 Parser parser;parser.sub_006EB370(ctx->stream);parser.sub_006EB0F0(ctx);
 int state=0;
 while(parser.sub_006EB110()){
  if(req->sub_004979D0()==4)break;
  parser.sub_006EB150();
  Handler* h=DAT_0085CE58->sub_006EA150(parser.sub_006EB350());
  if(h){
   if(listener)listener->begin(parser.sub_006EB350());
   h->add();
   Base* obj=0;int len=0;
   StreamHandler* sh=sub_007027CC(h,0,&DAT_007BE524,&DAT_007BE548,0);
   if(sh){
    sh->parser=&parser;
    sh->load(&obj,&len,0,0,buf);
    if(obj)obj->add();
    sh->parser=0;
    if(state==1)state=sh->code;
   }else h->load(&obj,&len,ctx->stream,ctx->param108,ctx->param104);
   h->release();
   if(listener)listener->end(parser.sub_006EB350(),obj,&len);
   if(obj){buf->sub_006E9A10(len,obj);obj->release();}
  }
  parser.sub_006EB300();
 }
 buf->sub_0067BFD0(0);
 if(req->sub_004979D0()==4)req->sub_006EB4B0(0);
 stream->release();buf->release();
 if(listener)listener->done(ctx);
 parser.sub_006EB0E0();
}

