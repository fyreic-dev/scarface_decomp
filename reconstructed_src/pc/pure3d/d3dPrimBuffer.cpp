// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dPrimBuffer.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 10 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_04 (0x00703A00, 138 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Locks cached vertex data, claims a free descriptor, derives attribute pointers from format flags and records the loaded data pointer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00703A00.cpp --va 0x00703A00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_00703A00@Root
// bin: pc
// what: Locks cached vertex data, claims a free descriptor, derives attribute pointers from format flags and records the loaded data pointer.
// va: 0x00703A00
// tool: model not recorded
// how: read

extern "C" char DAT_0085D5C8[],DAT_0085D5CC[],DAT_0085D74C[];
extern "C" void sub_005E1BB0(int);
struct Cache {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual int __stdcall v11(int,int,int*,int);};
struct Slot {void sub_00703690(int,int,int,int,void*);char data[96];};
__forceinline Slot*find(){int i=0;char*p=DAT_0085D5CC;do{if(!*p)return (Slot*)(DAT_0085D5C8+i*96);p+=96;++i;}while((int)p<(int)DAT_0085D74C);return 0;}
struct Desc { int a,b; unsigned flags; int c,value; };
struct Self { int a,b; Desc* desc; char* base; int count,param,value,n,tex; char* pos; char* normal; int pad; char* data; char* color; char* uv; char* tangent; char* binormal; char* weights; char* other; char* other2; char* misc; char* extra; int end; };
__declspec(noinline) void Slot::sub_00703690(int ibase,int idesc,int param,int unused,void*iend) {
Self*s=(Self*)this;char*base=(char*)ibase;Desc*desc=(Desc*)idesc;int end=(int)iend;
s->base=base; s->count=0; s->param=param; s->normal=0; s->data=0; s->weights=0; s->color=0; s->uv=0; s->tangent=0; s->binormal=0; s->other=0; s->other2=0; s->extra=0; s->misc=0;
s->end=end; s->desc=desc;
unsigned flags=desc->flags;
unsigned mask=flags&0x20;
int n;
if(mask) n=1;
else if(flags&0x4000) n=(flags>>15)&7;
else n=0;
int tex=(unsigned short)flags&15;
s->pos=base; s->n=n; s->tex=tex; s->value=desc->value;
base+=12;
if(flags&0x100) { s->extra=base; base+=12; }
if(flags&0x80) { s->misc=base; base+=4; }
if(flags&0x10) { s->normal=base; base+=12; }
if(mask) { s->data=base; base+=4; }
else if((flags&0x4000) && n>0) { s->data=base; base+=8; }
if(flags&0x40) { s->color=base; base+=4; }
if(tex) { s->uv=base; base+=tex*8; }
if((flags&0x4000) && (unsigned short)n>2) { s->weights=base; base+=((unsigned)n-2)*4; }
if(flags&0x800) { s->tangent=base; base+=12; }
if(flags&0x1000) { s->binormal=base; base+=12; }
if(flags&(unsigned short)0x100000) { s->other=base; base+=12; s->other2=base; }
}

