// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConstantNode.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConstantNode::vfunc_03 (0x0048FBA0, 134 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Updates or removes a named value according to the input state, records a computed scalar and optionally saves its list index.
// ============================================================================
// bin: pc
// va: 0x0048FBA0
// what: Updates or removes a named value according to the input state, records a computed scalar and optionally saves its list index.
// tool: gpt-6.1-sol
// how: read

extern "C" int __cdecl sub_00498A00(int a);
extern "C" float __cdecl sub_0048A340(int a, int b, int c, int d);
extern "C" char DAT_00815068[];
extern "C" char DAT_00815060[];

struct Obj3 { void sub_0048F890(int a, int b, int c); };
struct Obj2 { int sub_0048D180(int a); };

class Self {
public:
    char pad0[8];
    int m8;
    unsigned mc;
    int m10;
    float m14;
    volatile int m18;
    int sub_0048FBA0(int a1);
};

int Self::sub_0048FBA0(int a1) {
    if (a1 == 3) {
        int p = m10;
        if (p != 0) {
            ((Obj3*)DAT_00815068)->sub_0048F890(sub_00498A00(p), 1, 0);
        }
        return 3;
    }
    if (a1 == 0) {
        return 0;
    }
    float progress=sub_0048A340(sub_00498A00(m10), m8, (int)mc, 1);
    m14=*(float*)&progress;
    if (a1 == 2) {
        m18 = ((Obj2*)(*(char**)DAT_00815060))->sub_0048D180(*(int*)&progress);
    }
    return 3;
}

