// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/RoundedRectangle.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::frontend::RoundedRectangle::vfunc_11 (0x006A3E90, 97 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Wraps a drawing operation in a rendering context selected by the current count.
// ============================================================================
// bin: pc
// va: 0x006A3E90
// what: Wraps a drawing operation in a rendering context selected by the current count.
// how: read
// tool: gpt-6-luna
extern "C" int DAT_00859CA0;
extern "C" int DAT_00831684;
struct Q {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual int v32(int,int,int,int,int);
    virtual void v33(int);
};
struct Src { char p0[0xc]; int m0c; };
struct Cls {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    char p0[0x30]; int m34; char p1[4]; int m3c;
    void sub_006A3E90();
};
void Cls::sub_006A3E90() {
    if (DAT_00859CA0 != 0) {
        int edx=6;
        if (m34>0) edx=0x24;
        int eax=((Src*)DAT_00859CA0)->m0c;
        m3c=((Q*)DAT_00831684)->v32(eax,0,0x2021,edx,0);
    }
    v12();
    if (DAT_00859CA0 != 0) ((Q*)DAT_00831684)->v33(m3c);
}

// ============================================================================
// [VERIFIED] pure3d::frontend::RoundedRectangle::vfunc_08 (0x006A3F00, 311 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets a position from summed coordinates, creates or updates a table entry using object flags and bytes, and calls renderer state methods.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A3F00.cpp --va 0x006A3F00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_006A3F00@8
// bin: pc
// what: Sets a position from summed coordinates, creates or updates a table entry using object flags and bytes, and calls renderer state methods.
// va: 0x006A3F00
// tool: floor-recovery
// how: read

struct Self;
union Byte { unsigned char value; int word; }; inline int makeByte(unsigned char v){Byte b;b.value=v;return b.word;}
struct Text { int sub_00679E90(int,bool,Self*,unsigned,int); void sub_0067A010(int,int,bool,unsigned,int); };
struct Provider { Text* sub_00678D50(); };
struct Renderer { virtual void f0(int); virtual void f1(int); virtual void f2(int); virtual void f3(int); virtual void f4(int); virtual void f5(int); virtual void f6(int); virtual void f7(int); virtual void f8(int); virtual void f9(int); virtual void f10(int); virtual void f11(int); virtual void f12(int); virtual void f13(int); virtual void f14(int); virtual void f15(int); virtual void f16(int); virtual void f17(int); virtual void f18(int); };
struct Manager { Renderer* renderer; void sub_00683E00(float,float,float); };
struct Self {
char p[0x11]; unsigned char first,second; char q[0x19]; unsigned flags; signed id:24; unsigned reserved:8;
float sub_00673700(); float sub_006736E0(); float sub_00673710(); float sub_006736F0(); bool sub_006A3050();
};
extern "C" { extern Manager* DAT_00831688; Provider* __cdecl sub_00678E30();
void __fastcall sub_006A3F00(Self* s,int) {
float a=s->sub_00673700(); float x=s->sub_006736E0()+a;
float b=s->sub_00673710(); float y=s->sub_006736F0()+b;
DAT_00831688->renderer->f17(0); DAT_00831688->renderer->f15(0);
DAT_00831688->sub_00683E00(x,y,0);
if(s->id==-1) {
s->id=sub_00678E30()->sub_00678D50()->sub_00679E90(makeByte(s->first),s->sub_006A3050() && (s->flags&0x40),s,s->second,1);
} else {
sub_00678E30()->sub_00678D50()->sub_0067A010(makeByte(s->first),s->id,s->sub_006A3050() && (s->flags&0x40),s->second,1);
}
DAT_00831688->renderer->f18(0);
}
}

// ============================================================================
// [VERIFIED] pure3d::frontend::RoundedRectangle::vfunc_03 (0x006A4040, 30 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::frontend::Text::vfunc_03 (Proto 0x00206FC0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::frontend::RoundedRectangle::vfunc_03 (Proto 0x006A4040, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_006A35F0(void);

namespace pure3d { namespace frontend {

class RoundedRectangle
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual RoundedRectangle* vfunc_03(int a1);
};

RoundedRectangle* RoundedRectangle::vfunc_03(int a1)
{
    sub_006A35F0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

} }

