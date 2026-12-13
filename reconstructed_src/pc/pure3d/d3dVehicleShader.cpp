// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dVehicleShader.cpp (18 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 18 of 20 functions matched (90.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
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
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007088D0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_007088D0 (PC 0x007088D0, 292 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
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
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void __stdcall vfunc_57(int, int);
    void sub_0065B020(int, int);
    void sub_0065B2A0(bool, bool, int, bool);
    void sub_0065B4A0();
    void sub_0065BC40(int, int, int, int, int);
    void sub_00707DD0(int, int, int);
};

struct Object2
{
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
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void __stdcall vfunc_57(int, int);
};

struct Object3
{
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
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void __stdcall vfunc_57(int, int);
};

extern "C" int DAT_007EC924[];
extern "C" bool DAT_00830A37;
extern "C" unsigned char DAT_008315AC;

class Class_007088D0
{
public:
    void sub_007088D0(int a1);
};

void Class_007088D0::sub_007088D0(int a1)
{
    int r_esi, t10, t12, t13;

    r_esi = (int)this;
    *(int*)(r_esi + 96) = 0x40A00000;
    ((Object*)*(int*)(r_esi + 20))->sub_0065BC40(4, *(int*)(r_esi + 240), *(int*)(r_esi + 244), *(int*)(r_esi + 248), *(int*)(r_esi + 252));
    ((Object*)*(int*)(r_esi + 20))->sub_00707DD0(0, 2, 2);
    ((Object*)*(int*)(r_esi + 20))->sub_00707DD0(1, 2, 2);
    ((Object*)*(int*)(r_esi + 20))->sub_00707DD0(2, 2, 2);
    ((Object*)*(int*)(r_esi + 20))->sub_00707DD0(3, 2, 2);
    ((Object*)*(int*)(r_esi + 20))->sub_0065B020(0, 1);
    ((Object*)*(int*)(r_esi + 20))->sub_0065B020(1, 1);
    ((Object*)*(int*)(r_esi + 20))->sub_0065B020(2, 0);
    ((Object*)*(int*)(r_esi + 20))->sub_0065B020(3, 1);
    t10 = *(int*)(r_esi + 20);
    if (DAT_008315AC != 1) {
        DAT_008315AC = 1;
        ((Object*)*(int*)(t10 + 4))->vfunc_57(29, 1);
    }
    t12 = *(int*)(r_esi + 76);
    t13 = *(int*)(r_esi + 20);
    if (*(int*)(r_esi + 76) != *(int*)(*(int*)(r_esi + 20) + 72)) {
        *(int*)(t13 + 72) = t12;
        ((Object2*)*(int*)(t13 + 4))->vfunc_57(9, DAT_007EC924[t12]);
    }
    ((Object*)*(int*)(r_esi + 20))->sub_0065B2A0(*(bool*)(r_esi + 72), *(bool*)(r_esi + 124), r_esi + 80, DAT_00830A37);
    ((Object*)r_esi)->sub_0065B4A0();
    r_esi = *(int*)(r_esi + 20);
    if (*(unsigned char*)(r_esi + 269) != 1) {
        *(bool*)(r_esi + 269) = true;
        r_esi = *(int*)(r_esi + 4);
        ((Object3*)r_esi)->vfunc_57(22, 1);
    }
}

