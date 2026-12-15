// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/PNGHandler.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::PNGHandler::vfunc_07 (0x0068B5C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PNGHandler::vfunc_07 (0x0068B5C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0076A570[];

namespace pure3d {

class PNGHandler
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

void* PNGHandler::vfunc_07()
{
    return DAT_0076A570;
}

}

// ============================================================================
// [VERIFIED] pure3d::PNGHandler::vfunc_09 (0x006A8500, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns 1 when its argument is 0x1, else 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A8500.cpp --va 0x006A8500 --bin pc --match sub_006A8500
// bin: pc
// va: 0x006A8500
// what: Returns 1 when its argument is 0x1, else 0.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_006A8500
{
public:
    int sub_006A8500(int value);
};

int Class_006A8500::sub_006A8500(int value)
{
    return value == 0x1;
}

// ============================================================================
// [VERIFIED] pure3d::PNGHandler::vfunc_10 (0x006A8890, 496 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads a supported noninterlaced PNG image, converts its palette or color rows for the output handler, and releases the reader state.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A8890.cpp --va 0x006A8890 --bin pc --match sub_006A8890
// bin: pc
// what: Reads a supported noninterlaced PNG image, converts its palette or color rows for the output handler, and releases the reader state.
// va: 0x006A8890
// tool: gpt-6.1-sol
// how: read

typedef void (*FP)();
extern "C" char DAT_0076C40C[];
extern "C" void* png_create_read_struct_2(const char*, void*, FP, FP, void*, FP, FP);
extern "C" void* png_create_info_struct(void*);
extern "C" void png_destroy_read_struct(void*, void*, void*);
extern "C" void png_destroy_info_struct(void*, void*);
extern "C" void png_set_read_fn(void*, void*, FP);
extern "C" void png_read_info(void*, void*);
extern "C" unsigned char png_get_bit_depth(void*, void*);
extern "C" unsigned char png_get_color_type(void*, void*);
extern "C" unsigned char png_get_interlace_type(void*, void*);
extern "C" int png_get_valid(void*, void*, unsigned int);
extern "C" void png_set_strip_alpha(void*);
extern "C" void png_set_strip_16(void*);
extern "C" void png_set_bgr(void*);
extern "C" void png_set_filler(void*, unsigned int, int);
extern "C" void png_read_update_info(void*, void*);
extern "C" void sub_006B8C40(void*);
extern "C" void sub_005E1BB0();
extern "C" void sub_006A84E0();
extern "C" void sub_006A84F0();
extern "C" void sub_006A84B0();

