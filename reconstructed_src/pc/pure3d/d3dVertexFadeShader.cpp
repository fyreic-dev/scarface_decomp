// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dVertexFadeShader.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 8 functions matched (87.50%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_04 (0x00709470, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dVehicleShader::vfunc_04 (0x002829C0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00709470
// what: Returns the address of a fixed block in the game's data.
// tool: Claude Fable 5.2 (look-alike of 0x0004A760, names and addresses swapped)
// pure3d::d3dVertexFadeShader::vfunc_04 (0x00709470, 6 bytes)
extern "C" char DAT_007FC9FC[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04();
};

void* d3dVertexFadeShader::vfunc_04()
{
    return DAT_007FC9FC;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_24 (0x007094B0, 20 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007094B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_007094B0.cpp --va 0x007094B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_24@d3dVertexFadeShader@pure3d@@|vfunc_24@d3dVertexFadeShader@pure3d@' --size 20

// origin-what:
// origin-tool: the portal's starter code (no AI)

// pure3d::d3dVertexFadeShader::vfunc_24 (PC 0x007094B0, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007680A8[];
extern "C" char DAT_007680BC[];

namespace pure3d {

class d3dVertexFadeShader {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual int vfunc_24();
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

int d3dVertexFadeShader::vfunc_24() {
    int value;

    value = (int)DAT_007680A8;
    if (!m_Field80) {
        value = (int)DAT_007680BC;
    }
    return value;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_16 (0x007099F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVertexFadeShader::vfunc_16 (0x007099F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FCAF8[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_16();
};

void* d3dVertexFadeShader::vfunc_16()
{
    return DAT_007FCAF8;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_17 (0x00709A00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVertexFadeShader::vfunc_17 (0x00709A00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FCA50[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_17();
};

void* d3dVertexFadeShader::vfunc_17()
{
    return DAT_007FCA50;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_18 (0x00709A10, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVertexFadeShader::vfunc_18 (0x00709A10, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FCB70[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_18();
};

void* d3dVertexFadeShader::vfunc_18()
{
    return DAT_007FCB70;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_19 (0x00709A20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVertexFadeShader::vfunc_19 (0x00709A20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FCB28[];

namespace pure3d {

class d3dVertexFadeShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_19();
};

void* d3dVertexFadeShader::vfunc_19()
{
    return DAT_007FCB28;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVertexFadeShader::vfunc_25 (0x00709FA0, 66 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs two update operations, selects one of two global values from a flag and stores and forwards it to the linked object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00709FA0.cpp --va 0x00709FA0 --bin pc --match sub_00709FA0@O
// bin: pc
// what: Runs two update operations, selects one of two global values from a flag and stores and forwards it to the linked object.
// va: 0x00709FA0
// tool: gpt-6.1-sol
// how: read

class B {public:
virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void f6();
virtual void f7();
virtual void f8();
virtual void f9();
virtual void f10();
virtual void f11();
virtual void f12();
virtual void f13();
virtual void f14();
virtual void f15();
virtual void f16();
virtual void f17();
virtual void f18();
virtual void f19();
virtual void f20();
virtual void f21();
virtual void f22();
virtual void f23();
virtual void f24();
virtual void f25();
virtual void f26();
virtual void f27();
virtual void f28();
virtual void f29();
virtual void f30();
virtual void f31();
virtual void f32();
virtual void f33();
virtual void f34();
virtual void f35();
virtual void f36();
virtual void f37();
virtual void f38();
virtual void f39();
virtual void f40();
virtual void f41();
virtual void f42();
virtual void f43();
virtual void f44();
virtual void f45();
virtual void f46();
virtual void f47();
virtual void f48();
virtual void f49();
virtual void f50();
virtual void f51();
virtual void f52();
virtual void f53();
virtual void f54();
virtual void f55();
virtual void f56();
virtual void f57();
virtual void f58();
virtual void f59();
virtual void f60();
virtual void f61();
virtual void f62();
virtual void f63();
virtual void f64();
virtual void f65();
virtual void f66();
virtual void f67();
virtual void f68();
virtual void f69();
virtual void f70();
virtual void f71();
virtual void f72();
virtual void f73();
virtual void f74();
virtual void f75();
virtual void f76();
virtual void f77();
virtual void f78();
virtual void f79();
virtual void f80();
virtual void f81();
virtual void f82();
virtual void f83();
virtual void f84();
virtual void f85();
virtual void f86();
virtual void f87();
virtual void f88();
virtual void f89();
virtual void f90();
virtual void f91();
virtual void f92();
virtual void f93();
virtual void f94();
virtual void f95();
virtual void f96();
virtual void f97();
virtual void f98();
virtual void f99();
virtual void f100();
virtual void f101();
virtual void f102();
virtual void f103();
virtual void f104();
virtual void f105();
virtual void f106();
virtual void __stdcall set(void*);
};
struct A{int pad;B* b;char gap[0x114];void*volatile val;void set(void*g){val=g;b->set(val);}};
extern "C" {extern void* DAT_008315FC;extern void* DAT_008315F8;}
class O{public:char pad[0x14];A* a;char gap[0x68];int flag;void sub_007094D0();void sub_00709CB0();void sub_00709FA0();};
void O::sub_00709FA0(){sub_007094D0();sub_00709CB0();if(!flag)a->set(DAT_008315FC);else a->set(DAT_008315F8);}

