// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StrConstNode.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StrConstNode::vfunc_04 (0x0048E5F0, 249 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Encodes a value as a mode-specific instruction and two 16-bit words.
// ============================================================================
// bin: pc
// va: 0x0048E5F0
// what: Encodes a value as a mode-specific instruction and two 16-bit words.
// how: read
// tool: gpt-6.1-sol
struct State {
 char pad[20];float value;unsigned short code;char pad2[2];unsigned char flag;
 unsigned sub_0048E5F0(unsigned short*,unsigned short,int);
};
unsigned State::sub_0048E5F0(unsigned short* buf,unsigned short a,int mode) {
 switch(mode) {
 case 1:
 buf[a++]=0x45;
 buf[a++]=(unsigned)value>>16;
 buf[a++]=(unsigned short)value;
 break;
 case 2:
 buf[a++]=0x46;
 buf[a++]=0;
 buf[a++]=code;
 break;
 case 3:
 buf[a++]=flag?0x47:0x48;
 buf[a++]=0;
 buf[a++]=code;
 break;
 }
 return a;
}

// ============================================================================
// [VERIFIED] StrConstNode::vfunc_03 (0x0048FB20, 118 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles a mode argument by storing computed and looked-up values in fields, returning zero for mode zero and three otherwise.
// ============================================================================
// bin: pc
// va: 0x0048FB20
// what: Handles a mode argument by storing computed and looked-up values in fields, returning zero for mode zero and three otherwise.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" int DAT_00815170;
extern "C" int DAT_00815060;
extern "C" float __cdecl sub_0048A340(int, int, int, int);

class Glob_0048FB20
{
public:
    int sub_0048F890(int a, int b, unsigned char c);
    int sub_0048D180(float a);
};

class Class_0048FB20
{
public:
    int sub_0048FB20(int a1);
    char m_pad00[0x8];
    int m_Field08;
    int m_Field0C;
    int m_Field10;
    float m_Field14;
    int m_Field18;
    unsigned char m_Field1C;
};

int Class_0048FB20::sub_0048FB20(int a1)
{
    if (a1 == 3) {
        m_Field18 = ((Glob_0048FB20*)DAT_00815170)->sub_0048F890(m_Field10, 1, m_Field1C);
        return a1;
    }
    if (a1 == 0) {
        return 0;
    }
    m_Field14 = sub_0048A340(m_Field10, m_Field08, m_Field0C, 1);
    if (a1 == 2) {
        m_Field18 = ((Glob_0048FB20*)DAT_00815060)->sub_0048D180(m_Field14);
    }
    return 3;
}

