// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TraceFireRenderable.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::TraceFireRenderable::vfunc_09 (0x00478430, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Adds a scaled input float to the leading float of each 76-byte record whose value is below the configured threshold.
// ============================================================================
// bin: pc
// va: 0x00478430
// what: Adds a scaled input float to the leading float of each 76-byte record whose value is below the configured threshold.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_0073C458;
extern "C" float DAT_00763FFC;

struct Unk_00478430 {
    float unk00;       /* off 0x0 */
    char pad_04[0x48]; /* off 0x4 */
};
struct Unk_00478430_2 {
    char pad_00[0x8]; /* off 0x0 */
    float unk08;      /* off 0x8 */
};

class Class_00478430 {
  public:
    void sub_00478430(int a1);
    char pad_00[0x84]; /* off 0x0 */
    int unk84;         /* off 0x84 */
    int unk88;         /* off 0x88 */
};

void Class_00478430::sub_00478430(int a1) {
    int index, arg, offset, slot;

    index = 0;
    if (unk88 > 0) {
        arg = a1;
        offset = 0;
        do {
            slot = offset + unk84;
            if (((Unk_00478430 *)(offset + unk84))->unk00 < DAT_00763FFC) {
                if (!(((Unk_00478430 *)slot)->unk00 >= DAT_00763FFC)) {
                    double v = ((Unk_00478430_2 *)arg)->unk08;
                    v *= DAT_0073C458;
                    ((Unk_00478430 *)slot)->unk00 = (float)(v + ((Unk_00478430 *)slot)->unk00);
                }
            }
            index += 1;
            offset += 76;
        } while (index < unk88);
    }
}

// ============================================================================
// [VERIFIED] renderer::TraceFireRenderable::vfunc_03 (0x00478540, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::TraceFireRenderable::vfunc_03 (0x00478540, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004783A0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class TraceFireRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual TraceFireRenderable* vfunc_03(int a1);
};

TraceFireRenderable* TraceFireRenderable::vfunc_03(int a1)
{
    sub_004783A0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::TraceFireRenderable::vfunc_11 (0x00478560, 442 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Draws entries below a float threshold, applying entry and part transforms and setting each material's value before rendering.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00478560.cpp --va 0x00478560 --bin pc --match sub_00478560@Self
// bin: pc
// what: Draws entries below a float threshold, applying entry and part transforms and setting each material's value before rendering.
// va: 0x00478560
// tool: gpt-6.1-sol
// how: read

namespace math{struct Matrix{float m[16];void sub_006608C0();Matrix(){sub_006608C0();}};}
struct Vec3{float x,y,z;};
struct Render{virtual void p0();virtual void p1();virtual void p2();virtual void p3();virtual void p4();virtual void p5();virtual void p6();virtual void p7();virtual void p8();virtual void p9();virtual void p10();virtual void p11();virtual void p12();virtual void p13();virtual void p14();virtual void p15();virtual void p16();virtual void begin(int);virtual void end(int);virtual void matrix(int,const math::Matrix*);};
struct Material{virtual void p0();virtual void p1();virtual void p2();virtual void p3();virtual void p4();virtual void p5();virtual void p6();virtual void p7();virtual void render();virtual void q0();virtual void q1();virtual void q2();virtual void q3();virtual void q4();virtual void set(float);};
struct Item{Material*mat;int a,b,c;};
struct Group{char pad[0x44];Item*begin,*end;};
struct Record{Group*group;unsigned short index,unused;};
struct Data{char pad[8];unsigned char count;char p9[15];unsigned char*indices;char p1c[8];Record*records;};
struct sub_00661150{char pad[0x10];math::Matrix*matrices;};
struct Model{virtual void p0();virtual void p1();virtual void p2();virtual void p3();virtual void p4();virtual void p5();virtual void p6();virtual void p7();virtual void p8();virtual void p9();virtual void draw(int,int);virtual void p11();virtual void p12();virtual sub_00661150*get();virtual void q0();virtual void q1();virtual void q2();virtual void q3();virtual void set(float);char pad[0x40];Data*data;};
struct Camera{virtual void p0();virtual void p1();virtual void p2();virtual void p3();virtual void p4();virtual void p5();virtual void p6();virtual void p7();virtual void p8();virtual void p9();virtual void p10();virtual void p11();virtual void p12();virtual void p13();virtual void p14();virtual void p15();virtual void p16();virtual void p17();virtual void p18();virtual void p19();virtual void p20();virtual void p21();virtual void p22();virtual void p23();virtual void get(Vec3*);};
struct Entry{float value;math::Matrix matrix;int unused;Model*model;Data*getData(){return model->data;}};
extern "C" Render**DAT_00831688;extern "C" float DAT_00763FFC;
struct Unk_00478560_2 {
 volatile unsigned unk00; /* off 0x0 */
};
struct Self{char pad[0x84];Entry*entries;int count;Camera*sub_00461AD0();void sub_00478560();};
void Self::sub_00478560(){
 Vec3 pos;sub_00461AD0()->get(&pos);
 for(int i=0;i<count;++i){
  if(entries[i].value<DAT_00763FFC){
   (*DAT_00831688)->begin(0);math::Matrix m;m=entries[i].matrix;(*DAT_00831688)->matrix(0,&m);
   float value=entries[i].value;
   Data*d=entries[i].getData();sub_00661150*t=entries[i].model->get();
   unsigned short n=d->count;
   if(n>0){unsigned j=0;Unk_00478560_2 *jv=(Unk_00478560_2*)&j;unsigned remaining=n;do{
    Record*r=&d->records[d->indices[jv->unk00]];Group*g=r->group;
    (*DAT_00831688)->matrix(0,&t->matrices[r->index]);
    int len=g->end-g->begin;
    for(int k=0;k<len;++k){Material*mat=g->begin[k].mat;mat->set(value);mat->render();}
    ++j;
   }while(--remaining);}
   entries[i].model->set(0.9f);entries[i].model->draw(0,0);(*DAT_00831688)->end(0);
  }
 }
}

