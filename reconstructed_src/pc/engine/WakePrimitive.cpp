// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WakePrimitive.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::WakePrimitive::vfunc_07 (0x0047AAA0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the constant 0x80000.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0047AAA0.cpp --va 0x0047AAA0 --bin pc --match sub_0047AAA0
// bin: pc
// va: 0x0047AAA0
// what: Returns the constant 0x80000.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

int __cdecl sub_0047AAA0()
{
    return 0x80000;
}

// ============================================================================
// [VERIFIED] renderer::WakePrimitive::vfunc_08 (0x0047AB90, 372 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Renders 156 indexed triangles at a shared height with per-vertex alpha and texture coordinates when enabled and a resource is present.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0047AB90.cpp --va 0x0047AB90 --bin pc --match sub_0047AB90@Self
// bin: pc
// what: Renders 156 indexed triangles at a shared height with per-vertex alpha and texture coordinates when enabled and a resource is present.
// va: 0x0047AB90
// tool: floor-recovery
// how: read

struct UV {float u,v;};
struct Vec {float x,y,z;Vec(float a,float b,float c):x(a),y(b),z(c){} void set(float a,float b,float c){x=a;y=b;z=c;}};
struct Stream {
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();
virtual void emit(const Vec*,unsigned,const UV*);
};
struct Renderer {
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();
virtual Stream* begin(void*,int,int,int,int);
virtual void end(Stream*);
};
extern "C" Renderer* DAT_00831684;
inline Stream* begin(void* obj){return DAT_00831684->begin(obj,0,0x2021,0x1d4,0);}
struct Res {char pad[12];void* obj;};
struct Self {
char pad[0x498];float x[120],z[120];unsigned char alpha[120];UV uv[120];unsigned char idx[468];Res* res;char pade68[0x24];float y;unsigned char flags;
void sub_0047AB90();
};
void Self::sub_0047AB90(){
if(!(flags&2)||!res)return;
Stream* s=begin(res->obj);
for(int t=0;t<156;++t){
unsigned i=idx[t*3],j=idx[t*3+1],k=idx[t*3+2];
unsigned ci=(unsigned(alpha[i])<<24)|0xffffff,cj=(unsigned(alpha[j])<<24)|0xffffff,ck=(unsigned(alpha[k])<<24)|0xffffff;
Vec v(x[i],y,z[i]);s->emit(&v,ci,&uv[i]);
v.set(x[j],y,z[j]);s->emit(&v,cj,&uv[j]);
v.set(x[k],y,z[k]);s->emit(&v,ck,&uv[k]);
}
DAT_00831684->end(s);
}

// ============================================================================
// [VERIFIED] renderer::WakePrimitive::vfunc_03 (0x0047B040, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::WakePrimitive::vfunc_03 (0x0047B040, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0047AB20(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class WakePrimitive
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual WakePrimitive* vfunc_03(int a1);
};

WakePrimitive* WakePrimitive::vfunc_03(int a1)
{
    sub_0047AB20();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

