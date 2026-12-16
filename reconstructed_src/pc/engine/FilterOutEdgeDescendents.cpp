// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FilterOutEdgeDescendents.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FilterOutEdgeDescendents::vfunc_00 (0x0051F720, 295 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks that an object lies on the allowed side of a direction and avoids rejection by two repeatedly adjusted vectors.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0051F720.cpp --va 0x0051F720 --bin pc --match sub_0051F720@Class_0051F720
// bin: pc
// what: Checks that an object lies on the allowed side of a direction and avoids rejection by two repeatedly adjusted vectors.
// va: 0x0051F720
// tool: gpt-6.1-sol
// how: read

struct Obj;

struct Vec4 {
    float x, y, z, w;
    bool sub_0051A3E0(Obj* arg);
    Vec4* sub_0051A530(Vec4* out, int zero);
    Vec4* sub_0051A590(Vec4* out);
};

struct Obj {
    Vec4* sub_0051A620();
};

extern "C" float DAT_0072F994;
struct V3{float x,y,z;V3(float a,float b,float c):x(a),y(b),z(c){} V3 operator-(const V3&o)const{return V3(x-o.x,y-o.y,z-o.z);}float dot(const V3&o)const{return z*o.z+y*o.y+x*o.x;} };

struct Class_0051F720 {
    char pad[4];
    Vec4* a;      // +4
    int count;    // +8
    char* xf;     // +0xc
    bool sub_0051F720(Obj* arg);
};

bool Class_0051F720::sub_0051F720(Obj* arg) {
    bool ret = false;
    float* pos = (float*)(xf + 0x64);
    Vec4* r = arg->sub_0051A620();
    V3 delta=*(V3*)r-*(V3*)pos;
    float* dir=(float*)(xf+0x54);
    float dot=delta.dot(*(V3*)dir);
    if(dot>=DAT_0072F994) {
        Vec4 first = *a;
        ret = true;
        Vec4 second = *a;
        int n = count + 1;
        while (n != 0) {
            --n;
            if (first.sub_0051A3E0(arg)) return false;
            if (second.sub_0051A3E0(arg)) return false;
            Vec4 tmp1;
            Vec4* p1 = first.sub_0051A530(&tmp1, 0);
            first = *p1;
            Vec4 tmp2;
            Vec4* p2 = second.sub_0051A590(&tmp2);
            second = *p2;
        }
    }
    return ret;
}

