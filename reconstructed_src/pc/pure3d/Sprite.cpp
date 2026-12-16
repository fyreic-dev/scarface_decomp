// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Sprite.cpp (16 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 16 of 17 functions matched (94.12%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::frontend::Sprite::vfunc_12 (0x00675720, 102 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Scales and reapplies color alpha, passes the color to a linked object, updates its returned entries, and calls it with two zeros.
// ============================================================================
// bin: pc
// va: 0x00675720
// what: Scales and reapplies color alpha, passes the color to a linked object, updates its returned entries, and calls it with two zeros.
// tool: floor-recovery
// how: read

extern "C" void __cdecl sub_006A3070(unsigned char* p, unsigned int v);
extern "C" void __fastcall sub_0068D640(void* p);

struct Callee_00675720
{
    unsigned int sub_006A30D0();
    void sub_006735E0(unsigned int v);
};

struct Obj_00675720
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(int a, int b);
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31();
    virtual void* v32(unsigned int a);
};

class Class_00675720
{
public:
    void sub_00675720();
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual unsigned char v10();
    char m_pad04[0x10];
    unsigned int m_Field14; // +0x14
    char m_pad18[0x2c];
    Obj_00675720* m_Field44; // +0x44
};

void Class_00675720::sub_00675720()
{
    Obj_00675720* o = m_Field44;
    unsigned int f14 = m_Field14;
    unsigned char b = v10();
    unsigned int val = ((Callee_00675720*)this)->sub_006A30D0();
    sub_006A3070(&b, val);
    unsigned int edi = ((unsigned int)b << 24) | (f14 & 0xffffff);
    ((Callee_00675720*)this)->sub_006735E0(edi);
    void* r = o->v32(edi);
    sub_0068D640(r);
    o->v10(0, 0);
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Sprite::vfunc_19 (0x00675970, 95 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Rotates this object's transform about the given axis by an angle in degrees and marks it as updated.
// ============================================================================
// bin: pc
// va: 0x00675970
// what: Rotates this object's transform about the given axis by an angle in degrees and marks it as updated.
// how: read
// tool: gemini-4 (high effort)
namespace math
{
    struct Vector3
    {
        float x, y, z;
    };

    class Matrix
    {
    public:
        void sub_006608C0();
        void sub_006616D0(const Vector3& axis, float angle);
        void sub_006614D0(const Matrix& a, const Matrix& b);
        float m[4][4];
    };
}

class Class_00675970
{
public:
    void sub_00675970(float x, float y, float z, float angle);
    char m_pad00[0x48];
    math::Matrix m_Matrix48; // +0x48
    unsigned int m_Flags88;  // +0x88
};

void Class_00675970::sub_00675970(float x, float y, float z, float angle)
{
    math::Matrix mat;
    mat.sub_006608C0();
    math::Vector3 axis;
    axis.x = x;
    axis.y = y;
    axis.z = z;
    mat.sub_006616D0(axis, angle * (3.14159265358979323846f / 180.0f));
    m_Matrix48.sub_006614D0(m_Matrix48, mat);
    m_Flags88 |= 0x80000;
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Sprite::vfunc_16 (0x006759D0, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006759D0.cpp --va 0x006759D0 --bin pc --match 'vfunc_16@Sprite@frontend@pure3d@@|vfunc_16@Sprite@frontend@pure3d@'
// bin: pc
// va: 0x006759D0
// unit: byte twin of xb 0x0024AF70 (pure3d::frontend::Sprite::vfunc_16): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::frontend::Sprite::vfunc_16 (Proto 0x002086F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::frontend::Sprite::vfunc_16 (Proto 0x0024AF70, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field48
{
    void sub_006608C0();
};

namespace pure3d { namespace frontend {

class Sprite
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
    char m_pad04[0x44];
    Field48 m_Field48; // +0x48
    char m_pad49[0x41];
    unsigned char m_Field8A; // +0x8A
};

void Sprite::vfunc_16()
{
    m_Field48.sub_006608C0();
    m_Field8A &= 247;
}

} }

// ============================================================================
// [VERIFIED] pure3d::frontend::Sprite::vfunc_15 (0x00675A50, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00675A50.cpp --va 0x00675A50 --bin pc --match 'vfunc_15@Sprite@frontend@pure3d@@|vfunc_15@Sprite@frontend@pure3d@'
// bin: pc
// va: 0x00675A50
// unit: byte twin of xb 0x0024AFE0 (pure3d::frontend::Sprite::vfunc_15): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::frontend::Sprite::vfunc_15 (Proto 0x002087C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::frontend::Sprite::vfunc_15 (Proto 0x0024AFE0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d { namespace frontend {

class Sprite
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
    char m_pad04[0x86];
    unsigned char m_Field8A; // +0x8A
};

void Sprite::vfunc_15()
{
    m_Field8A |= 1;
}

} }