struct Root {char pad[0x1c];int f1c;char pad20[16];Cache*cache;char loaded;char pad35[7];int f3c;char flag;char pad41[7];int f48;Slot*sub_00703A00();};
Slot*Root::sub_00703A00(){int value=0;Cache*c=cache;int r;if(flag)r=c->v11(0,0,&value,0);else r=c->v11(0,0,&value,8192);sub_005E1BB0(r);loaded=1;Slot*s=find();s->data[4]=1;s->sub_00703690(value,f3c,f1c,0,this);f48=value;return s;}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_05 (0x00703A90, 70 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears two flags, copies a data block when a flag is clear, clears a pointer, and calls a method on another object.
// ============================================================================
// bin: pc
// va: 0x00703A90
// what: Clears two flags, copies a data block when a flag is clear, clears a pointer, and calls a method on another object.
// tool: claude-haiku
extern "C" void* __cdecl memcpy(void* d, const void* s, unsigned int n);
#pragma intrinsic(memcpy)

struct Arg {
  char pad[4];
  unsigned char b4;
};

struct Hdr {
  char pad[0x10];
  int f10;
};

struct Obj {
  char pad0[0x1c];
  int f1c;
  char pad1[0x30 - 0x20];
  void* p30;
  unsigned char b34;
  char pad2[0x3c - 0x35];
  Hdr* p3c;
  unsigned char b40;
  char pad3[3];
  void* p44;
  void* p48;
  void sub_00703A90(Arg* a);
};

void Obj::sub_00703A90(Arg* a) {
  b34 = 0;
  a->b4 = 0;
  if (b40 == 0) {
    unsigned int n = (unsigned int)(p3c->f10 * f1c);
    memcpy(p44, p48, n);
  }
  p48 = 0;
  void* o = p30;
  ((void(__stdcall*)(void*))(*(void***)o)[12])(o);
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_07 (0x00703AE0, 48 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00703AE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00703AE0.cpp --va 0x00703AE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@d3dPrimBuffer@pure3d@@|vfunc_07@d3dPrimBuffer@pure3d@' --size 48

// origin-what:
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::d3dPrimBuffer::vfunc_07 (PC 0x00703AE0, 48 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field2C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual int __stdcall vfunc_11(int, int, int, int);
};

extern "C" void __cdecl sub_005E1BB0(int);

namespace pure3d {

class d3dPrimBuffer
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    char m_pad24[0x8];
    Field2C* m_Field2C; // +0x2C
    char m_pad30[0x5];
    bool m_Field35; // +0x35
};

int d3dPrimBuffer::vfunc_07()
{
    int value;

    sub_005E1BB0(m_Field2C->vfunc_11(0, m_Field20 + m_Field20, value, 0));
    m_Field35 = true;
    return value;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_08 (0x00703B10, 27 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears the locked flag (+0x35), calls function 12 of the Direct3D index buffer at +0x2C (its unlock) and keeps the count given at +0x24.
// ============================================================================
// bin: pc
// va: 0x00703B10
// what: Clears the locked flag (+0x35), calls function 12 of the Direct3D index buffer at +0x2C (its unlock) and keeps the count given at +0x24.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00703B10.cpp --va 0x00703B10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match '?UnlockIndexBuffer@' --size 27

// origin-what: Clears the locked flag (+0x35), calls function 12 of the Direct3D index buffer at +0x2C (its unlock) and keeps the count given at +0x24.
// origin-tool: claude-fable-5-2

// pure3d::d3dPrimBuffer::UnlockIndexBuffer (PC 0x00703B10, 27 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void UnlockIndexBuffer(int)`). The argument and member types below are stand-ins read from
// this function's own instructions, not that declaration's.

// The Direct3D object at +0x2C: a COM interface (its functions take the object on the stack).
struct Unk_00703B10_2 {
    virtual int __stdcall vfunc_00();
    virtual int __stdcall vfunc_01();
    virtual int __stdcall vfunc_02();
    virtual int __stdcall vfunc_03();
    virtual int __stdcall vfunc_04();
    virtual int __stdcall vfunc_05();
    virtual int __stdcall vfunc_06();
    virtual int __stdcall vfunc_07();
    virtual int __stdcall UnlockIndexBuffer();
    virtual int __stdcall vfunc_09();
    virtual int __stdcall vfunc_10();
    virtual int __stdcall vfunc_11();
    virtual int __stdcall vfunc_12();
};

namespace pure3d {

class d3dPrimBuffer {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void UnlockIndexBuffer(int a1);
    char m_pad04[0x20];
    int m_Field24; // +0x24
    char m_pad28[0x4];
    int m_Field2C; // +0x2C
    char m_pad30[0x5];
    bool m_Field35; // +0x35
};

void d3dPrimBuffer::UnlockIndexBuffer(int arg0) {
    int value;

    value = m_Field2C;
    m_Field35 = false;
    ((Unk_00703B10_2 *)value)->vfunc_12();
    m_Field24 = arg0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_10 (0x00703B30, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00703B30
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dPrimBuffer::vfunc_10 (PC 0x00703B30, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dPrimBuffer
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual int vfunc_10(int a1);
};

int d3dPrimBuffer::vfunc_10(int a1)
{
    return a1 == 0x20001;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_11 (0x00703B40, 62 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a method on an object to get a value, with a flag choosing the mode, and stores the result.
// ============================================================================
// bin: pc
// va: 0x00703B40
// what: Calls a method on an object to get a value, with a flag choosing the mode, and stores the result.
// tool: claude-haiku
typedef int (__stdcall *Fn)(void*, int, int, int*, int);

extern "C" void sub_005E1BB0(int v);

struct Obj {
  char pad[0x30];
  void* p30;
  char pad1[2];
  unsigned char b36;
  char pad2[9];
  unsigned char b40;
  char pad3[7];
  int i48;
  void sub_00703B40(int a);
};

void Obj::sub_00703B40(int a) {
  int out;
  int hr;
  if (b40) {
    hr = ((Fn)(*(void***)p30)[11])(p30, 0, 0, &out, 0);
  } else {
    hr = ((Fn)(*(void***)p30)[11])(p30, 0, 0, &out, 0x2000);
  }
  sub_005E1BB0(hr);
  b36 = 1;
  i48 = out;
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_12 (0x00703B80, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears a flag, copies a data block when a flag is clear, clears a pointer, and calls a method on an object.
// ============================================================================
// bin: pc
// va: 0x00703B80
// what: Clears a flag, copies a data block when a flag is clear, clears a pointer, and calls a method on an object.
// tool: claude-haiku
extern "C" void* __cdecl memcpy(void* d, const void* s, unsigned int n);
#pragma intrinsic(memcpy)

struct Obj {
    void sub_00703B80();
};

void Obj::sub_00703B80() {
    char* self = (char*)this;
    unsigned char flag = *(unsigned char*)(self + 0x40);
    *(unsigned char*)(self + 0x36) = 0;
    if (flag == 0) {
        char* inner = *(char**)(self + 0x3c);
        int n = *(int*)(inner + 0x10) * *(int*)(self + 0x1c);
        memcpy(*(void**)(self + 0x44), *(void**)(self + 0x48), n);
    }
    *(void**)(self + 0x48) = 0;
    char* o = *(char**)(self + 0x30);
    typedef void (__stdcall *Fn)(void* self);
    ((Fn)(*(void***)o)[12])(o);
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_09 (0x00703BC0, 85 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies 16-bit indices into the Direct3D index buffer (lock, copy, unlock) and records how many there are.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00703BC0.cpp --va 0x00703BC0 --bin pc --match '?SetIndices@'
// bin: pc
// va: 0x00703BC0
// what: Copies 16-bit indices into the Direct3D index buffer (lock, copy, unlock) and records how many there are.
// unit: the engine's pure3d library; the 2003 engine's build of this function has the same bytes
// how: written from the PC disassembly; name and declaration from the 2003 Hit & Run reference pack (hnr-src-2003), checked here by the compiler
// tool: claude-fable-5-2

// hnr-src-2003: the 2003 engine declares this function as `virtual void d3dPrimBuffer::SetIndices(unsigned short*, int)`.

#include <string.h>

struct IDirect3DIndexBuffer8
{
    virtual long __stdcall QueryInterface(void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetDevice(void** device) = 0;
    virtual long __stdcall SetPrivateData(void* guid, const void* data, unsigned long size, unsigned long flags) = 0;
    virtual long __stdcall GetPrivateData(void* guid, void* data, unsigned long* size) = 0;
    virtual long __stdcall FreePrivateData(void* guid) = 0;
    virtual unsigned long __stdcall SetPriority(unsigned long priority) = 0;
    virtual unsigned long __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual int __stdcall GetType() = 0;
    virtual long __stdcall Lock(unsigned int offset, unsigned int size, unsigned char** data, unsigned long flags) = 0;
    virtual long __stdcall Unlock() = 0;
};

void sub_005E1BB0(long result);

class d3dPrimBuffer
{
public:
    virtual void SetIndices(unsigned short* indices, int count);
    int m_Pad0[8];
    int indexCount;
    int m_Pad1;
    IDirect3DIndexBuffer8* indexBuffer;
};

void d3dPrimBuffer::SetIndices(unsigned short* indices, int count)
{
    unsigned char* data;
    sub_005E1BB0(indexBuffer->Lock(0, count * 2, &data, 0));
    memcpy(data, indices, count * 2);
    indexBuffer->Unlock();
    indexCount = count;
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_15 (0x00703C60, 322 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets vertex format and stream state, draws indexed or unindexed primitives and restores any temporarily overridden count.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00703C60.cpp --va 0x00703C60 --bin pc --match sub_00703C60@Self
// bin: pc
// what: Sets vertex format and stream state, draws indexed or unindexed primitives and restores any temporarily overridden count.
// va: 0x00703C60
// tool: gpt-6.1-sol
// how: read

struct Device{
virtual int __stdcall v0();
virtual int __stdcall v1();
virtual int __stdcall v2();
virtual int __stdcall v3();
virtual int __stdcall v4();
virtual int __stdcall v5();
virtual int __stdcall v6();
virtual int __stdcall v7();
virtual int __stdcall v8();
virtual int __stdcall v9();
virtual int __stdcall v10();
virtual int __stdcall v11();
virtual int __stdcall v12();
virtual int __stdcall v13();
virtual int __stdcall v14();
virtual int __stdcall v15();
virtual int __stdcall v16();
virtual int __stdcall v17();
virtual int __stdcall v18();
virtual int __stdcall v19();
virtual int __stdcall v20();
virtual int __stdcall v21();
virtual int __stdcall v22();
virtual int __stdcall v23();
virtual int __stdcall v24();
virtual int __stdcall v25();
virtual int __stdcall v26();
virtual int __stdcall v27();
virtual int __stdcall v28();
virtual int __stdcall v29();
virtual int __stdcall v30();
virtual int __stdcall v31();
virtual int __stdcall v32();
virtual int __stdcall v33();
virtual int __stdcall v34();
virtual int __stdcall v35();
virtual int __stdcall v36();
virtual int __stdcall v37();
virtual int __stdcall v38();
virtual int __stdcall v39();
virtual int __stdcall v40();
virtual int __stdcall v41();
virtual int __stdcall v42();
virtual int __stdcall v43();
virtual int __stdcall v44();
virtual int __stdcall v45();
virtual int __stdcall v46();
virtual int __stdcall v47();
virtual int __stdcall v48();
virtual int __stdcall v49();
virtual int __stdcall v50();
virtual int __stdcall v51();
virtual int __stdcall v52();
virtual int __stdcall v53();
virtual int __stdcall v54();
virtual int __stdcall v55();
virtual int __stdcall v56();
virtual int __stdcall v57();
virtual int __stdcall v58();
virtual int __stdcall v59();
virtual int __stdcall v60();
virtual int __stdcall v61();
virtual int __stdcall v62();
virtual int __stdcall v63();
virtual int __stdcall v64();
virtual int __stdcall v65();
virtual int __stdcall v66();
virtual int __stdcall v67();
virtual int __stdcall v68();
virtual int __stdcall v69();
virtual int __stdcall v70();
virtual int __stdcall v71();
virtual int __stdcall v72();
virtual int __stdcall v73();
virtual int __stdcall v74();
virtual int __stdcall v75();
virtual int __stdcall v76();
virtual int __stdcall v77();
virtual int __stdcall v78();
virtual int __stdcall v79();
virtual int __stdcall v80();
virtual int __stdcall draw(int,int,int);
virtual int __stdcall drawIndexed(int,int,int,int,int,int);
virtual int __stdcall v83();
virtual int __stdcall v84();
virtual int __stdcall v85();
virtual int __stdcall v86();
virtual int __stdcall setFVF(int);
virtual int __stdcall v88();
virtual int __stdcall v89();
virtual int __stdcall v90();
virtual int __stdcall v91();
virtual int __stdcall setDecl(int);
virtual int __stdcall v93();
virtual int __stdcall v94();
virtual int __stdcall v95();
virtual int __stdcall v96();
virtual int __stdcall v97();
virtual int __stdcall v98();
virtual int __stdcall v99();
virtual int __stdcall setStream(int,int,int,int);
virtual int __stdcall v101();
virtual int __stdcall v102();
virtual int __stdcall v103();
virtual int __stdcall setIndices(int);
};
struct Material{char p[16];int f10;char p14[12];int f20;int sub_00657930();};
extern "C" unsigned char DAT_00830A28;
static __declspec(noinline) int VertsToPrims(int type,int count){switch(type){case 1:return count;case 2:return count/2;case 3:return count-1;case 4:return count/3;default:return count-2;}}
struct Self{
 char p[12];Device*device;int primitive,convert,p18,count,p20,indexCount,overrideCount,indices,stream,p34,p38;Material*material;
 void sub_00703C60();
 __forceinline void setup(){
  if(!DAT_00830A28){
   device->setFVF(material->f20);
   device->setDecl(material->sub_00657930());
  }
  device->setStream(0,stream,0,material->f10);
 }
};
void Self::sub_00703C60(){
 int old;
 if(overrideCount){if(indexCount>0){old=indexCount;indexCount=overrideCount;}else{old=count;count=overrideCount;}}
 if(indexCount>0){
  device->setIndices(indices);
  setup();
  device->drawIndexed(primitive,0,0,count,0,VertsToPrims(convert,indexCount));
 }else{
  setup();
  device->draw(primitive,0,VertsToPrims(convert,count));
 }
 if(overrideCount){if(indexCount>0)indexCount=old;else count=old;}
}

// ============================================================================
// [VERIFIED] pure3d::d3dPrimBuffer::vfunc_03 (0x00703FD0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPrimBuffer::vfunc_03 (0x00703FD0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00703850(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dPrimBuffer
{
public:
    virtual d3dPrimBuffer* vfunc_03(int a1);
};

d3dPrimBuffer* d3dPrimBuffer::vfunc_03(int a1)
{
    sub_00703850();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

