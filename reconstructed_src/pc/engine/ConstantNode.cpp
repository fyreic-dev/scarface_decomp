// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConstantNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConstantNode::vfunc_04 (0x0048E6F0, 254 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Appends a mode-specific tag and two value words to the output buffer and returns the next write index.
// ============================================================================
// bin: pc
// va: 0x0048E6F0
// what: Appends a mode-specific tag and two value words to the output buffer and returns the next write index.
// tool: gpt-6.1-sol
// how: read

extern "C" int (__cdecl *DAT_007C1ECC)(int, unsigned short);
struct C {char pad[16];int m10;float m14;unsigned short m18;unsigned sub_0048E6F0(unsigned short*,unsigned short,int);};
unsigned C::sub_0048E6F0(unsigned short*p,unsigned short i,int mode) {
 switch(mode) {
 case 1:
 p[i++]=0x45;
 p[i++]=(unsigned short)((unsigned)(int)m14>>16);
 p[i++]=(unsigned short)m14;
 break;
 case 2:
 p[i++]=0x46;
 p[i++]=0;
 p[i++]=m18;
 break;
 case 3:
 p[i++]=0x49;
 unsigned r=DAT_007C1ECC(m10,i);
 p[i++]=(unsigned short)(r>>16);
 p[i++]=(unsigned short)r;
 break;
 }
 return i;
}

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

