// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/CameraAnimationController.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_28 (0x0069EB80, 36 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true if the record has entries and its tag matches a global value.
// ============================================================================
// bin: pc
// va: 0x0069EB80
// what: Returns true if the record has entries and its tag matches a global value.
// tool: x86-msvc71-r001 (fine-tuned local model)
extern "C" char DAT_004D4143[];

struct Unk_0069EB80 {
    char pad_00[0x18]; /* off 0x0 */
    int unk18;         /* off 0x18 */
    char pad_1C[0x08]; /* off 0x1C */
    int unk24;         /* off 0x24 */
};

bool __stdcall sub_0069EB80(Unk_0069EB80 *arg0) {
    if (arg0 != 0 && arg0->unk24 > 0) {
        return arg0->unk18 == (int)DAT_004D4143;
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_30 (0x0069EDF0, 651 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Samples animation tracks to update camera position, look and up vectors, field of view, and clipping planes according to the selected mode.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069EDF0.cpp --va 0x0069EDF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_0069EDF0@Self
// bin: pc
// what: Samples animation tracks to update camera position, look and up vectors, field of view, and clipping planes according to the selected mode.
// va: 0x0069EDF0
// tool: floor-recovery
// how: read

extern "C" double (__cdecl* DAT_0072F20C)(double);
extern "C" double __cdecl sqrt(double);
extern "C" float DAT_0076B5F8, DAT_0076B5F4, DAT_0076B5FC, DAT_0076B600;

struct Vec {
    float x, y, z;
    Vec() {}
    Vec(float a, float b, float c) : x(a), y(b), z(c) {}
    void sub(const Vec& b) { x -= b.x; y -= b.y; z -= b.z; }
    float mag() { return (float)sqrt(z * z + y * y + x * x); }
    float dot(const Vec& b) { return z * b.z + y * b.y + x * b.x; }
    void Add(const Vec& a, const Vec& b) { x = a.x + b.x; y = a.y + b.y; z = a.z + b.z; }
};
struct Curve {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(float, Vec*);
};

static __declspec(noinline) void sub_0069EBC0(Curve* a, Curve* b, float* value) {
    float t = (float)DAT_0072F20C(*value);
    float u = (float)DAT_0072F20C(*(volatile float*)value + DAT_0076B5F8);
    bool flag = false;
    float distance = 0.0f, dot = 0.0f;
    Vec p, q;
    if (a) {
        a->v4(t, &p); a->v4(u, &q);
        p.sub(q);
        distance = p.mag();
        if (distance > DAT_0076B5F4) flag = true;
    }
    if (b && !flag) {
        b->v4(t, &p); b->v4(u, &q);
        dot = p.dot(q);
        if (dot < DAT_0076B5FC) flag = true;
    }
    if (a && b && !flag) {
        if (distance > DAT_0076B5F8 && dot < DAT_0076B600) *value = t;
    } else if (flag == true) *value = t;
}

struct FChan { void sub_0066F280(float, float*); };
struct Group { void* sub_0066DF20(unsigned, unsigned); };
struct Anim { Group* sub_0066DF70(int); };
struct Ctl {
    Anim* sub_004D6DE0();
    float sub_0066A130();
};
struct Camera {
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6();
    virtual void SetFOV(float, float);
    virtual void GetFOV(float*, float*);
    virtual void SetNear(float);
    virtual void c10();
    virtual void SetFar(float);
    void sub_006756B0(Vec*);
    void sub_006755D0(Vec*);
    void sub_00675640(Vec*);
    void sub_0068B950(Vec*);
    void sub_0068B8E0(Vec*);
    void sub_0068B9C0(Vec*);
};

struct Self {
    char pad0[0x20];
    Ctl f20;
    char pad21[0x87];
    int fa8;
    Camera* fac;
    void sub_0069EDF0();
};

void Self::sub_0069EDF0() {
    Anim* anim = f20.sub_004D6DE0();
    Group* group = anim->sub_0066DF70(0);
    float frame = f20.sub_0066A130();
    Vec v(0.0f, 0.0f, 0.0f);
    Curve* trans = (Curve*)group->sub_0066DF20(0x4e415254, 0x54434556);
    Curve* look = (Curve*)group->sub_0066DF20(0x4b4f4f4c, 0x54434556);
    Curve* up = (Curve*)group->sub_0066DF20(0x5055, 0x54434556);
    sub_0069EBC0(trans, look, &frame);
    switch (fa8) {
    case 0: {
        Camera* cam = fac;
        if (trans) {
            trans->v4(frame, &v);
            cam->sub_006756B0(&v);
        }
        if (look) {
            look->v4(frame, &v);
            cam->sub_006755D0(&v);
        }
        if (up) {
            up->v4(frame, &v);
            cam->sub_00675640(&v);
        }
        break;
    }
    case 1: {
        Camera* cam = fac;
        if (trans) {
            trans->v4(frame, &v);
            cam->sub_0068B950(&v);
            if (look) {
                Vec l(0.0f, 0.0f, 0.0f);
                look->v4(frame, &l);
                Vec t;
                t.Add(l, v);
                cam->sub_0068B8E0(&t);
            }
        }
        if (up) {
            up->v4(frame, &v);
            cam->sub_0068B9C0(&v);
        }
        break;
    }
    }
    FChan* ch = (FChan*)group->sub_0066DF20(0x564f46, 0x31544c46);
    if (ch) {
        ch->sub_0066F280(frame, &v.x);
        float fov, aspect;
        fac->GetFOV(&fov, &aspect);
        fac->SetFOV(v.x, aspect);
    }
    ch = (FChan*)group->sub_0066DF20(0x504c434e, 0x31544c46);
    if (ch) {
        ch->sub_0066F280(frame, &v.x);
        fac->SetNear(v.x);
    }
    ch = (FChan*)group->sub_0066DF20(0x504c4346, 0x31544c46);
    if (ch) {
        ch->sub_0066F280(frame, &v.x);
        fac->SetFar(v.x);
    }
}

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_31 (0x0069F080, 1075 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Blends camera animation tracks using their weights, then applies position, look and up vectors, field of view, and clipping planes by mode.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069F080.cpp --va 0x0069F080 --bin pc --match sub_0069F080@Self
// bin: pc
// what: Blends camera animation tracks using their weights, then applies position, look and up vectors, field of view, and clipping planes by mode.
// va: 0x0069F080
// tool: floor-recovery
// how: read

struct Vec {
 float x,y,z;
 Vec():x(0),y(0),z(0){}
 Vec(int){}
 void scale(float k){x*=k;y*=k;z*=k;}
 void addScaled(const Vec&v,float k){x+=v.x*k;y+=v.y*k;z+=v.z*k;}
 void sum(const Vec&a,const Vec&b){x=a.x+b.x;y=a.y+b.y;z=a.z+b.z;}
};
struct Curve {
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();
 virtual void v4(float,Vec*);
 void sub_0066F280(float,float*);
};
struct Tracks {
 Tracks*sub_0066DF70(int);
 Curve*sub_0066DF20(unsigned,unsigned);
};
struct Element{
 char pad[44];
 Tracks*sub_004D6DE0();
 float sub_0066A130();
 float sub_004E1420();
};
struct Camera {
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();
 virtual void v7(float,float);
 virtual void v8(float*,float*);
 virtual void v9(float);
 virtual void v10();
 virtual void v11(float);
 void sub_0068B950(Vec*);void sub_0068B8E0(Vec*);void sub_0068B9C0(Vec*);
 void sub_006756B0(Vec*);void sub_006755D0(Vec*);void sub_00675640(Vec*);
};
extern "C" float DAT_0076B5F8;

extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" double __cdecl sqrt(double);
extern "C" float DAT_0076B5F4,DAT_0076B5FC,DAT_0076B600;
static __declspec(noinline) void sub_0069EBC0(Curve*a,Curve*b,float*value) {
 float t=(float)floor(*value);
 float u=(float)floor(*(volatile float*)value+DAT_0076B5F8);
 bool flag=false;
 float distance=0.0f,dot=0.0f;
 Vec p(0),q(0);
 if(a) {
   a->v4(t,&p);a->v4(u,&q);
   p.x-=q.x;p.y-=q.y;p.z-=q.z;
   distance=(float)sqrt(p.z*p.z+p.y*p.y+p.x*p.x);
   if(distance>DAT_0076B5F4)flag=true;
 }
 if(b && !flag) {
   b->v4(t,&p);b->v4(u,&q);
   dot=p.z*q.z+p.y*q.y+p.x*q.x;
   if(dot<DAT_0076B5FC)flag=true;
 }
 if(a && b && !flag) {
   if(distance>DAT_0076B5F8 && dot<DAT_0076B600) *value=t;
 }else if(flag==true)*value=t;
}

struct Self {
 char pad[28];unsigned count;Element elements[3];int spare;
 unsigned mode;Camera*camera;
 void sub_0069F080();
};
void Self::sub_0069F080() {
 Vec pos,look,up;
 float fov=0,nearClip=0,farClip=0;
 Vec tmp(0);
 for(unsigned i=0;i<count;++i) {
  Element*elem=&elements[i];
  Tracks*root=elem->sub_004D6DE0();
  Tracks*tracks=root->sub_0066DF70(0);
  float time=elem->sub_0066A130();
  float weight=elem->sub_004E1420();
  float remain=DAT_0076B5F8-weight;
  tmp.x=0;tmp.y=0;tmp.z=0;
  Curve*trans=tracks->sub_0066DF20(0x4E415254,0x54434556);
  Curve*target=tracks->sub_0066DF20(0x4B4F4F4C,0x54434556);
  Curve*vertical=tracks->sub_0066DF20(0x5055,0x54434556);
  Curve*field=tracks->sub_0066DF20(0x564F46,0x31544C46);
  Curve*nearTrack=tracks->sub_0066DF20(0x504C434E,0x31544C46);
  Curve*farTrack=tracks->sub_0066DF20(0x504C4346,0x31544C46);
  sub_0069EBC0(trans,target,&time);
  if(trans){pos.scale(remain);trans->v4(time,&tmp);pos.addScaled(tmp,weight);}
  if(target){look.scale(remain);target->v4(time,&tmp);look.addScaled(tmp,weight);}
  if(vertical){up.scale(remain);vertical->v4(time,&tmp);up.addScaled(tmp,weight);}
  if(field){field->sub_0066F280(time,&tmp.x);fov=tmp.x*weight+remain*fov;}
  if(nearTrack){nearTrack->sub_0066F280(time,&tmp.x);nearClip=tmp.x*weight+remain*nearClip;}
  if(farTrack){farTrack->sub_0066F280(time,&tmp.x);farClip=tmp.x*weight+remain*farClip;}
 }
 switch(mode) {
 case 0: {
  Camera*c=camera;
  c->sub_006756B0(&pos);c->sub_006755D0(&look);c->sub_00675640(&up);
  float width,height;c->v8(&width,&height);c->v7(fov,height);c->v9(nearClip);c->v11(farClip);
  break;
 }
 case 1: {
  Camera*c=camera;
  c->sub_0068B950(&pos);tmp.sum(look,pos);c->sub_0068B8E0(&tmp);c->sub_0068B9C0(&up);
  float width,height;c->v8(&width,&height);c->v7(fov,height);c->v9(nearClip);c->v11(farClip);
  break;
 }
 }
}

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_03 (0x0069F4C0, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// pure3d::CameraAnimationController::vfunc_03 (0x0069F4C0, 63 bytes, the PC game)
// The scalar deleting destructor of CameraAnimationController, written out by hand so that
// the function carries the vfunc_03 name: it puts the class's own vtable back, drops the
// reference kept at +0xAC, runs BlendFrameController's destructor (0x0066AD80), and frees
// the memory when asked (flag bit 0).

extern "C" char DAT_0076B60C[];                    // CameraAnimationController's vtable
extern "C" void __cdecl sub_006E9810(void* p);     // library operator delete

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
};

// Drops the reference held in a pointer slot and clears the slot.
template <class T>
inline void ReleaseAndClear(T*& slot)
{
    if (slot)
    {
        slot->vfunc_01();
        slot = 0;
    }
}
}

namespace pure3d {

// The base class, as far as this function needs it.
class BlendFrameController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    void sub_0066AD80();       // BlendFrameController's destructor body
};

class CameraAnimationController : public BlendFrameController
{
public:
    virtual void* vfunc_03(unsigned int flags);
    char m_pad04[0xA8];
    core::IRefCount* m_FieldAC;   // +0xAC
};

void* CameraAnimationController::vfunc_03(unsigned int flags)
{
    // The vtable pointer is written back first, exactly where a destructor does it.
    *(char**)this = DAT_0076B60C;

    core::ReleaseAndClear(m_FieldAC);

    sub_0066AD80();

    if (flags & 1)
    {
        sub_006E9810(this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_05 (0x0069F500, 81 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069F500
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069F500.cpp --va 0x0069F500 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@CameraAnimationController@pure3d@@|vfunc_05@CameraAnimationController@pure3d@' --size 81

// Same machine code as pure3d::CameraAnimationController::vfunc_05 (0x0028CC20), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CameraAnimationController::vfunc_05 (0x0069F500, 81 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_0066AB90(int);
    void sub_0069ED30(int);
};

struct Unk_0069F500 {
    int unk00;         /* off 0x0 */
    char pad_04[0xA4]; /* off 0x4 */
    int unkA8;         /* off 0xA8 */
    int unkAC;         /* off 0xAC */
};

extern "C" char DAT_0076B60C[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class CameraAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0xA8];
    int m_FieldAC; // +0xAC
};

int CameraAnimationController::vfunc_05() {
    int result;

    result = sub_006E97D0(176);
    if (result) {
        ((Object *)result)->sub_0066AB90((int)this);
        ((Unk_0069F500 *)result)->unk00 = (int)DAT_0076B60C;
        ((Unk_0069F500 *)result)->unkA8 = -1;
        ((Unk_0069F500 *)result)->unkAC = 0;
        ((Object *)result)->sub_0069ED30(m_FieldAC);
        return result;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_07 (0x0069F560, 42 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CameraAnimationController::vfunc_07 (Proto 0x00248B20), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CameraAnimationController::vfunc_07 (Proto 0x0069F560, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B9190[];
extern "C" char DAT_007BD8D4[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace pure3d {

class CameraAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    void sub_0069ED30(int);
};

void CameraAnimationController::vfunc_07(int a1)
{
    sub_0069ED30(sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007BD8D4, 0));
}

}

