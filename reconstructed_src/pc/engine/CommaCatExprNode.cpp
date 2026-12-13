// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CommaCatExprNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CommaCatExprNode::vfunc_03 (0x0048E0C0, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a count from two sub-components plus two, adding one more unless the argument is three.
// ============================================================================
// bin: pc
// va: 0x0048E0C0
// what: Returns a count from two sub-components plus two, adding one more unless the argument is three.
// how: read
// tool: model not recorded
class sub_0048E0C0_V {
  public:
    virtual void f0() throw(...);
    virtual void f1() throw(...);
    virtual void f2() throw(...);
    virtual int f3(int a) throw(...);
};

class sub_0048E0C0_Obj {
  public:
    char pad[0x14];
    sub_0048E0C0_V *p14;
    sub_0048E0C0_V *p18;
    int sub_0048E0C0(int a1) throw(...);
};

int sub_0048E0C0_Obj::sub_0048E0C0(int a1) throw(...) {
    sub_0048E0C0_V *q = p18;
    int r = (p14->f3(3)) + (q->f3(3)) + 2;
    if (a1 != 3)
        ++r;
    return r;
}

// ============================================================================
// [VERIFIED] CommaCatExprNode::vfunc_04 (0x0048E0F0, 154 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes two encoded fields into a buffer with separators, picks a trailing marker from a mode, and returns the length.
// ============================================================================
// bin: pc
// va: 0x0048E0F0
// what: Writes two encoded fields into a buffer with separators, picks a trailing marker from a mode, and returns the length.
// how: read
// tool: claude-haiku
extern "C" void __cdecl sub_005E1BB0(int, const void*, int, int);
extern "C" char DAT_00739DF8[];

struct Iface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int f4(unsigned short*, int, int);
};

struct Self {
    int pad0[2];
    int f8;
    int fc;
    int pad1;
    Iface* f14;
    Iface* f18;
    int sub_0048E0F0(unsigned short* buf, int a2, int a3);
};

int Self::sub_0048E0F0(unsigned short* buf, int a2, int a3) {
    int r = f14->f4(buf, a2, 3);
    buf[(unsigned short)r] = 0x4f;
    int s = f18->f4(buf, r + 1, 3);
    buf[(unsigned short)s] = 0x51;
    s = s + 1;
    if (a3 == 1 || a3 == 2) {
        sub_005E1BB0(0, DAT_00739DF8, f8, fc);
    }
    if (a3 == 1) {
        buf[(unsigned short)s] = 0x3c;
        s += a3;
    } else if (a3 == 2) {
        buf[(unsigned short)s] = 0x3d;
        s += 1;
    }
    return (unsigned short)s;
}

