// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MovieFlowClient.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MovieFlowClient::vfunc_03 (0x0043D7E0, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0043D7E0.cpp --va 0x0043D7E0 --bin pc --match 'vfunc_03@MovieFlowClient@@|vfunc_03@MovieFlowClient@'
// bin: pc
// va: 0x0043D7E0
// unit: byte twin of xb 0x00028920 (MovieFlowClient::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// MovieFlowClient::vfunc_03 (0x00028920, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0049A940(int);

class MovieFlowClient
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int a1, int a2);
};

int MovieFlowClient::vfunc_03(int a1, int a2)
{
    sub_0049A940(3);
    return 1;
}

// ============================================================================
// [VERIFIED] MovieFlowClient::vfunc_00 (0x0043D9B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MovieFlowClient::vfunc_00 (0x0043D9B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0043D730(void);
extern "C" void __cdecl sub_0043CE70(int);

class MovieFlowClient
{
public:
    virtual MovieFlowClient* vfunc_00(int a1);
};

MovieFlowClient* MovieFlowClient::vfunc_00(int a1)
{
    sub_0043D730();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MovieFlowClient::vfunc_02 (0x0043D9D0, 841 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances media playback through opening, script execution, input skipping, volume fading, resource cleanup, and a completion callback.
// ============================================================================
// bin: pc
// va: 0x0043D9D0
// what: Advances media playback through opening, script execution, input skipping, volume fading, resource cleanup, and a completion callback.
// tool: gpt-6.2-sol
// how: read

extern "C" unsigned char DAT_0080ECE8,DAT_0080F868;
extern "C" unsigned char DAT_0080ECF1;
extern "C" float DAT_007644EC,DAT_0072F994,DAT_00730C8C;
extern "C" char DAT_00736344[],DAT_00774210[],DAT_0072FC64[];
extern "C" __declspec(dllimport) char* __cdecl strstr(const char*,const char*);
extern "C" void sub_005E1BB0(...);
extern "C" float sub_0042DB40(int);
extern "C" void sub_0067B9F0();
extern "C" void sub_00700F70();
extern "C" int sub_004BC1A0();
extern "C" void sub_004F2510(int);
extern "C" void sub_004F3940(int,int,int,int);
extern "C" bool sub_004F1D60();
extern "C" void sub_004BCFB0();
extern "C" void sub_00464E00(int,int);
extern "C" void sub_006DE9B0(char*,const char*,unsigned);
namespace Con{const char* evaluate(const char*,bool,bool,bool,int);}
struct Dispatcher {void sub_00436610(int);};
extern "C" Dispatcher* DAT_0080AC04;
struct Media{virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void openA(const char*,const char*,int,float);
virtual void openB(const char*,int,int,float);
virtual void v8();
virtual void v9();
virtual void v10();
virtual void volume(float);
virtual void v12();
virtual int status();};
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
virtual void v62();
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
virtual void v82();
virtual void v83();
virtual void v84();
virtual void v85();
virtual void v86();
virtual void v87();
virtual void v88();
virtual void v89();
virtual void v90();
virtual void v91();
virtual void v92();
virtual void v93();
virtual void v94();
virtual void v95();
virtual void v96();
virtual void v97();
virtual void v98();
virtual void v99();
virtual void v100();
virtual void v101();
virtual void v102();
virtual void show(bool);};
extern "C" Renderer* DAT_00831684;
struct Resource {virtual void v0();virtual void release();};
struct Obj {int pad0,id;void(__cdecl*callback)(void*);void* callbackArg;Media*media;const char** files;float* speeds;unsigned index,last;char pad24[4];char script[64];bool done;char pad69[7];Resource* r70,*r74;int state;int pad7c;float volume;bool fading;void sub_0043D9D0(int,int,int);};
void Obj::sub_0043D9D0(int,int,int){
 if(DAT_0080ECE8) goto dispatch;
 if(DAT_0080F868){
 dispatch:
  const int current=id;
  Dispatcher* dispatcher=DAT_0080AC04;
  return dispatcher->sub_00436610(current);
 }
 sub_005E1BB0(2);
 bool edge=false;
 if(!DAT_0080ECF1){if(sub_0042DB40(1)>DAT_007644EC){edge=true;DAT_0080ECF1=true;}}
 else if(sub_0042DB40(1)<=DAT_007644EC)DAT_0080ECF1=false;
 if(state==0){
 if(edge)state=4;
 else{
 sub_0067B9F0();float speed=1.2121212482452393f;
 if(speeds&&speeds[index]>DAT_0072F994)speed=speeds[index];
 if(strstr(files[index],DAT_00736344))media->openA(files[index],DAT_00774210,0,speed);
 else media->openB(files[index],0,0,speed);
 ++state;
 }
 }
 if(state==1){
 sub_00700F70();
 if(edge)state=3;
 else if(media->status()!=1){
 if(media->status()==3){
 if(!done &&script &&script[0]){Con::evaluate(script,0,0,0,-1);done=true;}
 if(sub_004BC1A0()==2){
 sub_004F2510(0);volume=1;media->volume(1);media->v9();DAT_00831684->show(false);++state;
 }
 }else state=3;
 }
 }
 if(state==2){
 if(edge){
  if(fading)goto fade;
  DAT_00831684->show(true);
  sub_004F3940(0,0,0,1);
  fading=true;
 }
 if(fading){
 fade:
  if(sub_004F1D60()){state++;fading=false;}
 }
 if(fading){
  volume-=DAT_00730C8C;
  if(volume<DAT_0072F994)volume=0;
  media->volume(volume);
 }
 unsigned int status=media->status();
 if(status!=4&&status!=3){
 if(!fading){DAT_00831684->show(true);sub_004F3940(0,0,0,1);}
 state += 1;fading=false;
 }
 }
 if(state==3){media->v8();++state;}
 if(state==4){
 sub_00700F70();
 if(media->status()==0){
 ++index;sub_006DE9B0(script,DAT_0072FC64,64);done=false;sub_004BCFB0();
 if(index<=last)state=0;
 else{r74->release();r74=0;media->v1();media=0;r70->release();state++;r70=0;}
 }
 }
 if(state==5){
 sub_00464E00(1,1);DAT_0080AC04->sub_00436610(id);
 if(callback){callback(callbackArg);callback=0;callbackArg=0;}state=0;
 }
 sub_005E1BB0();
}

// ============================================================================
// [VERIFIED] MovieFlowClient::vfunc_01 (0x0043DD90, 239 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes three objects in stages, connects them and resets the state on completion.
// ============================================================================
// bin: pc
// va: 0x0043DD90
// what: Initializes three objects in stages, connects them and resets the state on completion.
// how: read
// tool: gpt-6.1-sol
extern "C" unsigned char DAT_0080ECE8,DAT_0080F868;
extern "C" void __cdecl sub_00464E00(int,int);
extern "C" void __cdecl sub_0049A910(int);
struct Desc{int first;int other[7];};
struct Item{
 virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4(Item*,Item*,Desc*);
 Item* sub_0043DD20();
};
extern "C" Item* __cdecl sub_00700F80(int);
extern "C" Item* __cdecl sub_00700F90(int);
extern "C" Item* __cdecl sub_0043CE20(int,int);
struct Obj{
 char p[0x10];Item* a;char p14[0x5c];Item*c,*b;int state;
 int sub_0043DD90(int,int);
};
int Obj::sub_0043DD90(int,int){
 if(DAT_0080ECE8||DAT_0080F868)return 1;
 if(!state){sub_00464E00(1,0);sub_00464E00(0,0);sub_00464E00(2,1);sub_0049A910(3);++state;}
 if(state==1)state=2;
 if(state==2){
  a=sub_00700F80(0);b=sub_00700F90(0);
  Item*t=sub_0043CE20(12,0);c=t?t->sub_0043DD20():0;
  Desc desc;desc.first=0;
  a->f0();b->f0();c->f0();a->f4(c,b,&desc);++state;
 }
 if(state==3){state=0;return 1;}return 2;
}

