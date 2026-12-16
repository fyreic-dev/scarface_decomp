// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DramaticCamera.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DramaticCamera::vfunc_09 (0x005626C0, 614 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances clip timing, optionally follows an actor, combines and optionally flips transforms, then applies the result to the object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005626C0.cpp --va 0x005626C0 --bin pc --match sub_005626C0@Obj
// bin: pc
// what: Advances clip timing, optionally follows an actor, combines and optionally flips transforms, then applies the result to the object.
// va: 0x005626C0
// tool: gpt-6.2-sol
// how: read

struct ReverseComponents {};
struct Vec {float x,y,z;Vec(){}Vec(float a,float b,float c):x(a),y(b),z(c){}Vec(ReverseComponents,float c,float b,float a):x(a),y(b),z(c){}
Vec operator+(const Vec& v)const{
return Vec(ReverseComponents(), *(const volatile float*)&z+v.z, *(const volatile float*)&y+v.y, *(const volatile float*)&x+v.x);
}Vec&operator=(const Vec&v){*reinterpret_cast<unsigned*>(&z) = *reinterpret_cast<const volatile unsigned*>(&v.z);
x=v.x;
y=v.y;
return *this;}};
struct Mat {float m[16];void sub_006614D0(const Mat&,const Mat&);Mat&operator*=(const Mat&r){sub_006614D0(*this,r);return*this;}};
struct MatAddress { const Mat* ptr; };
extern "C" void __stdcall sub_006614D0(Mat*,const Mat*);
void __fastcall sub_006614D0(Mat*,const Mat*,Mat*,const Mat*);
struct Data {char pad[12];float length;};
struct Clip{
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14(float);
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual Data* v27();
};
struct Target{
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual const Mat& v16();
char pad[12];unsigned id;};
struct Player{void sub_00560E90(int);};
extern "C" Player* DAT_008251A8;
struct Actor{char pad[0x64];Vec pos;};
extern "C" void* __cdecl sub_00443A30(unsigned,int);
extern "C" Actor* __cdecl sub_007027CC(void*,int,const void*,const void*,int);
extern "C" char DAT_007B8CBC[],DAT_007B8C70[];
extern "C" float DAT_0072F994;
struct Time{char pad[12];float dt;};
struct Obj{
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29(const Vec&);
virtual void v30(const Vec&);
virtual void v31(int);
virtual void v32(const Mat&);
 char pad[0xec];float time,start,fade,end;Clip*clip;Target*target;bool enabled,flip,follow;char pad2;unsigned handle;Vec offset;Mat transform,extra;
 float endTime(){float result=*(const volatile float*)&end;result+=fade;result+=start;return result;}
 void setValue(const float& v){clip->v14(v);}
 void sub_005616B0(unsigned);
 void sub_005626C0(Time*);
};
void Obj::sub_005626C0(Time* t) {
 if(!enabled){v29(Vec(0,10,0));v30(Vec(0,0,1));v31(0);return;}
 if(time<=start)clip->v14(0);
 else if(fade+start>time){Data* d=clip->v27();double difference=time;difference-=start;setValue((d->length/fade)*difference);}
 else if(!(end<DAT_0072F994) && !(endTime()>=time)) {DAT_008251A8->sub_00560E90(0);return;}
 else {Data* d=clip->v27();clip->v14(d->length);}
 time+=t->dt;
 if(follow) {
  const unsigned trackedHandle = *reinterpret_cast<const volatile unsigned*>(&handle);
  void* raw=sub_00443A30(trackedHandle,0);
  Actor* actor=sub_007027CC(raw,0,DAT_007B8C70,DAT_007B8CBC,0);
  if(actor) *(Vec*)&transform.m[12]=offset+actor->pos;
 }
 typedef void (Clip::*Tick)();
 struct ClipTable { void* slots[9]; Tick tick; };
 Clip* currentClip = clip;
 const ClipTable* clipTable = *reinterpret_cast<const ClipTable* const volatile*>(currentClip);
 (currentClip->*(clipTable->tick))();
 struct TargetTable;
 typedef const Mat& (__fastcall *GetMatrix)(Target*,const TargetTable*);
 struct TargetTable { void* slots[16]; GetMatrix getMatrix; };
 Target* currentTarget = target;
 const TargetTable* targetTable = *reinterpret_cast<const TargetTable* const volatile*>(currentTarget);
 Mat m = targetTable->getMatrix(currentTarget,targetTable);
 sub_006614D0(&m,&extra);
 if(flip){m.m[4]=-m.m[4];m.m[8]=-m.m[8];m.m[12]=-m.m[12];m.m[1]=-m.m[1];m.m[2]=-m.m[2];m.m[3]=-m.m[3];}
 sub_006614D0(&m,&transform,&m,&transform);v32(m);sub_005616B0(target->id);
}

// ============================================================================
// [VERIFIED] DramaticCamera::vfunc_44 (0x00562A60, 59 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: The camera point: twice the half size plus the offset.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00562A60.cpp --va 0x00562A60 --bin pc --match '?vfunc_44@DramaticCamera@@'
// bin: pc
// va: 0x00562A60
// what: The camera point: twice the half size plus the offset.
// how: clean room, written from docs/cleanroom/SPEC-052-cut-scene-animation-actions-tracks-cameras-and-anim-behaviours.md section 5
// tool: claude-opus-5-5

namespace math
{
    class Vector
    {
    public:
        Vector() {}
        Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
        Vector operator+(const Vector& o) const { return Vector(x + o.x, y + o.y, z + o.z); }
        float x, y, z;
    };
}

class DramaticCamera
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual math::Vector vfunc_44();
    char m_pad04[0x54 - 0x04];
    math::Vector m_HalfSize;        // +0x54
    char m_pad60[0x64 - 0x60];
    math::Vector m_Offset;          // +0x64
};

math::Vector DramaticCamera::vfunc_44()
{
    math::Vector size(m_HalfSize.x + m_HalfSize.x, m_HalfSize.y + m_HalfSize.y, m_HalfSize.z + m_HalfSize.z);
    return size + m_Offset;
}

// ============================================================================
// [VERIFIED] DramaticCamera::vfunc_01 (0x00562AA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DramaticCamera::vfunc_01 (0x00562AA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005624F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class DramaticCamera
{
public:
    virtual void vfunc_00();
    virtual DramaticCamera* vfunc_01(int a1);
};

DramaticCamera* DramaticCamera::vfunc_01(int a1)
{
    sub_005624F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

