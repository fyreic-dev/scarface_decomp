// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dVertexFadeShader.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_04 (0x00709470, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dVehicleShader::vfunc_04 (0x002829C0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00709470
// what: Returns the address of a fixed block in the game's data.
// tool: Claude Fable 5.2 (look-alike of 0x0004A760, names and addresses swapped)
// pure3d::d3dVertexFadeShader::vfunc_04 (0x00709470, 6 bytes)
extern "C" char DAT_007FC9FC[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04();
};

void* d3dVertexFadeShader::vfunc_04()
{
    return DAT_007FC9FC;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_24 (0x007094B0, 20 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007094B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_007094B0.cpp --va 0x007094B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_24@d3dVertexFadeShader@pure3d@@|vfunc_24@d3dVertexFadeShader@pure3d@' --size 20

// origin-what:
// origin-tool: the portal's starter code (no AI)

// pure3d::d3dVertexFadeShader::vfunc_24 (PC 0x007094B0, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007680A8[];
extern "C" char DAT_007680BC[];

namespace pure3d {

class d3dVertexFadeShader {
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
    virtual int vfunc_24();
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

int d3dVertexFadeShader::vfunc_24() {
    int value;

    value = (int)DAT_007680A8;
    if (!m_Field80) {
        value = (int)DAT_007680BC;
    }
    return value;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_16 (0x007099F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVertexFadeShader::vfunc_16 (0x007099F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FCAF8[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_16();
};

void* d3dVertexFadeShader::vfunc_16()
{
    return DAT_007FCAF8;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_17 (0x00709A00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVertexFadeShader::vfunc_17 (0x00709A00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FCA50[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_17();
};

void* d3dVertexFadeShader::vfunc_17()
{
    return DAT_007FCA50;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_18 (0x00709A10, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVertexFadeShader::vfunc_18 (0x00709A10, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FCB70[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_18();
};

void* d3dVertexFadeShader::vfunc_18()
{
    return DAT_007FCB70;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_19 (0x00709A20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVertexFadeShader::vfunc_19 (0x00709A20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FCB28[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_19();
};

void* d3dVertexFadeShader::vfunc_19()
{
    return DAT_007FCB28;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_15 (0x00709A30, 629 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Applies cached rendering, texture, sampler, shader, and alpha-test state, then uploads two constant vectors.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00709A30.cpp --va 0x00709A30 --bin pc --match sub_00709A30@Obj
// bin: pc
// what: Applies cached rendering, texture, sampler, shader, and alpha-test state, then uploads two constant vectors.
// va: 0x00709A30
// tool: gpt-6.1-sol
// how: read

struct Device{virtual void __stdcall f0();virtual void __stdcall f1();virtual void __stdcall f2();virtual void __stdcall f3();virtual void __stdcall f4();virtual void __stdcall f5();virtual void __stdcall f6();virtual void __stdcall f7();virtual void __stdcall f8();virtual void __stdcall f9();virtual void __stdcall f10();virtual void __stdcall f11();virtual void __stdcall f12();virtual void __stdcall f13();virtual void __stdcall f14();virtual void __stdcall f15();virtual void __stdcall f16();virtual void __stdcall f17();virtual void __stdcall f18();virtual void __stdcall f19();virtual void __stdcall f20();virtual void __stdcall f21();virtual void __stdcall f22();virtual void __stdcall f23();virtual void __stdcall f24();virtual void __stdcall f25();virtual void __stdcall f26();virtual void __stdcall f27();virtual void __stdcall f28();virtual void __stdcall f29();virtual void __stdcall f30();virtual void __stdcall f31();virtual void __stdcall f32();virtual void __stdcall f33();virtual void __stdcall f34();virtual void __stdcall f35();virtual void __stdcall f36();virtual void __stdcall f37();virtual void __stdcall f38();virtual void __stdcall f39();virtual void __stdcall f40();virtual void __stdcall f41();virtual void __stdcall f42();virtual void __stdcall f43();virtual void __stdcall f44();virtual void __stdcall f45();virtual void __stdcall f46();virtual void __stdcall f47();virtual void __stdcall f48();virtual void __stdcall f49();virtual void __stdcall f50();virtual void __stdcall f51();virtual void __stdcall f52();virtual void __stdcall f53();virtual void __stdcall f54();virtual void __stdcall f55();virtual void __stdcall f56();virtual void __stdcall State(int,unsigned);virtual void __stdcall f58();virtual void __stdcall f59();virtual void __stdcall f60();virtual void __stdcall f61();virtual void __stdcall f62();virtual void __stdcall f63();virtual void __stdcall f64();virtual void __stdcall Texture(int,void*);virtual void __stdcall f66();virtual void __stdcall Sampler(int,int,unsigned);virtual void __stdcall f68();virtual void __stdcall f69();virtual void __stdcall f70();virtual void __stdcall f71();virtual void __stdcall f72();virtual void __stdcall f73();virtual void __stdcall f74();virtual void __stdcall f75();virtual void __stdcall f76();virtual void __stdcall f77();virtual void __stdcall f78();virtual void __stdcall f79();virtual void __stdcall f80();virtual void __stdcall f81();virtual void __stdcall f82();virtual void __stdcall f83();virtual void __stdcall f84();virtual void __stdcall f85();virtual void __stdcall f86();virtual void __stdcall f87();virtual void __stdcall f88();virtual void __stdcall f89();virtual void __stdcall f90();virtual void __stdcall f91();virtual void __stdcall f92();virtual void __stdcall f93();virtual void __stdcall Constants(int,const float*,int);virtual void __stdcall f95();virtual void __stdcall f96();virtual void __stdcall f97();virtual void __stdcall f98();virtual void __stdcall f99();virtual void __stdcall f100();virtual void __stdcall f101();virtual void __stdcall f102();virtual void __stdcall f103();virtual void __stdcall f104();virtual void __stdcall f105();virtual void __stdcall f106();virtual void __stdcall Shader(void*);};
struct Tex{virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void f10();virtual void f11();virtual void f12();virtual void f13();virtual void f14();virtual void f15();virtual void f16();virtual void f17();virtual void f18();virtual void f19();virtual void f20();virtual void Bind(int);};
extern "C" unsigned DAT_007EC924[],DAT_007EC918,DAT_007EC85C,DAT_007EC860,DAT_007EC864;
extern "C" unsigned char DAT_00830A37,DAT_008315AC,DAT_007EC858;
extern "C" void* DAT_008315FC;extern "C" void* DAT_008315F8;
extern "C" float DAT_007FCA4C;extern "C" const float DAT_00763FFC;
struct Cache{
 int pad0;Device* dev;Tex* tex[4];char pad18[0x30];unsigned mode;char pad4c[0x10];unsigned char enabled;char pad5d[3];int compare;unsigned sam[5],other[5];char pad8c[0x8c];int alpha;void* volatile shader;
 __forceinline void Shader(){dev->Shader(shader);}
 void sub_0065B2A0(unsigned char,unsigned char,void*,unsigned char);
 __forceinline void Mode(unsigned m){if(m!=mode){mode=m;dev->State(9,DAT_007EC924[m]);}}
 void sub_0065B340(unsigned char,unsigned,unsigned,unsigned);
 __forceinline void Clear(int i){if(tex[i]){tex[i]=0;dev->Texture(i,0);}}
 __forceinline void SetTex(Tex* t){if(t!=tex[0]){tex[0]=t;if(t)t->Bind(0);else dev->Texture(0,0);}
 Clear(1);Clear(2);Clear(3);}
 __forceinline void Sam(int unit){if(sam[unit]!=1){sam[unit]=1;dev->Sampler(unit,1,1);}if(other[unit]!=1){other[unit]=1;dev->Sampler(unit,4,sam[unit]);}}
};
struct Link{char pad[0x10];Device* dev;};
struct Context{char pad[0x21c];Link* link;};
struct Obj{char pad0[0x10];Context* ctx;Cache* cache;char pad18[0x30];unsigned char flag;char pad49[3];unsigned mode;char data[0x2c];unsigned char flag7c;char pad7d[3];Tex* tex;
 void sub_0065B510(int,int);void sub_00709A30(int);
};
void Obj::sub_00709A30(int unused){
 int unit=0;
 cache->Mode(mode);
 cache->sub_0065B2A0(flag,flag7c,data,DAT_00830A37);
 Device* device=ctx->link->dev;
 if(tex){sub_0065B510(0,0);unit=1;}
 Tex* current=tex;Cache* c=cache;
 c->SetTex(current);
 c->Sam(unit);
 c=cache;void* shader=DAT_008315FC;if(unit)shader=DAT_008315F8;c->shader=shader;c->Shader();
 c=cache;if(DAT_008315AC){DAT_008315AC=0;c->dev->State(29,0);}
 cache->sub_0065B340(DAT_007EC858,DAT_007EC85C,DAT_007EC860,DAT_007EC864);
 c=cache;
 if(c->enabled!=1){c->enabled=1;c->dev->State(15,1);}
 if(c->enabled){if(c->compare!=5){c->compare=5;c->dev->State(25,DAT_007EC918);}}
 if(c->enabled){if(c->alpha!=20){c->alpha=20;c->dev->State(24,20);}}
 float first[4]={0,0.5f,1.0f,1000.0f};
 device->Constants(0,first,1);
 float second[4]={200.0f,250.0f,DAT_00763FFC/DAT_007FCA4C,0.1f};
 device->Constants(74,second,1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_25 (0x00709FA0, 66 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs two update operations, selects one of two global values from a flag and stores and forwards it to the linked object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00709FA0.cpp --va 0x00709FA0 --bin pc --match sub_00709FA0@O
// bin: pc
// what: Runs two update operations, selects one of two global values from a flag and stores and forwards it to the linked object.
// va: 0x00709FA0
// tool: gpt-6.1-sol
// how: read

class B {public:
virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void f6();
virtual void f7();
virtual void f8();
virtual void f9();
virtual void f10();
virtual void f11();
virtual void f12();
virtual void f13();
virtual void f14();
virtual void f15();
virtual void f16();
virtual void f17();
virtual void f18();
virtual void f19();
virtual void f20();
virtual void f21();
virtual void f22();
virtual void f23();
virtual void f24();
virtual void f25();
virtual void f26();
virtual void f27();
virtual void f28();
virtual void f29();
virtual void f30();
virtual void f31();
virtual void f32();
virtual void f33();
virtual void f34();
virtual void f35();
virtual void f36();
virtual void f37();
virtual void f38();
virtual void f39();
virtual void f40();
virtual void f41();
virtual void f42();
virtual void f43();
virtual void f44();
virtual void f45();
virtual void f46();
virtual void f47();
virtual void f48();
virtual void f49();
virtual void f50();
virtual void f51();
virtual void f52();
virtual void f53();
virtual void f54();
virtual void f55();
virtual void f56();
virtual void f57();
virtual void f58();
virtual void f59();
virtual void f60();
virtual void f61();
virtual void f62();
virtual void f63();
virtual void f64();
virtual void f65();
virtual void f66();
virtual void f67();
virtual void f68();
virtual void f69();
virtual void f70();
virtual void f71();
virtual void f72();
virtual void f73();
virtual void f74();
virtual void f75();
virtual void f76();
virtual void f77();
virtual void f78();
virtual void f79();
virtual void f80();
virtual void f81();
virtual void f82();
virtual void f83();
virtual void f84();
virtual void f85();
virtual void f86();
virtual void f87();
virtual void f88();
virtual void f89();
virtual void f90();
virtual void f91();
virtual void f92();
virtual void f93();
virtual void f94();
virtual void f95();
virtual void f96();
virtual void f97();
virtual void f98();
virtual void f99();
virtual void f100();
virtual void f101();
virtual void f102();
virtual void f103();
virtual void f104();
virtual void f105();
virtual void f106();
virtual void __stdcall set(void*);
};
struct A{int pad;B* b;char gap[0x114];void*volatile val;void set(void*g){val=g;b->set(val);}};
extern "C" {extern void* DAT_008315FC;extern void* DAT_008315F8;}
class O{public:char pad[0x14];A* a;char gap[0x68];int flag;void sub_007094D0();void sub_00709CB0();void sub_00709FA0();};
void O::sub_00709FA0(){sub_007094D0();sub_00709CB0();if(!flag)a->set(DAT_008315FC);else a->set(DAT_008315F8);}

