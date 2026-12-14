// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Polygon.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 5 functions matched (40.00%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::frontend::Polygon::vfunc_13 (0x00674860, 312 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Computes integer horizontal and vertical minima and maxima from stored points offset by two queried coordinates.
// ============================================================================
// bin: pc
// va: 0x00674860
// what: Computes integer horizontal and vertical minima and maxima from stored points offset by two queried coordinates.
// tool: gpt-6.1-sol
// how: read

class C {
public:
float sub_00673700();
float sub_00673710();
void sub_00674860(int*,int*,int*,int*);
char pad[0x34]; float xy[8]; signed char count;
};
void C::sub_00674860(int* a,int* b,int* c,int* d) {
*b=0x7fffffff;
*a=0x7fffffff;
*d=(-2147483647-1);
*c=(-2147483647-1);
for(int i=0;i<count;i++) {
int x=(int)sub_00673700()+(int)xy[i*2];
int y=(int)sub_00673710()+(int)xy[i*2+1];
*a=x<*a?x:*a;
*c=x>*c?x:*c;
*b=y<*b?y:*b;
*d=y>*d?y:*d;
}
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Polygon::vfunc_03 (0x00674A40, 90 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Decrements the shared user count, releasing the shared object at zero, and frees this object when asked.
// ============================================================================
// bin: pc
// va: 0x00674A40
// what: Decrements the shared user count, releasing the shared object at zero, and frees this object when asked.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
struct Unk_00674A40 {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_00769524[];
extern "C" int DAT_00831AB4;
extern "C" Unk_00674A40 *DAT_00831AB8;
extern "C" void __cdecl sub_006E9810(int);

class Class_00674A40 {
  public:
    Class_00674A40 *sub_00674A40(int arg0);
    void sub_006735D0();
    int m_Field00; /* off 0x0 */
};

Class_00674A40 *Class_00674A40::sub_00674A40(int arg0) {
    m_Field00 = (int)DAT_00769524;
    DAT_00831AB4--;
    if (DAT_00831AB4 <= 0 && DAT_00831AB8 != 0) {
        DAT_00831AB8->vfunc_01();
        DAT_00831AB8 = 0;
        DAT_00831AB4 = 0;
    }
    sub_006735D0();
    if (arg0 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

