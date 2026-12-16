// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/ShaderAnimationController.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ShaderAnimationController::vfunc_28 (0x006A27E0, 36 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the given record is valid and its tag matches a fixed code.
// ============================================================================
// bin: pc
// va: 0x006A27E0
// what: Returns true when the given record is valid and its tag matches a fixed code.
// tool: x86-msvc71-r001 (fine-tuned local model)
// sub_006A27E0 (Proto 0x006A27E0, 36 bytes)

struct Unk_006A27E0 {
    char pad_00[0x18]; /* off 0x0 */
    int unk18;         /* off 0x18 */
    char pad_1C[0x8];  /* off 0x1C */
    int unk24;         /* off 0x24 */
};

bool __stdcall sub_006A27E0(int a1) {
    Unk_006A27E0 *obj = (Unk_006A27E0 *)a1;

    if (a1) {
        if (obj->unk24 > 0) {
            return obj->unk18 == 0x44414853;
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::ShaderAnimationController::vfunc_09 (0x006A2810, 461 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Samples each supported typed channel at the current time and assigns its value to the target property identified by the channel key.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A2810.cpp --va 0x006A2810 --bin pc --match sub_006A2810@Obj
// bin: pc
// what: Samples each supported typed channel at the current time and assigns its value to the target property identified by the channel key.
// va: 0x006A2810
// tool: floor-recovery
// how: read

typedef unsigned U32;
extern "C" void _ReadWriteBarrier();
struct Vec {float x,y,z;};struct Mat{float f[16];};
struct Data{
 virtual void f0();virtual void f1();virtual U32 type();virtual void f3();virtual void getVec(U32,Vec*);virtual void f5();virtual void getMat(U32,Mat*);
 int pad;int key;
 void sub_0066F180(U32,int*);
 void sub_0066FDC0(U32,void**);
 void sub_0066FFC0(U32,U32*);
 void sub_0066FE00(U32,bool*);
 void sub_0066F280(U32,float*);
};
namespace pure3d{struct Expression{char pad[12];int count;Data* sub_0066DF10(int);};}
struct Source{pure3d::Expression* sub_0066DF70(int);};
struct Target{
 virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();
 virtual void setObj(int,void*);virtual void setInt(int,int);virtual void setFloat(int,float);virtual void setColor(int,U32);virtual void setVec(int,const Vec&);virtual void setMat(int,const Mat&);
};
struct CastResult{char pad[12];void* data;};
struct Holder{char pad[12];Target* target;CastResult* last;
 __forceinline void setInt(int key,int value){target->setInt(key,value);}
 __forceinline void setFloat(int key,float value){target->setFloat(key,value);}
 __forceinline void setVec(int key,const Vec& value){target->setVec(key,value);}
 __forceinline void setMat(int key,const Mat& value){target->setMat(key,value);}
 __forceinline void setColor(int key,U32 value){target->setColor(key,value);}
 __forceinline void* convert(CastResult*r){if(r){_ReadWriteBarrier();return r->data;}return 0;}
 __forceinline void setPointer(int key,CastResult*r){last=r;target->setObj(key,convert(r));}
};
extern "C" char DAT_007C0260[],DAT_007B9190[];
extern "C" CastResult* __cdecl sub_007027CC(void*,int,void*,void*,int);
struct Obj{
 char pad[40];U32 time;int pad2;Source* source;Holder* holder;
 void sub_006A2810();
};
void Obj::sub_006A2810(){
 pure3d::Expression* expr=source->sub_0066DF70(0);
 bool b;int integer;void* pointer;U32 color;float scalar;Vec vec;Mat mat;
 for(int i=0;i<expr->count;++i){
 Data* d=expr->sub_0066DF10(i);
 switch(d->type()){
 case 0x544E49:
 d->sub_0066F180(time,&integer);
 holder->setInt(d->key,integer);break;
 case 0x544E45:{
 d->sub_0066FDC0(time,&pointer);
 int key=d->key;
 CastResult* r=sub_007027CC(pointer,0,DAT_007B9190,DAT_007C0260,0);
 holder->setPointer(key,r);
 break;}
 case 0x524C43:
 d->sub_0066FFC0(time,&color);holder->setColor(d->key,color);break;
 case 0x544F52:
 d->getMat(time,&mat);holder->setMat(d->key,mat);break;
 case 0x54434556:
 d->getVec(time,&vec);holder->setVec(d->key,vec);break;
 case 0x4C4F4F42:
 d->sub_0066FE00(time,&b);holder->setInt(d->key,b);break;
 case 0x31544C46:
 d->sub_0066F280(time,&scalar);holder->setFloat(d->key,scalar);break;
 }
 }
}

// ============================================================================
// [VERIFIED] pure3d::ShaderAnimationController::vfunc_03 (0x006A2A10, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::VertexAnimController::vfunc_03 (PC 0x006A1830), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShaderAnimationController::vfunc_03 (PC 0x006A2A10, 57 bytes)
// Scalar deleting destructor: releases the ref-counted object at +0x34, runs the base
// destructor, and frees the memory when bit 0 of the flags is set.

struct RefCounted
{
    virtual void AddRef();
    virtual void Release();
};

// Releases a ref-counted pointer and clears it.
template <class T>
inline void ReleaseAndClear(T*& ptr)
{
    if (ptr) {
        ptr->Release();
        ptr = 0;
    }
}

extern "C" char DAT_0076BA44[];
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ShaderAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ShaderAnimationController* vfunc_03(int flags);
    void sub_0066A7C0();
    char m_pad04[0x30];
    RefCounted* m_Field34; // +0x34
};

ShaderAnimationController* ShaderAnimationController::vfunc_03(int flags)
{
    *(int*)this = (int)DAT_0076BA44;
    ReleaseAndClear(m_Field34);
    sub_0066A7C0();
    if (flags & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::ShaderAnimationController::vfunc_05 (0x006A2A50, 79 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A2A50
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A2A50.cpp --va 0x006A2A50 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ShaderAnimationController@pure3d@@|vfunc_05@ShaderAnimationController@pure3d@' --size 79

// Same machine code as pure3d::VertexAnimController::vfunc_05 (0x002A6DF0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShaderAnimationController::vfunc_05 (0x006A2A50, 79 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    void sub_0066A730(int);
};

struct Unk_006A2A50 {
    int unk00;         /* off 0x0 */
    char pad_04[0x30]; /* off 0x4 */
    int unk34;         /* off 0x34 */
};

struct Unk_006A2A50_2 {
    char pad_00[0x34]; /* off 0x0 */
    int unk34;         /* off 0x34 */
};

extern "C" char DAT_0076BA44[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ShaderAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ShaderAnimationController::vfunc_05() {
    Unk_006A2A50_2 *self = (Unk_006A2A50_2 *)this;
    Unk_006A2A50 *obj;
    int value;
    int ptr;

    obj = (Unk_006A2A50 *)sub_006E97D0(56);
    if (obj) {
        ((Object *)obj)->sub_0066A730((int)this);
        obj->unk00 = (int)DAT_0076BA44;
        obj->unk34 = 0;
        value = self->unk34;
        if (value) {
            ((Object *)value)->vfunc_00();
        }
        ptr = obj->unk34;
        if (obj->unk34) {
            ((Object *)ptr)->vfunc_01();
        }
        obj->unk34 = value;
        return (int)obj;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ShaderAnimationController::vfunc_07 (0x006A2C20, 99 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Finds a related object using one of two lookup keys and swaps it into the held slot.
// ============================================================================
// bin: pc
// va: 0x006A2C20
// what: Finds a related object using one of two lookup keys and swaps it into the held slot.
// tool: claude-haiku
extern "C" char DAT_007B9190[];
extern "C" char DAT_007C05E4[];
extern "C" char DAT_007C0148[];
extern "C" int __cdecl sub_007027CC(int a, int b, int c, int d, int e);

class Base_006A2C20 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual Base_006A2C20* v9();
};

class Class_006A2C20 {
public:
    char pad0[0x34];
    Base_006A2C20* m_34;
    void sub_006A2C20(int a1);
};

void Class_006A2C20::sub_006A2C20(int a1)
{
    Base_006A2C20* r;
    Base_006A2C20* p = (Base_006A2C20*)sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007C05E4, 0);
    if (p) {
        r = p->v9();
    } else {
        r = (Base_006A2C20*)sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007C0148, 0);
    }
    if (r) {
        r->v0();
    }
    Base_006A2C20* old = m_34;
    if (old) {
        old->v1();
    }
    m_34 = r;
}

