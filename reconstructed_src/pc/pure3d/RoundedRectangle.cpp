// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/RoundedRectangle.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 4 functions matched (50.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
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