// ============================================================================
// [VERIFIED] pure3d::frontend::Sprite::vfunc_18 (0x00675A70, 171 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Temporarily centers the origin for a virtual operation and restores the translation afterward.
// ============================================================================
// bin: pc
// va: 0x00675A70
// what: Temporarily centers the origin for a virtual operation and restores the translation afterward.
// how: read
// tool: claude-haiku
extern "C" float DAT_007644EC;

class Class_00675A70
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
    virtual void vfunc_19(int a, int b, int c, int d);
    void sub_006735F0(short* p, short* q);
    void sub_006759F0(float x, float y);
    void sub_00675A70(int a1, int a2, int a3, int a4);
};

void Class_00675A70::sub_00675A70(int a1, int a2, int a3, int a4)
{
    short s1;
    short s2;
    sub_006735F0(&s1, &s2);
    int n1 = -(int)s1;
    int n2 = -(int)s2;
    sub_006759F0((float)n1 * DAT_007644EC, (float)n2 * DAT_007644EC);
    vfunc_19(a2, a3, a4, a1);
    sub_006759F0((float)(int)s1 * DAT_007644EC, (float)(int)s2 * DAT_007644EC);
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Sprite::vfunc_17 (0x00675BF0, 15 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::frontend::Sprite::vfunc_17 (Proto 0x00208900), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::frontend::Sprite::vfunc_17 (Proto 0x00675BF0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_00675B20(int, int, int);

namespace pure3d { namespace frontend {

class Sprite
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
    virtual void vfunc_17(int a1);
};

void Sprite::vfunc_17(int a1)
{
    sub_00675B20(a1, a1, a1);
}

} }

// ============================================================================
// [VERIFIED] pure3d::frontend::Sprite::vfunc_11 (0x00675CE0, 188 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Lazily refreshes an entry, installs its transform and summed coordinate settings, invokes its draw method, and restores device state.
// ============================================================================
// bin: pc
// va: 0x00675CE0
// what: Lazily refreshes an entry, installs its transform and summed coordinate settings, invokes its draw method, and restores device state.
// tool: gpt-6.1-sol
// how: read

struct Vt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v5();
    virtual void v4();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v13();
    virtual void v12();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(int);
    virtual void v18(int);
    virtual void v19(int, void*);
};

struct Holder {
    Vt* obj;
    void sub_00683E00(float, float, int);
};

extern "C" void* DAT_00831688;

struct Class_00675CE0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    char pad_04[0x40]; /* off 0x4 */
    int unk44;         /* off 0x44 */
    char unk48[0x40];  /* off 0x48 */
    short unk88;       /* off 0x88 */
    void sub_00675C00(int);
    float sub_00673700();
    float sub_006736E0();
    float sub_00673710();
    float sub_006736F0();
    void sub_00675CE0();
};

