// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dVehicleShader.cpp (19 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 19 of 20 functions matched (95.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_27 (0x0065AE20, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065AE20.cpp --va 0x0065AE20 --bin pc --match 'sub_0065AE20'
// bin: pc
// va: 0x0065AE20
// unit: byte twin of xb 0x0010EDE0 (sub_0010EDE0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as sub_0023E100 (Proto 0x0023E100), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0065AE20 (Proto 0x0010EDE0, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_0065AE20
{
public:
    int sub_0065AE20(int a1);
    char m_pad00[0x8C];
    int m_Field8C; // +0x8C
};

int Class_0065AE20::sub_0065AE20(int a1)
{
    m_Field8C = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_29 (0x0065AE30, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065AE30.cpp --va 0x0065AE30 --bin pc --match 'sub_0065AE30'
// bin: pc
// va: 0x0065AE30
// unit: byte twin of xb 0x0002A160 (sub_0002A160): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0065AE30 (0x0002A160, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_0065AE30
{
public:
    int sub_0065AE30(int a1);
    char m_pad00[0x90];
    int m_Field90; // +0x90
};

int Class_0065AE30::sub_0065AE30(int a1)
{
    m_Field90 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_04 (0x00707EA0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dVehicleShader::vfunc_04 (0x002829C0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00707EA0
// what: Returns the address of a fixed block in the game's data.
// tool: Claude Fable 5.2 (look-alike of 0x0004A760, names and addresses swapped)
// pure3d::d3dVehicleShader::vfunc_04 (0x00707EA0, 6 bytes)
extern "C" char DAT_007331B0[];

namespace pure3d {

class d3dVehicleShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void* vfunc_04();
};

void* d3dVehicleShader::vfunc_04()
{
    return DAT_007331B0;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_36 (0x00707EB0, 35 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtWin32Control::vfunc_52 (PC 0x0065EC10), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x00707EB0
// what: Returns a copy of the stored three-component vector.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00707EB0.cpp --va 0x00707EB0 --bin pc --match 'sub_00707EB0'
// origin-what: Returns a copy of a three-number vector kept in a global.
// origin-how: twin
// unit: byte twin of xb 0x00275830 (sub_00275830): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00707EB0 (0x00275830, 35 bytes)

struct Struct_00707EB0
{
    float m_Field00; // +0x00
    float m_Field04; // +0x04
    float m_Field08; // +0x08
};

extern "C" Struct_00707EB0 DAT_007EC4F0;

// Returns the global by value.
extern "C" Struct_00707EB0 __stdcall sub_00707EB0(void)
{
    return DAT_007EC4F0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_37 (0x00707EE0, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00707EE0
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dVehicleShader::vfunc_37 (PC 0x00707EE0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00830A50;

namespace pure3d {

class d3dVehicleShader
{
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
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual int vfunc_37(int a1);
};

int d3dVehicleShader::vfunc_37(int a1)
{
    *(int*)a1 = DAT_00830A50;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_16 (0x00707EF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVehicleShader::vfunc_16 (0x00707EF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FC550[];

namespace pure3d {

class d3dVehicleShader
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

void* d3dVehicleShader::vfunc_16()
{
    return DAT_007FC550;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_17 (0x00707F00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVehicleShader::vfunc_17 (0x00707F00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FC4C0[];

namespace pure3d {

class d3dVehicleShader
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

void* d3dVehicleShader::vfunc_17()
{
    return DAT_007FC4C0;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_18 (0x00707F10, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVehicleShader::vfunc_18 (0x00707F10, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FC418[];

namespace pure3d {

class d3dVehicleShader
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

void* d3dVehicleShader::vfunc_18()
{
    return DAT_007FC418;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_19 (0x00707F20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVehicleShader::vfunc_19 (0x00707F20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007FC508[];

namespace pure3d {

class d3dVehicleShader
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

void* d3dVehicleShader::vfunc_19()
{
    return DAT_007FC508;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_31 (0x00708100, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a number at +0x94 and returns it.
// ============================================================================
// bin: pc
// va: 0x00708100
// what: Stores a number at +0x94 and returns it.
// tool: Claude Opus 5.5 (transplanted from proto:0x0007DD30, nearest by portal/tools/similar.py)
// sub_00708100 (Proto 0x00708100, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_00708100
{
public:
    int sub_00708100(int a1);
    char m_pad00[0x94];
    int m_Field94; // +0x94
};

int Class_00708100::sub_00708100(int a1)
{
    m_Field94 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_30 (0x00708110, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a number at +0x98 and returns it.
// ============================================================================
// bin: pc
// va: 0x00708110
// what: Stores a number at +0x98 and returns it.
// tool: Claude Opus 5.5 (transplanted from proto:0x0007DD30, nearest by portal/tools/similar.py)
// sub_00708110 (Proto 0x00708110, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_00708110
{
public:
    int sub_00708110(int a1);
    char m_pad00[0x98];
    int m_Field98; // +0x98
};

int Class_00708110::sub_00708110(int a1)
{
    m_Field98 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_28 (0x00708120, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a number at +0x88 and returns it.
// ============================================================================
// bin: pc
// va: 0x00708120
// what: Stores a number at +0x88 and returns it.
// tool: Claude Opus 5.5 (transplanted from proto:0x0007DD30, nearest by portal/tools/similar.py)
// sub_00708120 (Proto 0x00708120, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_00708120
{
public:
    int sub_00708120(int a1);
    char m_pad00[0x88];
    int m_Field88; // +0x88
};

int Class_00708120::sub_00708120(int a1)
{
    m_Field88 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_32 (0x00708130, 115 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies three values into this object, scales them by a fixed factor, and sets the fourth to the scaled 1.0.
// ============================================================================
// bin: pc
// va: 0x00708130
// what: Copies three values into this object, scales them by a fixed factor, and sets the fourth to the scaled 1.0.
// tool: claude-haiku
extern "C" float DAT_007495e8;

struct Unk_00708130 {
    char pad_00[0xc0];                  /* off 0x0 */
    union {
        unsigned int volatile unkC0[4]; /* off 0xc0 */
        float volatile field_C0[4];       /* off 0xc0 */
    };
};

struct Obj {
    void sub_00708130(unsigned int* src);
};

void Obj::sub_00708130(unsigned int* src) {
    Unk_00708130* self = (Unk_00708130*)this;
    self->unkC0[0] = src[0];
    self->unkC0[1] = src[1];
    self->unkC0[2] = src[2];
    self->field_C0[3] = 1.0f;
    self->field_C0[0] = self->field_C0[0] * DAT_007495e8;
    self->field_C0[1] = self->field_C0[1] * DAT_007495e8;
    self->field_C0[2] = self->field_C0[2] * DAT_007495e8;
    self->field_C0[3] = self->field_C0[3] * DAT_007495e8;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_33 (0x007081B0, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably sets a color from the three bytes of the argument, scaled to floats, with the fourth value set to 1.0.
// ============================================================================
// bin: pc
// va: 0x007081B0
// what: Probably sets a color from the three bytes of the argument, scaled to floats, with the fourth value set to 1.0.
// tool: claude-haiku
extern "C" float DAT_007359b0;

struct Unk_007081B0 {
    char pad_00[0xd0]; /* off 0x0 */
    float unkD0;       /* off 0xd0 */
    float unkD4;       /* off 0xd4 */
    float unkD8;       /* off 0xd8 */
    float unkDC;       /* off 0xdc */
};

struct Unk_007081B0_arg {
    union {
        unsigned int unk00; /* off 0x0 */
        struct {
            char pad_00[1]; /* off 0x0 */
            unsigned char unk01; /* off 0x1 */
            unsigned char unk02; /* off 0x2 */
        };
    };
};

struct Obj {
    void sub_007081B0(unsigned char* p);
};

void Obj::sub_007081B0(unsigned char* p) {
    Unk_007081B0_arg* arg = (Unk_007081B0_arg*)p;
    Unk_007081B0* self = (Unk_007081B0*)this;
    self->unkD0 = (float)arg->unk02 * DAT_007359b0;
    self->unkD4 = (float)arg->unk01 * DAT_007359b0;
    int v = arg->unk00 & 0xff;
    self->unkDC = 1.0f;
    self->unkD8 = (float)v * DAT_007359b0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_34 (0x00708210, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably sets a color from the three bytes of the argument, scaled to floats, with the fourth value set to 1.0.
// ============================================================================
// bin: pc
// va: 0x00708210
// what: Probably sets a color from the three bytes of the argument, scaled to floats, with the fourth value set to 1.0.
// tool: claude-haiku
extern "C" {
    extern float DAT_007359b0;
}

struct Unk_00708210 {
    char pad_00[0xe0]; /* off 0x0 */
    float unkE0;       /* off 0xe0 */
    float unkE4;       /* off 0xe4 */
    float unkE8;       /* off 0xe8 */
    float unkEC;       /* off 0xec */
};

struct Unk_00708210_arg {
    union {
        unsigned int unk00; /* off 0x0 */
        struct {
            char pad_00[1]; /* off 0x0 */
            unsigned char unk01; /* off 0x1 */
            unsigned char unk02; /* off 0x2 */
        };
    };
};

struct Col210 {
    void sub_00708210(void* arg);
};

void Col210::sub_00708210(void* arg) {
    Unk_00708210_arg* p = (Unk_00708210_arg*)arg;
    Unk_00708210* self = (Unk_00708210*)this;
    self->unkE0 = (float)p->unk02 * DAT_007359b0;
    self->unkE4 = (float)p->unk01 * DAT_007359b0;
    int v = p->unk00 & 0xff;
    self->unkEC = 1.0f;
    self->unkE8 = (float)v * DAT_007359b0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_35 (0x007082E0, 104 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores the red, green and blue bytes of a packed color as floats from 0 to 1, and sets alpha to 1.
// ============================================================================
// bin: pc
// va: 0x007082E0
// what: Stores the red, green and blue bytes of a packed color as floats from 0 to 1, and sets alpha to 1.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_007082E0.cpp --va 0x007082E0 --bin pc --match 'sub_007082E0'
// origin-what: Stores the three colours of a packed RGB (red, green, blue, each 0-255) as floats from 0 to 1, with an alpha of 1.
// origin-how: twin
// unit: byte twin of xb 0x002EE180 (sub_002EE180): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_007082E0 (0x002EE180, 104 bytes)

class Class_007082E0
{
public:
    void sub_007082E0(unsigned int packed);
    char m_pad00[0xB0];
    float m_FieldB0; // +0xB0
    float m_FieldB4; // +0xB4
    float m_FieldB8; // +0xB8
    float m_FieldBC; // +0xBC
};

void Class_007082E0::sub_007082E0(unsigned int packed)
{
    int r = (packed >> 16) & 0xFF;
    int g = (packed >> 8) & 0xFF;
    int b = packed & 0xFF;
    m_FieldBC = 1.0f;
    m_FieldB0 = (float)r * (1.0f / 255.0f);
    m_FieldB4 = (float)g * (1.0f / 255.0f);
    m_FieldB8 = (float)b * (1.0f / 255.0f);
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_03 (0x007088B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dVehicleShader::vfunc_03 (0x007088B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00707E60(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dVehicleShader
{
public:
    virtual d3dVehicleShader* vfunc_03(int a1);
};

d3dVehicleShader* d3dVehicleShader::vfunc_03(int a1)
{
    sub_00707E60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_15 (0x007088D0, 292 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007088D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_007088D0.cpp --va 0x007088D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@d3dVehicleShader@pure3d@@|vfunc_15@d3dVehicleShader@pure3d@' --size 292

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_007088D0 (PC 0x007088D0, 292 bytes)

// Object reached through the pointer at +0x4 of Unk_007088D0: only its vtable is used.
struct Unk_007088D0_2 {
    void **vtable; /* off 0x0 */
};

typedef void(__stdcall *Unk_007088D0_slot57)(Unk_007088D0_2 *self, int, int);

// Object at this->+0x14 (its +0x4 pointer is Unk_007088D0_2).
struct Unk_007088D0 {
    void sub_0065BC40(int, int, int, int, int);
    void sub_00707DD0(int, int, int);
    void sub_0065B020(int, int);
    void sub_0065B2A0(bool, bool, int, bool);
    char pad_00[0x4];     /* off 0x0 */
    Unk_007088D0_2 *unk4; /* off 0x4 */
    char pad_08[0x40];    /* off 0x8 */
    int unk48;            /* off 0x48 */
    char pad_4C[0xC1];    /* off 0x4C */
    unsigned char unk10D; /* off 0x10D */
};

extern "C" int DAT_007EC924[];
extern "C" bool DAT_00830A37;
extern "C" unsigned char DAT_008315AC;

class Class_007088D0 {
  public:
    void sub_007088D0(int a1);
    void sub_0065B4A0();
    char pad_00[0x14];   /* off 0x0 */
    Unk_007088D0 *unk14; /* off 0x14 */
    char pad_18[0x30];   /* off 0x18 */
    bool unk48;          /* off 0x48 */
    char pad_49[0x3];    /* off 0x49 */
    int unk4C;           /* off 0x4C */
    int unk50;           /* off 0x50 */
    char pad_54[0xC];    /* off 0x54 */
    int unk60;           /* off 0x60 */
    char pad_64[0x18];   /* off 0x64 */
    bool unk7C;          /* off 0x7C */
    char pad_7D[0x73];   /* off 0x7D */
    int unkF0;           /* off 0xF0 */
    int unkF4;           /* off 0xF4 */
    int unkF8;           /* off 0xF8 */
    int unkFC;           /* off 0xFC */
};

void Class_007088D0::sub_007088D0(int a1) {
    Unk_007088D0 *obj;
    Unk_007088D0_2 *target;
    int value;

    unk60 = 0x40A00000;
    unk14->sub_0065BC40(4, unkF0, unkF4, unkF8, unkFC);
    unk14->sub_00707DD0(0, 2, 2);
    unk14->sub_00707DD0(1, 2, 2);
    unk14->sub_00707DD0(2, 2, 2);
    unk14->sub_00707DD0(3, 2, 2);
    unk14->sub_0065B020(0, 1);
    unk14->sub_0065B020(1, 1);
    unk14->sub_0065B020(2, 0);
    unk14->sub_0065B020(3, 1);
    obj = unk14;
    if (DAT_008315AC != 1) {
        DAT_008315AC = 1;
        target = obj->unk4;
        ((Unk_007088D0_slot57)target->vtable[57])(target, 29, 1);
    }
    value = unk4C;
    obj = unk14;
    if (unk4C != obj->unk48) {
        obj->unk48 = value;
        target = obj->unk4;
        ((Unk_007088D0_slot57)target->vtable[57])(target, 9, DAT_007EC924[value]);
    }
    unk14->sub_0065B2A0(unk48, unk7C, (int)&unk50, DAT_00830A37);
    sub_0065B4A0();
    obj = unk14;
    if (obj->unk10D != 1) {
        obj->unk10D = true;
        target = obj->unk4;
        ((Unk_007088D0_slot57)target->vtable[57])(target, 22, 1);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dVehicleShader::vfunc_25 (0x00708A00, 1058 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Uploads matrices, transformed position and direction, scaled color, optional bounds parameters, and lighting data to the graphics device.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00708A00.cpp --va 0x00708A00 --bin pc --match sub_00708A00@Class_00708A00
// bin: pc
// what: Uploads matrices, transformed position and direction, scaled color, optional bounds parameters, and lighting data to the graphics device.
// va: 0x00708A00
// tool: gpt-6.2-sol
// how: read

struct Vec3 {float x,y,z;};
struct Vec4 {float x,y,z,w;Vec4(){} void set(float a,float b,float c,float d){x=a;y=b;z=c;w=d;}Vec4(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}};
namespace math {struct Matrix {float m[16];void sub_006614D0(const Matrix&,const Matrix&);void sub_00661650(const Matrix&,const Matrix&);void sub_00660F00();void sub_006618C0();void sub_00661150(const Vec4&,Vec4&);void sub_00661260(const Vec3&,Vec3&);};}
struct Device {virtual void __stdcall v0();
virtual void __stdcall v1();
virtual void __stdcall v2();
virtual void __stdcall v3();
virtual void __stdcall v4();
virtual void __stdcall v5();
virtual void __stdcall v6();
virtual void __stdcall v7();
virtual void __stdcall v8();
virtual void __stdcall v9();
virtual void __stdcall v10();
virtual void __stdcall v11();
virtual void __stdcall v12();
virtual void __stdcall v13();
virtual void __stdcall v14();
virtual void __stdcall v15();
virtual void __stdcall v16();
virtual void __stdcall v17();
virtual void __stdcall v18();
virtual void __stdcall v19();
virtual void __stdcall v20();
virtual void __stdcall v21();
virtual void __stdcall v22();
virtual void __stdcall v23();
virtual void __stdcall v24();
virtual void __stdcall v25();
virtual void __stdcall v26();
virtual void __stdcall v27();
virtual void __stdcall v28();
virtual void __stdcall v29();
virtual void __stdcall v30();
virtual void __stdcall v31();
virtual void __stdcall v32();
virtual void __stdcall v33();
virtual void __stdcall v34();
virtual void __stdcall v35();
virtual void __stdcall v36();
virtual void __stdcall v37();
virtual void __stdcall v38();
virtual void __stdcall v39();
virtual void __stdcall v40();
virtual void __stdcall v41();
virtual void __stdcall v42();
virtual void __stdcall v43();
virtual void __stdcall v44();
virtual void __stdcall get(int,void*);
virtual void __stdcall v46();
virtual void __stdcall v47();
virtual void __stdcall v48();
virtual void __stdcall v49();
virtual void __stdcall v50();
virtual void __stdcall v51();
virtual void __stdcall v52();
virtual void __stdcall v53();
virtual void __stdcall v54();
virtual void __stdcall v55();
virtual void __stdcall v56();
virtual void __stdcall v57();
virtual void __stdcall v58();
virtual void __stdcall v59();
virtual void __stdcall v60();
virtual void __stdcall v61();
virtual void __stdcall v62();
virtual void __stdcall v63();
virtual void __stdcall v64();
virtual void __stdcall v65();
virtual void __stdcall v66();
virtual void __stdcall v67();
virtual void __stdcall v68();
virtual void __stdcall v69();
virtual void __stdcall v70();
virtual void __stdcall v71();
virtual void __stdcall v72();
virtual void __stdcall v73();
virtual void __stdcall v74();
virtual void __stdcall v75();
virtual void __stdcall v76();
virtual void __stdcall v77();
virtual void __stdcall v78();
virtual void __stdcall v79();
virtual void __stdcall v80();
virtual void __stdcall v81();
virtual void __stdcall v82();
virtual void __stdcall v83();
virtual void __stdcall v84();
virtual void __stdcall v85();
virtual void __stdcall v86();
virtual void __stdcall v87();
virtual void __stdcall v88();
virtual void __stdcall v89();
virtual void __stdcall v90();
virtual void __stdcall v91();
virtual void __stdcall v92();
virtual void __stdcall v93();
virtual void __stdcall set(int,const void*,unsigned);};
struct Mid {char p[16];Device* dev;};
struct Object {virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual math::Matrix* world();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29();
virtual void v30();
virtual void v31();
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void v39();
virtual void v40();
virtual void v41();
virtual void v42();
virtual void v43();
virtual void v44();
virtual void v45();
virtual void v46();
virtual void v47();
virtual void v48();
virtual void v49();
virtual void v50();
virtual void v51();
virtual void v52();
virtual void v53();
virtual void v54();
virtual void v55();
virtual void v56();
virtual void v57();
virtual void v58();
virtual void v59();
virtual void v60();
virtual void v61();
virtual void v62();
virtual void v63();
virtual void v64();
virtual void v65();
virtual void v66();
virtual void v67();
virtual void v68();
virtual void v69();
virtual void v70();
virtual void v71();
virtual void v72();
virtual void v73();
virtual void v74();
virtual void v75();
virtual void v76();
virtual void v77();
virtual void v78();
virtual void v79();
virtual void v80();
virtual void v81();
virtual void v82();
virtual void v83();
virtual void v84();
virtual void v85();
virtual void v86();
virtual void v87();
virtual void v88();
virtual void bounds(Vec3*,float*,float*);
virtual void v90();
virtual unsigned amount();
char pad[0x218]; Mid* mid;
};
struct Class_00708A00 {char p[16];Object* obj;char p14[0x80];float factor,threshold,p9c;Vec4 colorA,colorB;Vec3 direction;float pcc;Vec4 scale,constant;
void sub_00708350();void sub_00708A00();
};
extern "C" {extern float DAT_007FC604,DAT_007FC600,DAT_007FC5FC,DAT_00763FFC,DAT_0072F994,DAT_0073EDF0,DAT_007359B0,DAT_007310A0;extern unsigned char DAT_00830A29;}
void Class_00708A00::sub_00708A00() {
    Device* dev = obj->mid->dev;
    struct {
        float nearV, farV;
        Vec3 dir;
        Vec4 color, bounds, q1, q0, qdir, origin;
        int amount;
        Vec4 qrate;
        union { struct { float padding; Vec3 value; } rotation; Vec3 center; } scratch;
        Vec4 position;
        math::Matrix inverseAB, transABC, a, ab, b, abc, c, transA;
    } w;
    w.q0.set(0, 1, 255, .5f);
    w.q1.set(20, 0, .01f, 1);
    dev->get(256, &w.a);
    dev->get(2, &w.b);
    dev->get(3, &w.c);
    w.ab.sub_006614D0(w.a, w.b);
    w.abc.sub_00661650(w.ab, w.c);
    w.transABC = w.abc;
    w.transABC.sub_00660F00();
    w.transA = w.a;
    w.transA.sub_00660F00();
    w.inverseAB = w.ab;
    w.origin.set(0, 0, 0, 1);
    w.inverseAB.sub_006618C0();
    w.inverseAB.sub_00661150(w.origin, w.position);
    w.dir.x = direction.x;
    w.dir.y = direction.y;
    w.dir.z = direction.z;
    math::Matrix* world = obj->world();
    world->sub_00661260(w.dir, w.scratch.rotation.value);
    w.inverseAB.sub_00661260(w.scratch.rotation.value, w.dir);
    float rate = DAT_007FC604 * factor;
    float x = w.dir.x;
    register float y = w.dir.y;
    float z = w.dir.z;
    w.qrate.x = rate;
    w.qdir.x = x;
    w.qdir.y = y;
    w.qdir.z = z;
    w.qdir.w = DAT_007FC600;
    w.q1.x = DAT_007FC600;
    w.qrate.y = 0;
    w.qrate.z = DAT_007FC5FC;
    if (threshold >= DAT_00763FFC) {
        w.color.x = scale.x * colorA.x;
        w.color.y = scale.y * colorA.y;
        w.color.z = scale.z * colorA.z;
        w.color.w = scale.w * colorA.w;
    } else {
        w.color.x = scale.x * colorB.x;
        w.color.y = scale.y * colorB.y;
        w.color.z = scale.z * colorB.z;
        w.color.w = scale.w * colorB.w;
    }
    dev->set(0,&w.q0,1); dev->set(1,&w.q1,1);
    dev->set(2,&w.transABC,4); dev->set(14,&w.transABC,4);
    dev->set(6,&w.position,1); dev->set(20,&w.qdir,1);
    dev->set(21,&w.qrate,1); dev->set(22,&constant,1);
    dev->set(13,&w.color,1);
    if (!DAT_00830A29) {
        /* @region R0307 */
        obj->bounds(&w.scratch.center, &w.nearV, &w.farV);
        w.bounds.x = w.nearV;
        w.bounds.y = w.farV;
        w.bounds.z = DAT_0073EDF0 / (*static_cast<volatile float*>(&w.nearV) + w.farV);
        w.amount = obj->amount();
        register float val = (float)w.amount;
        /* @endregion */
        if (w.amount < 0) val += DAT_007310A0;
        val *= DAT_007359B0;
        if (val >= DAT_0072F994 && val <= DAT_00763FFC) w.bounds.w = (float)val;
        else w.bounds.w = val > DAT_00763FFC ? 1.0f : 0.0f;
        dev->set(49,&w.bounds,1);
    }
    sub_00708350();
}

