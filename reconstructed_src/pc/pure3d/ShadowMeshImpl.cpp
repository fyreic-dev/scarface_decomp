// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ShadowMeshImpl.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ShadowMeshImpl::vfunc_05 (0x006808C0, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006808C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006808C0.cpp --va 0x006808C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ShadowMeshImpl@pure3d@@|vfunc_05@ShadowMeshImpl@pure3d@' --size 34

// unit: byte twin of xb 0x00257D30 (pure3d::ShadowMeshImpl::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ShadowMeshImpl::vfunc_05 (Proto 0x00213FC0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowMeshImpl::vfunc_05 (Proto 0x00257D30, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00680770(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ShadowMeshImpl {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ShadowMeshImpl::vfunc_05() {
    int value;

    value = sub_006E97D0(140);
    if (value) {
        return ((Object *)value)->sub_00680770((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ShadowMeshImpl::vfunc_03 (0x00681650, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowMeshImpl::vfunc_03 (0x00681650, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00680860(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ShadowMeshImpl
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ShadowMeshImpl* vfunc_03(int a1);
};

ShadowMeshImpl* ShadowMeshImpl::vfunc_03(int a1)
{
    sub_00680860();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::ShadowMeshImpl::vfunc_08 (0x00681EE0, 360 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Releases a retained object when flagged, runs initialization and mode-dependent update calls, and clears a status field.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00681EE0.cpp --va 0x00681EE0 --bin pc --match sub_00681EE0@Self
// bin: pc
// what: Releases a retained object when flagged, runs initialization and mode-dependent update calls, and clears a status field.
// va: 0x00681EE0
// tool: gpt-6.1-sol
// how: read

struct Vec{float x,y,z;};
struct Matrix{float m[16];void sub_006618C0();void sub_006610F0(Vec*,Vec*);void sub_00661260(Vec*,Vec*);};
struct Manager{Matrix*sub_0067E7E0();};
struct Obj{virtual void v0();virtual void v1();};
struct Renderer{virtual void v0();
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
virtual void v29();
virtual void v30();
virtual void v31();
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void v39();
virtual void v40();
virtual void v41();
virtual void v42();
virtual void v43();
virtual void v44();
virtual void v45();
virtual void v46();
virtual void v47();
virtual void v48();
virtual void v49();
virtual void v50();
virtual void v51();
virtual void v52();
virtual void v53();
virtual void v54();
virtual void v55();
virtual void v56();
virtual void v57();
virtual void v58();
virtual void v59();
virtual void v60();
virtual void v61();
virtual void v62(int);
virtual void v63();
virtual void v64();
virtual void v65();
virtual void v66();
virtual void v67();
virtual void v68();
virtual void v69();
virtual void v70();
virtual void v71();
virtual void v72();
virtual void v73();
virtual void v74();
virtual void v75();
virtual void v76();
virtual void v77();
virtual void v78();
virtual void v79();
virtual void v80();
virtual void v81();
virtual void v82(int,int,int);};
extern "C" Manager*DAT_00831690;
extern "C" Renderer*DAT_00831684;
struct Self{
 char p[0x44];unsigned f44;char p48[4];bool b4c;char p4d[3];Vec m50,m5c;bool b68;char p69[7];Obj* volatile p70;char p74[16];bool b84;
 void sub_00680230();void sub_0067F4D0();void sub_00681670();void sub_0067FE80();void sub_0067F930();void sub_00681EE0();
 __forceinline void init(){
  Matrix mat=*DAT_00831690->sub_0067E7E0();
  mat.sub_006618C0();
  if(b4c)mat.sub_006610F0(&m5c,&m50);else mat.sub_00661260(&m5c,&m50);
  sub_00680230();sub_0067F4D0();
 }
 __forceinline void release(){Obj*p=p70;if(p){p->v1();p70=0;}}
};
void Self::sub_00681EE0(){
 if(b68){
  if(b84){
   if(!p70)goto initialize;
   release();b84=false;
  }
  if(!p70){initialize:init();}
  sub_00681670();f44=0;return;
 }
 init();
 DAT_00831684->v62(2);DAT_00831684->v82(0,0,3);sub_0067FE80();sub_0067F930();
 DAT_00831684->v62(1);DAT_00831684->v82(0,0,4);sub_0067FE80();sub_0067F930();
 f44=0;
}

