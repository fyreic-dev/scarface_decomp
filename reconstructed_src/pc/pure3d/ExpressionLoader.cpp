// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ExpressionLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ExpressionLoader::vfunc_06 (0x0068FDE0, 357 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads a named object with counted float and integer arrays from a stream and outputs the object and a value computed from its name.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068FDE0.cpp --va 0x0068FDE0 --bin pc --match sub_0068FDE0@16
// bin: pc
// what: Loads a named object with counted float and integer arrays from a stream and outputs the object and a value computed from its name.
// va: 0x0068FDE0
// tool: gpt-6.1-sol
// how: read

namespace pure3d { class Entity { public: Entity(); virtual void e0(); int pad[2]; }; }

class Class_68FDE0 : public pure3d::Entity {
public:
    Class_68FDE0() { ints = 0; floats = 0; }
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void vf6(char* name);
    unsigned int count;
    int* ints;
    float* floats;
};

extern "C" int __cdecl sub_006DC230(char* name, int zero);
extern "C" void* OperatorNew_Lib(unsigned);
inline void* operator new(unsigned n){return OperatorNew_Lib(n);}
extern "C" void* OperatorNew(unsigned int);

struct Reader {
    void sub_006EB050(void* buf, unsigned int n, unsigned int size, int flag);
};

#define RD (*(Reader**)(self + 0x284))

extern "C" void __stdcall sub_0068FDE0(Class_68FDE0** out1, int* out2, char* self, int unused)
{
    struct {char pad[3];unsigned char lb;union{unsigned tmp;float fv;int iv;};char name[256];} local;
    Class_68FDE0* obj;
    unsigned int i;
    RD->sub_006EB050(&local.tmp, 1, 4, 1);
    RD->sub_006EB050(&local.lb, 1, 1, 1);
    unsigned int len=local.lb;
    RD->sub_006EB050(local.name, len, 1, 1);
    local.name[len] = 0;
    obj = new Class_68FDE0;
    obj->vf6(local.name);
    RD->sub_006EB050(&local.tmp, 1, 4, 1);
    unsigned count=local.tmp;
    obj->count = count;
    obj->floats = (float*)OperatorNew(count * 4);
    obj->ints = (int*)OperatorNew(obj->count * 4);
    for (i = 0; i < obj->count; i++) {
        RD->sub_006EB050(&local.tmp, 1, 4, 1);
        obj->floats[i]=local.fv;
    }
    for (i = 0; i < obj->count; i++) {
        RD->sub_006EB050(&local.tmp, 1, 4, 1);
        obj->ints[i] = local.iv;
    }
    *out1 = obj;
    *out2 = sub_006DC230(local.name, 0);
}