struct Sink{virtual void init(int,int,int,int,const unsigned*,int);virtual void rowRaw(void*);virtual void row(void*);virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void finish();};
struct RGB{unsigned char r,g,b;};
union Palette{unsigned colors[256];double align;};
extern "C" {
int png_get_image_width(void*,void*);int png_get_image_height(void*,void*);
int png_get_PLTE(void*,void*,void*,int*);
int png_get_tRNS(void*,void*,unsigned char**,int*,void*);
unsigned png_get_rowbytes(void*,void*);
void* radMemoryAlloc(int,unsigned);
void png_read_row(void*,void*,void*);void sub_006DC520(void*);
void sub_006DC430(int,void*);
void* memset(void*,int,unsigned);
}
static __declspec(noinline) void sub_006A85B0(void*info,void*png,Sink*obj){
 int w=png_get_image_width(png,info);
 int h=png_get_image_height(png,info);
 unsigned char*pal;int num=0;
 png_get_PLTE(png,info,&pal,&num);
 Palette palette;memset(palette.colors,0,sizeof(palette.colors));
 for(int i=0;i<num;i++){
  unsigned char*p=pal+3*i;
  palette.colors[i]=(((((unsigned)p[0]|0xffffff00)<<8)|p[1])<<8)|p[2];
 }
 if(png_get_valid(png,info,0x10)>0){
  unsigned char*trans;int ntrans;
  png_get_tRNS(png,info,&trans,&ntrans,0);
  for(int i=0;i<ntrans;i++)palette.colors[i]=((unsigned)trans[i]<<24)|(palette.colors[i]&0xffffff);
 }
 obj->init(w,h,4,0,palette.colors,0);
 unsigned char*src=(unsigned char*)radMemoryAlloc(1,png_get_rowbytes(png,info));
 unsigned char*dst=(unsigned char*)radMemoryAlloc(1,w);
 for(int y=0;y<h;y++){
  png_read_row(png,src,0);
  for(int x=0;x<w/2;x++){
   dst[2*x]=src[x]>>4;
   dst[2*x+1]=src[x]&15;
  }
  obj->row(dst);
 }
 sub_006DC520(src);sub_006DC520(dst);
 obj->finish();
}
static __declspec(noinline) void __cdecl sub_006A8750(Sink*s,void* png,void* info){
int width=png_get_image_width(png,info);
int height=png_get_image_height(png,info);
int count=0;RGB* palette;unsigned colors[256];
png_get_PLTE(png,info,&palette,&count);
for(int i=0;i<count;++i)colors[i]=((0xffffff00|palette[i].r)<<8|palette[i].g)<<8|palette[i].b;
if(png_get_valid(png,info,16)>0u){
unsigned char*alpha;int n;
png_get_tRNS(png,info,&alpha,&n,0);
for(int i=0;i<n;++i)colors[i]=((unsigned)alpha[i]<<24)|(colors[i]&0xffffff);
}
s->init(width,height,8,0,colors,0);
void* buf=radMemoryAlloc(1,png_get_rowbytes(png,info));
for(int j=0;j<height;++j){png_read_row(png,buf,0);s->row(buf);}
sub_006DC520(buf);s->finish();
}
static __declspec(noinline) void sub_006A8510(void*png_ptr,void*info_ptr,Sink*cb) {
int w;
unsigned char ct=png_get_color_type(png_ptr,info_ptr);
volatile int bpp=(ct==6)*8+0x18;
w=png_get_image_width(png_ptr,info_ptr);
long h=png_get_image_height(png_ptr,info_ptr);
cb->init(w,h,bpp,0,0,0);
register unsigned char*buf=(unsigned char*)radMemoryAlloc(1,(png_get_rowbytes(png_ptr,info_ptr)));
while(h>0) {
do {png_read_row(png_ptr,buf,0);}while(0);
cb->rowRaw(buf);--h;
}
do{sub_006DC430(1,buf);}while(0);
cb->finish();
}
struct Unk_006A8890 {
    char pad_00[0x1E];     /* off 0x0 */
    unsigned char unk1E; /* off 0x1E */
};

void __stdcall sub_006A8890(void* arg0, Sink* arg1) {
 void* png = png_create_read_struct_2(DAT_0076C40C, 0, sub_005E1BB0, sub_005E1BB0, 0, sub_006A84E0, sub_006A84F0);
 if (png == 0) return;
 void* info = png_create_info_struct(png);
 if (!info) { png_destroy_read_struct(&png, 0, 0); return; }
 png_set_read_fn(png, arg0, sub_006A84B0);
 png_read_info(png, info);
 int bd = png_get_bit_depth(png, info);
 unsigned int ct = png_get_color_type(png, info);
 if (ct != 3 && ct != 2 && ct != 6) { png_destroy_read_struct(&png, 0, 0); return; }
 if (png_get_interlace_type(png,info)) {
  png_destroy_info_struct(png,&info);
  png_destroy_read_struct(&png,0,0);
  return;
 }
 {
  if (png_get_valid(png, info, 8)) png_set_strip_alpha(png);
  if (bd == 16) png_set_strip_16(png);
  png_set_bgr(png);
  if (((Unk_006A8890*)info)->unk1E != 0x20) png_set_filler(png,0xff,1);
  if (ct==3 && bd!=4 && bd!=8)sub_006B8C40(png);
  png_read_update_info(png,info);
  if(bd==4 && ct==3)sub_006A85B0(info,png,arg1);
  else if(bd==8 && ct==3)sub_006A8750(arg1,png,info);
  else sub_006A8510(png,info,arg1);
 }
 png_destroy_info_struct(png, &info);
 png_destroy_read_struct(&png, 0, 0);
}

