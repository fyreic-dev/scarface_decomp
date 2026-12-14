// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dPointSpriteShader.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_16 (0x00705050, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPointSpriteShader::vfunc_16 (0x00705050, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FB9D8[];

namespace pure3d {

class d3dPointSpriteShader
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

void* d3dPointSpriteShader::vfunc_16()
{
    return DAT_007FB9D8;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_17 (0x00705060, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPointSpriteShader::vfunc_17 (0x00705060, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FBA08[];

namespace pure3d {

class d3dPointSpriteShader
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

void* d3dPointSpriteShader::vfunc_17()
{
    return DAT_007FBA08;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_18 (0x00705070, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPointSpriteShader::vfunc_18 (0x00705070, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FB918[];

namespace pure3d {

class d3dPointSpriteShader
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

void* d3dPointSpriteShader::vfunc_18()
{
    return DAT_007FB918;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_04 (0x00705080, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dVehicleShader::vfunc_04 (0x002829C0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00705080
// what: Returns the address of a fixed block in the game's data.
// tool: Claude Fable 5.2 (look-alike of 0x0004A760, names and addresses swapped)
// pure3d::d3dPointSpriteShader::vfunc_04 (0x00705080, 6 bytes)
extern "C" char DAT_007FB8F4[];

namespace pure3d {

class d3dPointSpriteShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04();
};

void* d3dPointSpriteShader::vfunc_04()
{
    return DAT_007FB8F4;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_14 (0x00705090, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sends two fixed settings values to an object through a chain of linked objects.
// ============================================================================
// bin: pc
// va: 0x00705090
// what: Sends two fixed settings values to an object through a chain of linked objects.
// tool: claude-haiku
typedef void (__stdcall *Fn3)(void*, int, int);

struct Obj90 {
    void sub_00705090();
    void sub_005E1BB0();
};

void Obj90::sub_00705090() {
    char* self = (char*)this;
    this->sub_005E1BB0();
    char* a = *(char**)(self + 0x10);
    char* b = *(char**)(a + 0x21c);
    char* c = *(char**)(b + 0x10);
    ((Fn3*)*(void**)c)[57](c, 0x9c, 0);
    ((Fn3*)*(void**)c)[57](c, 0x9d, 0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dPointSpriteShader::vfunc_03 (0x00705160, 53 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00705160
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00705160.cpp --va 0x00705160 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@d3dPointSpriteShader@pure3d@@|vfunc_03@d3dPointSpriteShader@pure3d@' --size 53

// Same machine code as pure3d::d3dSimpleShader::vfunc_03 (Proto 0x00263DB0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dPointSpriteShader::vfunc_03 (Proto 0x00705160, 53 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_00774AAC[];
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dPointSpriteShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual d3dPointSpriteShader* vfunc_03(int a1);
    void sub_006527F0();
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

d3dPointSpriteShader* d3dPointSpriteShader::vfunc_03(int a1)
{
    int ptr;

    ptr = m_Field80;
    *(int*)this = (int)DAT_00774AAC;
    if (m_Field80) {
        ((Object*)ptr)->vfunc_01();
    }
    sub_006527F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

