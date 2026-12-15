// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/BMPHandler.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::BMPHandler::vfunc_07 (0x004679A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BMPHandler::vfunc_07 (0x004679A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00737978[];

namespace pure3d {

class BMPHandler
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_07();
};

void* BMPHandler::vfunc_07()
{
    return DAT_00737978;
}

}

// ============================================================================
// [VERIFIED] pure3d::BMPHandler::vfunc_09 (0x0068CA00, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns 1 when its argument is 0x3, else 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068CA00.cpp --va 0x0068CA00 --bin pc --match sub_0068CA00
// bin: pc
// va: 0x0068CA00
// what: Returns 1 when its argument is 0x3, else 0.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0068CA00
{
public:
    int sub_0068CA00(int value);
};

int Class_0068CA00::sub_0068CA00(int value)
{
    return value == 0x3;
}

// ============================================================================
// [VERIFIED] pure3d::BMPHandler::vfunc_10 (0x0068CF80, 194 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks a BMP header and dispatches uncompressed four-bit, eight-bit, or 24-bit image data to the corresponding decoder.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068CF80.cpp --va 0x0068CF80 --bin pc --match sub_0068CF80@8
// bin: pc
// what: Checks a BMP header and dispatches uncompressed four-bit, eight-bit, or 24-bit image data to the corresponding decoder.
// va: 0x0068CF80
// tool: gpt-6.1-sol
// how: read

struct Stream { void sub_006EB050(void*,int,int,int); int sub_0066E150(); void sub_006EAFA0(int);
 __forceinline unsigned read4(){unsigned x;sub_006EB050(&x,1,4,1);return x;}
 __forceinline unsigned char read1(){unsigned char x;sub_006EB050(&x,1,1,1);return x;}
 __forceinline unsigned short read2(){unsigned short x;sub_006EB050(&x,1,2,1);return x;}
};
struct Out { unsigned x0; unsigned char x4,x5,x6,x7; unsigned x8,xc,x10,x14; unsigned short x18,x1a; unsigned x1c,x20,x24,x28,x2c,x30; };
static __declspec(noinline) void sub_0068CB50(Stream*s,Out* o) {
o->x0=s->read4();
o->x4=s->read1();
o->x5=s->read1();
o->x6=s->read1();
o->x7=s->read1();
o->x8=s->read4();
o->xc=s->read4();
o->x10=s->read4();
o->x14=s->read4();
o->x18=s->read2();
o->x1a=s->read2();
o->x1c=s->read4();
o->x20=s->read4();
o->x24=s->read4();
o->x28=s->read4();
o->x2c=s->read4();
o->x30=s->read4();
}

struct Writer{virtual void create(int,int,int,int,void*,int);virtual void f1();virtual void row(void*);virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void finish();};
extern "C" void* radMemoryAlloc(int,unsigned);
extern "C" void sub_006DC520(void*);
extern "C" void sub_0068CCF0(Stream*,Out*,Writer*);
static __declspec(noinline) void sub_0068CE50(Stream* reader,Out* info,Writer* w) {
 union Pixel{unsigned value;struct{unsigned char r,g,b,a;};};
 Pixel colors[256]={};
 int n=info->x2c;if(!n)n=256;
 reader->sub_006EB050(colors,n,4,1);
 for(int i=0;i<n;i++){colors[i].a=255;colors[i]=colors[i];}
 w->create(info->x10,info->x14,8,1,colors,1024);
 reader->sub_006EAFA0(info->x8-reader->sub_0066E150());
 unsigned width=info->x10,skip=0;
 if((unsigned char)width&3)skip=4-(width&3);
 void*data=radMemoryAlloc(1,width);
 for(int y=0;y<(int)info->x14;y++){
 reader->sub_006EB050(data,width,1,1);w->row(data);reader->sub_006EAFA0(skip);
 }
 sub_006DC520(data);w->finish();
}
struct Input{Out*params;Writer*writer;Input(Out*p,Writer*w):params(p),writer(w){}};
static __declspec(noinline) void sub_0068CA20(Out*params,Writer* volatile writer,Stream*stream){
 writer->create(params->x10,params->x14,24,1,0,0);
 struct Locals{char pad[2];unsigned char g,b;int padding,y,width;unsigned char*buffer;}l;
 l.width=params->x10;l.padding=0;
 if((unsigned char)(-l.width)&3)l.padding=4-((-(unsigned)l.width)&3);
 l.buffer=(unsigned char*)radMemoryAlloc(1,l.width*4);
 for(l.y=0;l.y<(int)params->x14;++l.y){
 for(int x=0;x<l.width;x++){
 unsigned char r;stream->sub_006EB050(&r,1,1,1);l.buffer[x*4]=r;
 stream->sub_006EB050(&l.g,1,1,1);l.buffer[x*4+1]=l.g;
 stream->sub_006EB050(&l.b,1,1,1);l.buffer[x*4+2]=l.b;l.buffer[x*4+3]=255;
 }stream->sub_006EAFA0(l.padding);writer->row(l.buffer);
 }sub_006DC520(l.buffer);writer->finish();
}
extern "C" void __stdcall sub_0068CF80(Stream*s,Writer*w){
 Out record;
 unsigned short magic;s->sub_006EB050(&magic,2,1,1);
 if((unsigned char)magic==0x42 && (unsigned char)(magic>>8)==0x4d){
 sub_0068CB50(s,&record);
 unsigned short kind=record.x1a;
 if(kind==1||kind==4||kind==8||kind==24){
 if(!record.x1c){
 if(kind==4)sub_0068CCF0(s,&record,w);
 else if(kind==8)sub_0068CE50(s,&record,w);
 else if(kind==24){sub_0068CA20(&record,w,s);}
 } }
 }
}

