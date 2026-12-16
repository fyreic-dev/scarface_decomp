// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Screen.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::frontend::Screen::vfunc_14 (0x006A3140, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads flag bit 0 of the byte at +0x24.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A3140.cpp --va 0x006A3140 --bin pc --match 'vfunc_14@Screen@frontend@pure3d@@|vfunc_14@Screen@frontend@pure3d@'
// bin: pc
// va: 0x006A3140
// what: Reads flag bit 0 of the byte at +0x24.
// how: twin
// unit: byte twin of xb 0x0028D580 (pure3d::frontend::Screen::vfunc_14): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'read one flag bit', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_006A3140
{
public:
    bool sub_006A3140();
    char m_pad00[0x24];
    unsigned char m_Flag0 : 1;
};

bool Class_006A3140::sub_006A3140()
{
    return m_Flag0;
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Screen::vfunc_03 (0x006A3160, 52 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Shuts down this object by calling a global hook and cleanup, freeing the object when asked.
// ============================================================================
// bin: pc
// va: 0x006A3160
// what: Shuts down this object by calling a global hook and cleanup, freeing the object when asked.
// tool: claude-haiku
extern "C" char DAT_0076BC5C[];
extern "C" void* DAT_00831684;
extern "C" void __cdecl sub_006E9810(void* p);

class VGlob_006A3160
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102();
};

class Class_006A3160
{
public:
    Class_006A3160* sub_006A3160(unsigned char a1);
    void sub_006A34C0();
};

Class_006A3160* Class_006A3160::sub_006A3160(unsigned char a1)
{
    *(void**)this = (void*)DAT_0076BC5C;
    ((VGlob_006A3160*)DAT_00831684)->v102();
    sub_006A34C0();
    if (a1 & 1) {
        sub_006E9810(this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Screen::vfunc_11 (0x006A31A0, 337 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: If its initial check passes, sets graphics and renderer state and calls a method on each flagged item whose check returns false.
// ============================================================================
// bin: pc
// va: 0x006A31A0
// what: If its initial check passes, sets graphics and renderer state and calls a method on each flagged item whose check returns false.
// tool: gpt-6.2-sol
// how: read

extern "C" void _ReadWriteBarrier();
struct Graphics { virtual void f0(int); virtual void f1(int); virtual void f2(int); virtual void f3(int); virtual void f4(int); virtual void f5(int); virtual void f6(int); virtual void f7(int); virtual void f8(int); virtual void f9(int); virtual void f10(int); virtual void f11(int); virtual void f12(int); virtual void f13(int); virtual void f14(int); virtual void f15(int); virtual void f16(int); virtual void f17(int); virtual void f18(int); virtual void f19(int); virtual void f20(int); virtual void f21(int); virtual void f22(int); virtual void f23(int); virtual void f24(int); virtual void f25(int); virtual void f26(int); virtual void f27(int); virtual void f28(int); virtual void f29(int); virtual void f30(float,float,float,float); virtual void f31(int); virtual void f32(int); virtual void f33(int); virtual void f34(int); virtual void f35(int); virtual void f36(int); virtual void f37(int); virtual void f38(int); virtual void f39(int); virtual void f40(int); virtual void f41(int); virtual void f42(int); virtual void f43(int); virtual void f44(int); virtual void f45(int); virtual void f46(int); virtual void f47(int); virtual void f48(int); virtual void f49(int); virtual void f50(int); virtual void f51(int); virtual void f52(int); virtual void f53(int); virtual void f54(int); virtual void f55(int); virtual void f56(int); virtual void f57(int); virtual void f58(int); virtual void f59(int); virtual void f60(int); virtual void f61(int); virtual void f62(int); virtual void f63(int); virtual void f64(int); virtual void f65(int); virtual void f66(int); virtual void f67(int); virtual void f68(int); virtual void f69(int); virtual void f70(int); virtual void f71(int); virtual void f72(int); virtual void f73(int); virtual void f74(int); virtual void f75(int); virtual void f76(int); virtual void f77(int); virtual void f78(int); virtual void f79(int); virtual void f80(int); virtual void f81(int); virtual void f82(int); virtual void f83(int); virtual void f84(int); virtual void f85(int); virtual void f86(int); virtual void f87(int); virtual void f88(int); virtual void f89(int); virtual void f90(int); virtual void f91(int); virtual void f92(int); virtual void f93(int); virtual void f94(int); virtual void f95(int); virtual void f96(int); virtual void f97(int); virtual void f98(int); virtual void f99(int); };
struct Renderer { virtual void f0(int); virtual void f1(int); virtual void f2(int); virtual void f3(int); virtual void f4(int); virtual void f5(int); virtual void f6(int); virtual void f7(int); virtual void f8(int); virtual void f9(int); virtual void f10(int); virtual void f11(int); virtual void f12(int); virtual void f13(int); virtual void f14(int); virtual void f15(int); virtual void f16(int); virtual void f17(int); virtual void f18(int); };
struct Manager { Renderer* renderer; void sub_00683E00(float,float,float); };
struct Aspect { float sub_00678CD0(); };
struct Item { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual bool f9(); virtual void f10(); virtual void f11(); char p[15]; bool flag; };
struct Self { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual bool f14(); char p[16]; Item** begin; Item** end; };
extern "C" { extern Graphics* DAT_00831684; extern Manager* DAT_00831688; extern float DAT_0073C388; Aspect* __cdecl sub_00678E30();
void __fastcall sub_006A31A0(Self* s,int) {
if(!s->f14()) return;
DAT_00831684->f98(1); DAT_00831684->f98(2);
DAT_00831684->f70(0); DAT_00831684->f68(1);
float aspect=sub_00678E30()->sub_00678CD0();
DAT_00831684->f30(0.1f,10.0f,1.5707963705062866f,aspect);
DAT_00831684->f26(0); DAT_00831684->f62(0);
DAT_00831688->renderer->f17(0); DAT_00831688->renderer->f15(0);
DAT_00831688->sub_00683E00(-0.5f,DAT_0073C388/aspect,0.5f);
int bytes=(char*)s->end-(char*)s->begin;
int i=0;
if((bytes&~3)>0){
_ReadWriteBarrier();
do {
Item* item=s->begin[i];
if(!item->f9() && item->flag) item->f11();
++i;
}while(i<((char*)s->end-(char*)s->begin)>>2);
}
DAT_00831688->renderer->f18(0);
DAT_00831684->f99(1); DAT_00831684->f99(2);
}
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Screen::vfunc_08 (0x006A3300, 55 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies a flag into each object in the list and then calls its update method.
// ============================================================================
// bin: pc
// va: 0x006A3300
// what: Copies a flag into each object in the list and then calls its update method.
// tool: glm
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A3300.cpp --va 0x006A3300 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@Screen@frontend@pure3d@@|vfunc_08@Screen@frontend@pure3d@' --size 55

// origin-what:
// origin-tool: the portal's starter code (no AI)

// sub_006A3300 (PC 0x006A3300, 55 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08();
    char m_pad04[0xD]; /* off 0x4 */
    bool m_Field11;    /* off 0x11 */
};

class Class_006A3300 {
  public:
    void sub_006A3300();
    char m_pad00[0x11]; /* off 0x0 */
    bool m_Field11;     /* off 0x11 */
    char m_pad12[0x2];  /* off 0x12 */
    int **m_Field14;    /* off 0x14 */
    int **m_Field18;    /* off 0x18 */
};

void Class_006A3300::sub_006A3300() {
    int value;
    int i;

    value = (int)m_Field18;
    value -= (int)m_Field14;
    i = 0;
    if ((value & -4) > 0) {
        do {
            Object *ptr = (Object *)m_Field14[i];
            value = *m_Field14[i];
            ptr->m_Field11 = m_Field11;
            value = ptr->vfunc_08();
            i += 1;
        } while (i < (((int)m_Field18 - (int)m_Field14) >> 2));
    }
    return;
}

