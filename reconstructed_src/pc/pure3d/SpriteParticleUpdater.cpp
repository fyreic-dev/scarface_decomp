// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/SpriteParticleUpdater.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleUpdater::vfunc_05 (0x006AB1E0, 377 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances element ages, interpolates a weighted curve value for live elements, and invokes their update callbacks.
// ============================================================================
// bin: pc
// va: 0x006AB1E0
// what: Advances element ages, interpolates a weighted curve value for live elements, and invokes their update callbacks.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006AB1E0.cpp --va 0x006AB1E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

extern "C" float DAT_0072F994,DAT_00746614,DAT_007F4AEC;
struct Vec{float x,y,z;};
struct Elem{Vec v;char p0[0x10];float f1c;char p1[6];volatile short weight;char p2[0x10];float f38,f3c;};
struct Curve{char p[0x18];float*values;};
struct Obj{
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual unsigned v19();
char p[0x1b4];Curve*curve;int a,b;Elem**elems;
};
struct Self{char p[0x18];void(__cdecl*s6)(float,int,Obj*,Elem*);void(__cdecl*s7)(float,int,Obj*,Elem*);void(__cdecl*s8)(float,int,float,Obj*,Elem*);void(__cdecl*s9)(float,int,float,Obj*,Elem*,Vec*);void sub_006AB1E0(float,Obj*,unsigned);};
void Self::sub_006AB1E0(float dt,Obj*b,unsigned start){
if(dt>DAT_0072F994){
unsigned n=b->v19();Curve*c=b->curve;
for(unsigned i=start;i<n;++i){
Elem*e=b->elems[i];float&r=*(float*)&start;r=dt;
if(e->f3c>=DAT_0072F994)e->f3c=dt+e->f3c;else {r=dt-e->f3c;e->f3c=r;}
if(e->f3c<e->f38){
float t=e->f3c/e->f38;
float f=t*DAT_00746614;unsigned k=(int)f;float frac=f-(int)k;
Vec v=e->v;
const float*values=c->values;float A=values[k],B=values[k+1];
e->f1c=(A+(B-A)*frac)*e->weight*DAT_007F4AEC;
s6(r,k,b,e);s7(r,k,b,e);s8(r,k,frac,b,e);s9(r,k,frac,b,e,&v);
}
}
}
}

// ============================================================================
// [VERIFIED] pure3d::SpriteParticleUpdater::vfunc_06 (0x006AB360, 209 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances element ages from the supplied start index and invokes four callbacks with the elapsed time and copied position.
// ============================================================================
// bin: pc
// va: 0x006AB360
// what: Advances element ages from the supplied start index and invokes four callbacks with the elapsed time and copied position.
// tool: gpt-6.1-sol
// how: read

struct Elem { float x; float y; float z; char pad[0x3c - 12]; float f3c; };
struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual int v19();
};
struct Ent { char pad[0x1c4]; Elem** arr; };
struct Vec3 { float x; float y; float z; };
typedef void (__cdecl *F3)(float, Obj*, Elem*);
typedef void (__cdecl *F4)(float, Obj*, Elem*, Vec3*);
struct Unk_6AB360 {
    char pad_00[0x8];  /* off 0x0 */
    F3 field_8;        /* off 0x8 */
    F3 field_c;        /* off 0xc */
    F3 field_10;       /* off 0x10 */
    F4 field_14;       /* off 0x14 */
};
extern "C" void __fastcall sub_006AB360(Unk_6AB360* self, void* dummy, float t, Obj* obj, unsigned n) {
    if (!(t > 0.0f)) return;
    unsigned cnt = obj->v19();
    unsigned i = n;
    if (i >= cnt) return;
    do {
        Elem* e = ((Ent*)obj)->arr[i];
        Vec3 out=*(Vec3*)e;
        float f = e->f3c;
        float r=t;
        double nf;
        if (f >= 0.0f) {nf=t+e->f3c;} else {nf=t-e->f3c;r=nf;}
        e->f3c=nf;
        self->field_8(r, obj, e);
        self->field_c(r, obj, e);
        self->field_10(r, obj, e);
        self->field_14(r, obj, e, &out);
    } while (++i < cnt);
}