void Class_00675CE0::sub_00675CE0() {
    if (unk44 == 0) {
        short value = unk88;
        value = (short)(value + value);
        value = (short)(value + value);
        value = (short)(value + value);
        sub_00675C00(value >> 3);
    }
    if (unk44) {
        float a = sub_00673700();
        float s1 = sub_006736E0() + a;
        float b = sub_00673710();
        float s2 = sub_006736F0() + b;
        ((Holder*)DAT_00831688)->obj->v17(0);
        ((Holder*)DAT_00831688)->obj->v19(0, unk48);
        ((Holder*)DAT_00831688)->sub_00683E00(s1, s2, 0);
        s12();
        ((Holder*)DAT_00831688)->obj->v18(0);
    }
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Sprite::vfunc_03 (0x006762C0, 30 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::frontend::Text::vfunc_03 (Proto 0x00206FC0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::frontend::Sprite::vfunc_03 (Proto 0x006762C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_00676210(void);

namespace pure3d { namespace frontend {

class Sprite
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Sprite* vfunc_03(int a1);
};

Sprite* Sprite::vfunc_03(int a1)
{
    sub_00676210();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

} }

// ============================================================================
// [VERIFIED] pure3d::Sprite::vfunc_09 (0x0068D5F0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068D5F0.cpp --va 0x0068D5F0 --bin pc --match 'vfunc_09@Sprite@pure3d@@|vfunc_09@Sprite@pure3d@'
// bin: pc
// va: 0x0068D5F0
// unit: byte twin of xb 0x0026CF80 (pure3d::Sprite::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::Sprite::vfunc_09 (Proto 0x00020D30), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Sprite::vfunc_09 (Proto 0x0026CF80, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Sprite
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
    virtual int vfunc_09();
    char m_pad04[0x40];
    int m_Field44; // +0x44
};

int Sprite::vfunc_09()
{
    return m_Field44;
}

}

// ============================================================================
// [VERIFIED] pure3d::Sprite::vfunc_11 (0x0068D600, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Says whether the sprite's shader is lit (false with no shader).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068D600.cpp --va 0x0068D600 --bin pc --match 'vfunc_11@Sprite'
// bin: pc
// va: 0x0068D600
// what: Says whether the sprite's shader is lit (false with no shader).
// how: twin
// unit: byte twin of xb 0x0026CF90 (xb_0026CF90): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl OperatorDelete(void* p);   // 0x27600

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
    virtual void vfunc_02();
    virtual ~IRefCount();      // 0x2A6940
};
}

namespace content {
class LoadObject : public core::IRefCount
{
public:
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(const char* name);   // +0x18: sets its name
};
}

namespace pure3d {

class Entity : public content::LoadObject
{
public:
    int m_Field04;   // +0x04
    int m_Field08;   // +0x08
};

class DrawablePrimitive : public Entity
{
public:
    virtual ~DrawablePrimitive();   // 0x25D0C0
};

class Shader : public Entity
{
public:
    char m_pad0C[0x0A];
    unsigned char m_Flag0 : 1;   // +0x16
    unsigned char m_Lit : 1;
};

class Image;

}

extern "C" void __cdecl sub_0026D2D0(pure3d::Shader* shader);   // lets go of a sprite's shader

