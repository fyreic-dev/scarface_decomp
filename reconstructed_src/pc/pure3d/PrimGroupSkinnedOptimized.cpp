// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/PrimGroupSkinnedOptimized.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::PrimGroupSkinnedOptimized::vfunc_05 (0x006A4DE0, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A4DE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A4DE0.cpp --va 0x006A4DE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@PrimGroupSkinnedOptimized@pure3d@@|vfunc_05@PrimGroupSkinnedOptimized@pure3d@' --size 31

// Same machine code as pure3d::PrimGroupSkinnedOptimized::vfunc_05 (0x00293060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PrimGroupSkinnedOptimized::vfunc_05 (0x006A4DE0, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_006A4D10(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class PrimGroupSkinnedOptimized {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int PrimGroupSkinnedOptimized::vfunc_05() {
    int value;

    value = sub_006E97D0(88);
    if (value) {
        return ((Object *)value)->sub_006A4D10((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::PrimGroupSkinnedOptimized::vfunc_08 (0x006A4E00, 195 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Submits indexed records and their indices to a render interface, applies the shader identifier and mode, and completes the batch.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A4E00.cpp --va 0x006A4E00 --bin pc --match sub_006A4E00@Obj
// bin: pc
// what: Submits indexed records and their indices to a render interface, applies the shader identifier and mode, and completes the batch.
// va: 0x006A4E00
// tool: gpt-6.1-sol
// how: read

struct Rec {char pad[60];int index;};
template<class T> struct Vec {T*begin;T*end;T*cap;unsigned size()const{return end-begin;}T& operator[](unsigned i){return begin[i];}};
template<class T> struct Store {char pad[8];Vec<T> values;Vec<T>& Get(){return values;}};
struct Face {
 virtual void f0();virtual void f1();virtual void f2();virtual void f3();
 virtual void f4(unsigned);virtual void f5(unsigned,Rec*);virtual void f6(int,int);virtual void f7(unsigned,int*);
};
struct Manager {Face* sub_0067E810();};
extern "C" Manager* DAT_00831690;
struct Shader {char pad[12];int id;};
struct Obj {char pad[0x38];Shader*shader;char pad3c[16];int mode;Store<Rec>*records;Store<unsigned>*indices;void sub_006A4E00();};
void Obj::sub_006A4E00() {
 int out[25];
 Face*face=DAT_00831690->sub_0067E810();
 face->f2();
 unsigned n=indices->Get().size();
 face->f4(n);
 for(unsigned i=0;i<n;++i) {
   face->f5(i,&records->Get()[indices->Get()[i]]);
   out[i]=records->Get()[indices->Get()[i]].index;
 }
 face->f7(n,out);
 face->f6(shader?shader->id:0,mode);
 face->f3();
}

// ============================================================================
// [VERIFIED] pure3d::PrimGroupSkinnedOptimized::vfunc_03 (0x006A6020, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PrimGroupSkinnedOptimized::vfunc_03 (0x006A6020, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006A4D80(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class PrimGroupSkinnedOptimized
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual PrimGroupSkinnedOptimized* vfunc_03(int a1);
};

PrimGroupSkinnedOptimized* PrimGroupSkinnedOptimized::vfunc_03(int a1)
{
    sub_006A4D80();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

