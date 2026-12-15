// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GameObject.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameObject::vfunc_00 (0x00442000, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GameObject::vfunc_00 (0x00442000, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080F018[];

class GameObject
{
public:
    virtual void* vfunc_00();
};

void* GameObject::vfunc_00()
{
    return DAT_0080F018;
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_10 (0x00442010, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameObject::vfunc_10 (0x000294B0), which was matched first;
// its addresses and names were swapped for this function's.
// GameObject::vfunc_10 (0x00442010, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GameObject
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
    char m_pad04[0x1A];
    unsigned char m_Field1E; // +0x1E
};

void GameObject::vfunc_10()
{
    m_Field1E |= 16;
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_11 (0x00442020, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameObject::vfunc_11 (0x000294C0), which was matched first;
// its addresses and names were swapped for this function's.
// GameObject::vfunc_11 (0x00442020, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GameObject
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
    char m_pad04[0x1A];
    unsigned char m_Field1E; // +0x1E
};

void GameObject::vfunc_11()
{
    m_Field1E &= 239;
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_19 (0x00442030, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets bit 3 of the flags byte at +0x1E from a bool and returns true.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442030.cpp --va 0x00442030 --bin pc --match 'vfunc_19@GameObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00442030
// what: Sets bit 3 of the flags byte at +0x1E from a bool and returns true.
// how: twin
// unit: same source as xb 0x000294D0 (xb_000294D0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class GameObject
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
    virtual bool vfunc_19(bool value);
    char m_pad04[0x1A];
    unsigned char m_Flag0 : 1;   // +0x1E
    unsigned char m_Flag1 : 1;
    unsigned char m_Flag2 : 1;
    unsigned char m_Flag3 : 1;
};

bool GameObject::vfunc_19(bool value)
{
    m_Flag3 = value;
    return true;
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_18 (0x00442050, 9 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads flag bit 3 of the byte at +0x1E.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442050.cpp --va 0x00442050 --bin pc --match 'vfunc_18@GameObject@@|vfunc_18@GameObject@'
// bin: pc
// va: 0x00442050
// what: Reads flag bit 3 of the byte at +0x1E.
// how: twin
// unit: byte twin of xb 0x000294F0 (GameObject::vfunc_18): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'read one flag bit', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_00442050
{
public:
    bool sub_00442050();
    char m_pad00[0x1E];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
    unsigned char m_Flag2 : 1;
    unsigned char m_Flag3 : 1;
};

bool Class_00442050::sub_00442050()
{
    return m_Flag3;
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_29 (0x00442060, 24 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00442060
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00442060.cpp --va 0x00442060 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@GameObject@@|vfunc_29@GameObject@' --size 24

// unit: byte twin of xb 0x00029500 (GameObject::vfunc_29): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_00442060 {
    int unk00; /* off 0x00 */
    int unk04; /* off 0x04 */
    int unk08; /* off 0x08 */
};

class GameObject {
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
    virtual int vfunc_29(int a1);
    char m_pad04[0x60];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
};

int GameObject::vfunc_29(int arg0) {
    Unk_00442060 *ptr = (Unk_00442060 *)arg0;
    int result;

    m_Field64 = ptr->unk00;
    m_Field68 = ptr->unk04;
    result = ptr->unk08;
    m_Field6C = result;
    return result;
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_32 (0x00442090, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: GameObject: copies the 4x4 matrix argument to +0x34 and sets roll (+0x30) to atan2 of its elements +0x04 and +0x14.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442090.cpp --va 0x00442090 --bin pc --match 'vfunc_32@GameObject@'
// bin: pc
// va: 0x00442090
// what: GameObject: copies the 4x4 matrix argument to +0x34 and sets roll (+0x30) to atan2 of its elements +0x04 and +0x14.
// how: twin
// unit: byte twin of xb 0x00029540 (xb_00029540): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" double atan2(double, double);
#pragma intrinsic(atan2)

struct Matrix
{
    float m[4][4];
};

class GameObject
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
    virtual void vfunc_32(const Matrix& matrix);
    char m_pad04[0x2C];
    float m_roll;         // +0x30
    Matrix m_Field34;     // +0x34
};

void GameObject::vfunc_32(const Matrix& matrix)
{
    m_Field34 = matrix;
    m_roll = (float)atan2(matrix.m[0][1], matrix.m[1][1]);
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_35 (0x004420C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns a copy of the three-number vector at +0x64.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004420C0.cpp --va 0x004420C0 --bin pc --match 'vfunc_35@GameObject@@|vfunc_35@GameObject@'
// bin: pc
// va: 0x004420C0
// what: Returns a copy of the three-number vector at +0x64.
// how: twin
// unit: byte twin of xb 0x00029570 (GameObject::vfunc_35): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'return a vector field', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

struct Vector_004420C0 { float x, y, z; };

class Class_004420C0
{
public:
    Vector_004420C0 sub_004420C0();
    char m_pad00[0x64];
    Vector_004420C0 m_Field64; // +0x64
};

Vector_004420C0 Class_004420C0::sub_004420C0()
{
    return m_Field64;
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_30 (0x00442160, 239 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Builds an orientation from a direction with a forward fallback and an optional extra rotation.
// ============================================================================
// bin: pc
// va: 0x00442160
// what: Builds an orientation from a direction with a forward fallback and an optional extra rotation.
// how: read
// tool: claude-haiku
extern "C" float DAT_0072F994;
extern "C" float DAT_007367A0;

struct Vec3 {
    float x, y, z;
    float sub_006605D0();
};

namespace math {
struct Matrix {
    float m[16];
    void sub_006608C0();
};
}

struct Opaque {
    void sub_00660A30(float v);
};

struct Field34 {
    void sub_00660D10(Vec3* a, Vec3* b);
    void sub_006614D0(Vec3* a, Field34* self);
};

class Class_00442160
{
public:
    void sub_00442160(float* a1);
    char m_pad00[0x30];
    float m_Field30;
    Field34 m_Field34;
};

void Class_00442160::sub_00442160(float* a1)
{
    Vec3 a = *(Vec3*)a1;
    if (a1[0] == DAT_0072F994 && a1[1] == DAT_0072F994 && a1[2] == DAT_0072F994) {
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 1.0f;
    } else {
        a.sub_006605D0();
    }
    Vec3 b;
    b.x = 0.0f;
    b.y = 1.0f;
    b.z = 0.0f;
    m_Field34.sub_00660D10(&a, &b);
    float t = m_Field30;
    unsigned int* bits = (unsigned int*)&t;
    *bits &= 0x7fffffff;
    if (t <= DAT_007367A0) {
        return;
    }
    math::Matrix m;
    m.sub_006608C0();
    ((Opaque*)((char*)&m))->sub_00660A30(m_Field30);
    m_Field34.sub_006614D0((Vec3*)((char*)&m), &m_Field34);
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_31 (0x00442250, 80 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores the new value and notifies the handler with the current position when it changes by more than a tolerance.
// ============================================================================
// bin: pc
// va: 0x00442250
// what: Stores the new value and notifies the handler with the current position when it changes by more than a tolerance.
// how: read
// tool: claude-haiku
extern "C" float DAT_007367A0;

struct Vec_00442250
{
    float x;
    float y;
    float z;
};

class Class_00442250
{
public:
    void sub_00442250(float a1);
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(Vec_00442250* p);
    char m_pad04[0x2c];
    float m_Field30; // +0x30
    char m_pad34[0x20];
    Vec_00442250 m_Field54; // +0x54
};

void Class_00442250::sub_00442250(float a1)
{
    float d;
    d = a1 - m_Field30;
    *(unsigned int*)&d &= 0x7fffffffu;
    if (d <= DAT_007367A0) {
        return;
    }
    Vec_00442250 v = m_Field54;
    m_Field30 = a1;
    v30(&v);
}

// ============================================================================
// [VERIFIED] GameObject::vfunc_01 (0x005181D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GameObject::vfunc_01 (0x005181D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00442080(void);
extern "C" void __cdecl sub_0043CE70(int);

class GameObject
{
public:
    virtual void vfunc_00();
    virtual GameObject* vfunc_01(int a1);
};

GameObject* GameObject::vfunc_01(int a1)
{
    sub_00442080();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