namespace pure3d {

class Sprite : public DrawablePrimitive
{
public:
    virtual ~Sprite();
    virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10();
    virtual bool vfunc_11();
    char m_pad0C[0x2C];
    int m_ImageCount;          // +0x38
    void* m_Field3C;           // +0x3C
    Image** m_Images;          // +0x40
    Shader* m_Shader;          // +0x44
};

bool Sprite::vfunc_11()
{
    if (m_Shader)
        return m_Shader->m_Lit;
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::Sprite::vfunc_12 (0x0068D620, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns bit 2 of the flags byte at +0x16 of the object pointed to by +0x44, or false if null.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068D620.cpp --va 0x0068D620 --bin pc --match 'vfunc_12@Sprite@pure3d@@|vfunc_12@Sprite@pure3d@'
// bin: pc
// va: 0x0068D620
// what: Returns bit 2 of the flags byte at +0x16 of the object pointed to by +0x44, or false if null.
// how: twin
// unit: byte twin of xb 0x0026CFB0 (pure3d::Sprite::vfunc_12): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Gemini 4 Neon (the xb match), carried over by port_twins.py

struct Field44_0068D620
{
    char m_pad00[0x16];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
    unsigned char m_Flag2 : 1;
};

namespace pure3d {

class Sprite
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
    virtual bool vfunc_12();
    char m_pad04[0x40];
    Field44_0068D620* m_Field44; // +0x44
};

bool Sprite::vfunc_12()
{
    if (m_Field44) {
        return m_Field44->m_Flag2;
    }
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::Sprite::vfunc_08 (0x0068D750, 68 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0068D750
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0068D750.cpp --va 0x0068D750 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@Sprite@pure3d@@|vfunc_08@Sprite@pure3d@' --size 68

// Same machine code as sub_00217720 (Proto 0x00217720), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0068D750 (Proto 0x0068D750, 68 bytes)

struct Unk_0068D750_2 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int, int);
};

struct Unk_0068D750 {
    char m_pad00[0xC];         /* off 0x00 */
    Unk_0068D750_2 *m_Field0C; /* off 0x0C */
};

struct Unk_0068D750_3 {
    char m_pad00[0xC]; /* off 0x00 */
    int m_Field0C;     /* off 0x0C */
};

extern "C" char DAT_00584554[];

class Class_0068D750 {
  public:
    void sub_0068D750();
    void sub_0068D680(int);
    char m_pad00[0x38];         /* off 0x00 */
    int m_Field38;              /* off 0x38 */
    char m_pad3C[0x4];          /* off 0x3C */
    Unk_0068D750_3 **m_Field40; /* off 0x40 */
    Unk_0068D750 *m_Field44;    /* off 0x44 */
    char m_pad48[0x51];         /* off 0x48 */
    bool m_Field99;             /* off 0x99 */
};

void Class_0068D750::sub_0068D750() {
    for (int i = 0; i < m_Field38; ++i) {
        Unk_0068D750_2 *ptr = m_Field44->m_Field0C;
        ptr->vfunc_05((int)DAT_00584554, m_Field40[i]->m_Field0C);
        m_Field99 = true;
        sub_0068D680(i);
    }
}

// ============================================================================
// [VERIFIED] pure3d::Sprite::vfunc_17 (0x0068DEE0, 16 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Sprite::vfunc_16 (Proto 0x0021E9B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Sprite::vfunc_17 (Proto 0x0068DEE0, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00427260(int);
};

namespace pure3d {

class Sprite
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
    virtual void vfunc_17(int a1);
};

void Sprite::vfunc_17(int a1)
{
    ((Object*)a1)->sub_00427260((int)this + 112);
}

}

// ============================================================================
// [VERIFIED] pure3d::Sprite::vfunc_18 (0x0068DEF0, 42 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Sprite::vfunc_17 (Proto 0x0021E9C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Sprite::vfunc_18 (Proto 0x0068DEF0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Sprite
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
    virtual int vfunc_18(int a1);
    char m_pad04[0x84];
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
    int m_Field90; // +0x90
    int m_Field94; // +0x94
};

int Sprite::vfunc_18(int a1)
{
    *(int*)a1 = m_Field88;
    *(int*)(a1 + 4) = m_Field8C;
    *(int*)(a1 + 8) = m_Field90;
    *(int*)(a1 + 12) = m_Field94;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::Sprite::vfunc_10 (0x0068E050, 61 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0068E050
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0068E050.cpp --va 0x0068E050 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@Sprite@pure3d@@|vfunc_10@Sprite@pure3d@' --size 61

// Same machine code as pure3d::Sprite::vfunc_10 (Proto 0x0021EB30), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Sprite::vfunc_10 (Proto 0x0068E050, 61 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0068E050 {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" void __stdcall sub_0068D890(int);

namespace pure3d {

class Sprite {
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
    virtual void vfunc_10(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x34];
    int m_Field44; // +0x44
};

void Sprite::vfunc_10(int arg0) {
    Unk_0068E050 *value;

    sub_0068D890(m_Field44);
    m_Field44 = 0;
    if (arg0) {
        ((Unk_0068E050 *)arg0)->vfunc_00();
    }
    value = (Unk_0068E050 *)m_Field44;
    if (m_Field44) {
        value->vfunc_01();
    }
    m_Field44 = arg0;
    m_Field0C = 1;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::Sprite::vfunc_03 (0x0068E100, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Sprite::vfunc_03 (0x0068E100, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0068DE80(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class Sprite
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Sprite* vfunc_03(int a1);
};

Sprite* Sprite::vfunc_03(int a1)
{
    sub_0068DE80();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

