// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtHardwareSkinning.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtHardwareSkinning::vfunc_01 (0x0064DB80, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtHardwareSkinning::vfunc_01 (Proto 0x00237000), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtHardwareSkinning::vfunc_01 (Proto 0x0064DB80, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dExtHardwareSkinning
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
};

int d3dExtHardwareSkinning::vfunc_01(int a1)
{
    return 25;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtHardwareSkinning::vfunc_05 (0x0064DB90, 115 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Builds a small descriptor from a matrix slot and a stored value, then calls a virtual function on a child with it.
// ============================================================================
// bin: pc
// va: 0x0064DB90
// what: Builds a small descriptor from a matrix slot and a stored value, then calls a virtual function on a child with it.
// how: read
// tool: glm
// v1.00 pure3d::d3dExtHardwareSkinning::vfunc_05 (sub_0064DB90)
typedef void (__stdcall *Fn178)(void* self, int a, void* b, int c);

struct VT178 {
    char pad[0x178];
    Fn178 f;
};

class RBase {                       // this->m4 class
public:
    virtual void vslot0();  virtual void vslot1();  virtual void vslot2();  virtual void vslot3();
    virtual void vslot4();  virtual void vslot5();  virtual void vslot6();  virtual void vslot7();
    virtual void vslot8();  virtual void vslot9();  virtual void vslot10(); virtual void vslot11();
    virtual void vslot12(); virtual void vslot13(); virtual void vslot14(); virtual void vslot15();
    virtual void vslot16(); virtual void vslot17(); virtual void vslot18(); virtual void vslot19();
    virtual void* vfunc50(int x);   // vtable slot 0x50/4 = 20
    char pad[0x218];
    void* f21c;                     // +0x21c
};

class T5 {
public:
    char pad[0x10];
    void* m10;                      // +0x10
};

class AB {                          // 0x40-byte POD with methods
public:
    char data[0x40];
    void sub_006614D0(int a, void* b);
    void sub_00660F00();
};

namespace pure3d {
    class d3dExtHardwareSkinning {
    public:
        RBase* m4;                  // +4 (after vptr)
        virtual void vfunc_05(int a0, int a1);
    };
}

void pure3d::d3dExtHardwareSkinning::vfunc_05(int a0, int a1) {
    AB b;
    b.sub_006614D0(a1, m4->vfunc50(0));
    T5* t = (T5*)m4->f21c;
    void* e = t->m10;
    AB a = b;
    a.sub_00660F00();
    (*(VT178**)e)->f(e, a0*3+0x11, &a, 3);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtHardwareSkinning::vfunc_07 (0x0064DC10, 179 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Packs input values into a four-by-four block and uploads it to the rendering interface.
// ============================================================================
// bin: pc
// va: 0x0064DC10
// what: Packs input values into a four-by-four block and uploads it to the rendering interface.
// how: read
// tool: gpt-6.1-sol
typedef void (__stdcall *VFn)(void* self, int a, int* b, int c);

extern "C" void __fastcall sub_0064DC10(char* self, void* dummy, unsigned n, int* src) {
    int m[4][4];
    int i = 0;
    unsigned k = 0;
    do {
        int c = 0;
        while (k < n && c < 4) { m[i][c] = src[k]; k++; c++; }
        for (; c < 4; c++) m[i][c] = 0;
        ++i;
    } while (k < n && i < 4);
    for (int r = i; r < 4; r++) {
        m[r][0] = m[r][1] = m[r][2] = m[r][3] = 0;
    }
    char* p1 = *(char**)(self + 4);
    char* p2 = *(char**)(p1 + 0x21c);
    void* p3 = *(void**)(p2 + 0x10);
    (*(VFn*)(*(char**)p3 + 0x178))(p3, 0x5c, (int*)m, 4);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtHardwareSkinning::vfunc_06 (0x00650E10, 134 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Marks the object busy, runs a per-item update over its entries, then clears the mark.
// ============================================================================
// bin: pc
// va: 0x00650E10
// what: Marks the object busy, runs a per-item update over its entries, then clears the mark.
// how: read
// tool: claude-haiku
struct VB {
  virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0;
  virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09(int a, int* b) = 0;
  virtual void v10() = 0; virtual int v11() = 0; virtual void v12(int i) = 0; virtual void v13() = 0; virtual void v14() = 0;
  virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
  virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
  virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
  virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
  virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
  virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
  virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0;
  virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0;
  virtual void v55(int a, int* b) = 0;
  void sub_00652B40();
};

struct Class_00650420 {
  void sub_00650420(int a);
};

struct Class_00650E10 {
  int pad00;
  int m_Field04;   // +0x04
  void sub_00650E10(VB* a, VB* b);
};

void Class_00650E10::sub_00650E10(VB* a, VB* b) {
  int buf[3];
  int* tmp = &buf[0];
  ((Class_00650420*)m_Field04)->sub_00650420((int)a);
  ((char*)a)[0x7d] = 1;
  ((VB*)m_Field04)->v55(0, tmp);
  a->v09(0x5654494c, tmp);
  a->v23();
  int n = a->v11();
  for (int i = 0; i < n; i++) {
    a->sub_00652B40();
    a->v12(i);
    b->v15();
    n = a->v11();
  }
  ((char*)a)[0x7d] = 0;
}

