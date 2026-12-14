// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/HeadTrackingLayer.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::HeadTrackingLayer::vfunc_05 (0x0066C640, 157 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances two timed interpolations, combines stored vectors and rescales horizontal components to preserve the desired squared length.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066C640.cpp --va 0x0066C640 --bin pc --match sub_0066C640@Self
// bin: pc
// what: Advances two timed interpolations, combines stored vectors and rescales horizontal components to preserve the desired squared length.
// va: 0x0066C640
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_00763FFC,DAT_00768FD4;
extern "C" double __cdecl sqrt(double);
__forceinline float absolute(float x){*(unsigned*)&x&=0x7fffffff;return x;}
struct Vec {
 float x,y,z;
 void sub_00660640();
 __forceinline void scaledAdd(float s,const Vec& a,const Vec& b){x=s*a.x+b.x;y=s*a.y+b.y;z=s*a.z+b.z;}
};
struct Sub {void sub_0040A610(int);};
struct Self {
 char pad[0xc];Sub a;char padD[0x1b];Sub b;char pad29[0x13];
 float scale;Vec pos,dir,out;
 void sub_0066C640(int,int,int);
};
void Self::sub_0066C640(int a1,int a2,int a3) {
 a.sub_0040A610(a1);b.sub_0040A610(a1);
 out.scaledAdd(scale,dir,pos);
 float x=out.x;float z=out.z;
 float s=x*x+z*z;
 if(!(absolute(s)<=DAT_00768FD4)) {
  float y=out.y;
  float h=(float)sqrt((DAT_00763FFC-y*y)/s);
  out.x=h*out.x;out.z=h*out.z;
 }else out.sub_00660640();
}

// ============================================================================
// [VERIFIED] pure3d::HeadTrackingLayer::vfunc_03 (0x0066CA40, 56 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Releases the held object and frees this object when the flag argument's low bit is set.
// ============================================================================
// bin: pc
// va: 0x0066CA40
// what: Releases the held object and frees this object when the flag argument's low bit is set.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0066CA40.cpp --va 0x0066CA40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@HeadTrackingLayer@pure3d@@|vfunc_03@HeadTrackingLayer@pure3d@' --size 56

extern "C" char DAT_00769028;
extern "C" char DAT_0073523C;
extern "C" void __cdecl OperatorDelete(void *p);

struct Unk_0066CA40 {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_0066CA40 {
  public:
    Class_0066CA40 *sub_0066CA40(int arg0);
    volatile int m_Field00;           /* off 0x00 */
    char m_pad04[0x74];               /* off 0x04 */
    Unk_0066CA40 *volatile m_Field78; /* off 0x78 */
};

Class_0066CA40 *Class_0066CA40::sub_0066CA40(int arg0) {
    m_Field00 = (int)&DAT_00769028;
    Unk_0066CA40 *ptr = m_Field78;
    if (ptr != 0) {
        ptr->vfunc_01();
        m_Field78 = 0;
    }
    m_Field00 = (int)&DAT_0073523C;
    if (arg0 & 1) {
        OperatorDelete(this);
    }
    return this;
}

