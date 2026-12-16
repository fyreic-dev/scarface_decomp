// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/VectorCamera.cpp (21 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 21 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_30 (0x00675510, 142 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Rebuilds the camera transform from two vectors when needed, copies the position and marks the cached transform current.
// ============================================================================
// bin: pc
// va: 0x00675510
// what: Rebuilds the camera transform from two vectors when needed, copies the position and marks the cached transform current.
// tool: Portal starter and permuter, checked by OpenAI Codex GPT-6

// pure3d::VectorCamera::vfunc_30 (PC 0x00675510, 142 bytes)
// Names and types inferred from the disassembly are provisional.

#include <string.h>

struct Field4C
{
    void sub_00660F70();
};

struct Field8C
{
    void sub_00660D10(int, int);
};

struct FieldE8
{
    void sub_00660640();
};

namespace pure3d {

class VectorCamera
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
    char m_pad04[0x48];
    Field4C m_Field4C; // +0x4C
    char m_pad4D[0x3F];
    Field8C m_Field8C; // +0x8C
    char m_pad8D[0x2F];
    int m_FieldBC; // +0xBC
    int m_FieldC0; // +0xC0
    int m_FieldC4; // +0xC4
    char m_padC8[0x4];
    unsigned char m_FieldCC; // +0xCC
    char m_padCD[0xB];
    int m_FieldD8; // +0xD8
    int m_FieldDC; // +0xDC
    int m_FieldE0; // +0xE0
    int m_FieldE4; // +0xE4
    FieldE8 m_FieldE8; // +0xE8
    char m_padE9[0xB];
    FieldE8 m_FieldF4; // +0xF4
};

void VectorCamera::vfunc_30()
{
    if (!m_FieldCC) {
        m_FieldE8.sub_00660640();
        m_FieldF4.sub_00660640();
        m_Field8C.sub_00660D10((int)(&m_FieldE8), (int)(&m_FieldF4));
        m_FieldBC = m_FieldDC;
        int& ref1 = m_FieldC0;
        int& ref2 = m_FieldE0;
        ref1 = ref2;
        m_FieldC4 = m_FieldE4;
        memcpy(&m_Field4C, &m_Field8C, 64);
        m_Field4C.sub_00660F70();
        m_FieldD8 += 1;
        m_FieldCC = 1;
        return;
    }
    m_FieldCC = 1;
}

}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_03 (0x006755A0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LOSManager::LOSManagerFlowClient::vfunc_00 (0x000179C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::VectorCamera::vfunc_03 (0x006755A0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007695F4[];
extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_0069E240(void);

namespace pure3d {

class VectorCamera
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual VectorCamera* vfunc_03(int a1);
};

VectorCamera* VectorCamera::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_007695F4;
    sub_0069E240();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_08 (0x0069E250, 21 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069E250
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069E250.cpp --va 0x0069E250 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@VectorCamera@pure3d@@|vfunc_08@VectorCamera@pure3d@' --size 21

// Same machine code as pure3d::VectorCamera::vfunc_08 (Proto 0x00247910), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::VectorCamera::vfunc_08 (Proto 0x0069E250, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0069E250 {
    int unk00; /* off 0x0 */
};

struct Unk_0069E250_2 {
    int unk00; /* off 0x0 */
};

namespace pure3d {

class VectorCamera {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1, int a2);
    char m_pad04[0xC];
    int m_Field10; // +0x10
    int m_Field14; // +0x14
};

int VectorCamera::vfunc_08(int arg0, int arg1) {
    Unk_0069E250 *ptr0 = (Unk_0069E250 *)arg0;
    Unk_0069E250_2 *ptr1 = (Unk_0069E250_2 *)arg1;
    int result;

    ptr0->unk00 = m_Field10;
    result = m_Field14;
    ptr1->unk00 = m_Field14;
    return result;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_13 (0x0069E270, 252 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069E270
// tool: Claude Opus 5.5

struct Plane
{
    __forceinline void Set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    float x, y, z, w;
};

namespace pure3d {

class VectorCamera
{
public:
    void vfunc_13(int a1, Plane* a2);
    char m_pad00[0x1C];
    float m_Field1C; // +0x1C
    float m_Field20; // +0x20
    char m_pad24[0x8];
    float m_Field2C; // +0x2C
    float m_Field30; // +0x30
    float m_Field34; // +0x34
    float m_Field38; // +0x38
    float m_Field3C; // +0x3C
    float m_Field40; // +0x40
    float m_Field44; // +0x44
    float m_Field48; // +0x48
};

void VectorCamera::vfunc_13(int a1, Plane* a2)
{
    switch (a1) {
    case 1:
        a2->x = 0.0f;
        a2->y = 0.0f;
        a2->z = -1.0f;
        a2->w = m_Field1C;
        break;
    case 2:
        a2->x = 0.0f;
        a2->y = 0.0f;
        a2->z = 1.0f;
        a2->w = -m_Field20;
        break;
    case 4:
        a2->Set(0.0f, m_Field3C, m_Field40, 0.0f);
        break;
    case 8:
        a2->Set(0.0f, m_Field44, m_Field48, 0.0f);
        break;
    case 16:
        a2->Set(m_Field2C, 0.0f, m_Field30, 0.0f);
        break;
    case 32:
        a2->Set(m_Field34, 0.0f, m_Field38, 0.0f);
        break;
    }
}

}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_14 (0x0069E370, 41 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::VectorCamera::vfunc_14 (Proto 0x00247A30), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::VectorCamera::vfunc_14 (Proto 0x0069E370, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_006672E0(int);
};

namespace pure3d {

class VectorCamera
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
    virtual void vfunc_13(int, int);
    virtual void vfunc_14(int a1, int a2);
    virtual void vfunc_15();
    virtual int vfunc_16();
};

void VectorCamera::vfunc_14(int a1, int a2)
{
    vfunc_13(a1, a2);
    ((Object*)a2)->sub_006672E0(vfunc_16());
}

}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_15 (0x0069E3A0, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069E3A0.cpp --va 0x0069E3A0 --bin pc --match 'vfunc_15@VectorCamera@pure3d@@|vfunc_15@VectorCamera@pure3d@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0069E3A0
// unit: same source as xb 0x0028BC00 (pure3d::VectorCamera::vfunc_15): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// pure3d::VectorCamera::vfunc_15 (0x0028BC00, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class VectorCamera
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
    virtual void* vfunc_15();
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
    char m_pad04[0x48];
    int m_Field4C; // +0x4C
    char m_pad50[0x7C];
    bool m_FieldCC; // +0xCC
};

void* VectorCamera::vfunc_15()
{
    if (!m_FieldCC) {
        vfunc_30();
    }
    return &m_Field4C;
}

}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_16 (0x0069E3C0, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069E3C0.cpp --va 0x0069E3C0 --bin pc --match 'vfunc_16@VectorCamera@pure3d@@|vfunc_16@VectorCamera@pure3d@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0069E3C0
// unit: same source as xb 0x0028BC20 (pure3d::VectorCamera::vfunc_16): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// pure3d::VectorCamera::vfunc_16 (0x0028BC20, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class VectorCamera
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
    virtual void* vfunc_16();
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
    char m_pad04[0x88];
    int m_Field8C; // +0x8C
    char m_pad90[0x3C];
    bool m_FieldCC; // +0xCC
};

void* VectorCamera::vfunc_16()
{
    if (!m_FieldCC) {
        vfunc_30();
    }
    return &m_Field8C;
}

}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_17 (0x0069E3E0, 20 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the object's virtual query for this value returns zero.
// ============================================================================
// bin: pc
// va: 0x0069E3E0
// what: Returns true when the object's virtual query for this value returns zero.
// tool: claude-haiku
class Class_0069E3E0
{
public:
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {}
    virtual void v04() {} virtual void v05() {} virtual void v06() {} virtual void v07() {}
    virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {}
    virtual int v23(int) { return 0; }

    int sub_0069E3E0(int a1);
};

int Class_0069E3E0::sub_0069E3E0(int a1)
{
    int r = v23(a1);
    return r == 0;
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_19 (0x0069E400, 146 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the point lies inside the object's bounding limits and all of its side planes.
// ============================================================================
// bin: pc
// va: 0x0069E400
// what: Returns true when the point lies inside the object's bounding limits and all of its side planes.
// how: read
// tool: claude-haiku
class Class_0069E400 {
public:
    bool sub_0069E400(float* a1, float a2);
    char m_pad00[0x1C];
    float m_1C;
    float m_20;
    char m_pad24[0x8];
    float m_2C;
    float m_30;
    float m_34;
    float m_38;
    float m_3C;
    float m_40;
    float m_44;
    float m_48;
};

bool Class_0069E400::sub_0069E400(float* a1, float a2) {
    if (a2 + a1[2] < m_1C) return false;
    if (a1[2] - a2 > m_20) return false;
    if (m_2C * a1[0] + m_30 * a1[2] > a2) return false;
    if (m_34 * a1[0] + m_38 * a1[2] > a2) return false;
    if (m_40 * a1[2] + m_3C * a1[1] > a2) return false;
    if (m_48 * a1[2] + m_44 * a1[1] > a2) return false;
    return true;
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_18 (0x0069E4A0, 153 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Checks whether a point is within the object's extents and side planes, returning true only if it passes every test.
// ============================================================================
// bin: pc
// va: 0x0069E4A0
// what: Checks whether a point is within the object's extents and side planes, returning true only if it passes every test.
// how: read
// tool: claude-haiku
// Scarface sub_0069E4A0 attempt
#define F(T, o) (*(T*)((char*)this + (o)))

class Self {
public:
  bool sub_0069E4A0(float* p);
};

bool Self::sub_0069E4A0(float* p) {
  float t = p[3];
  if (t + p[2] < F(float, 0x1c)) return false;
  if (p[2] - t > F(float, 0x20)) return false;
  if (F(float, 0x30) * p[2] + F(float, 0x2c) * p[0] > t) return false;
  if (F(float, 0x38) * p[2] + F(float, 0x34) * p[0] > t) return false;
  if (F(float, 0x40) * p[2] + F(float, 0x3c) * p[1] > t) return false;
  if (F(float, 0x48) * p[2] + F(float, 0x44) * p[1] > t) return false;
  return true;
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_20 (0x0069E540, 57 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Fetches a vector from the sub-object for the input and passes it to the virtual handler, initializing first if needed.
// ============================================================================
// bin: pc
// va: 0x0069E540
// what: Fetches a vector from the sub-object for the input and passes it to the virtual handler, initializing first if needed.
// how: read
// tool: claude-haiku
// sub_0069E540 (0x0069E540, 57 bytes)

struct Vec3_0069E540 { int x, y, z; };

class Sub4C_0069E540
{
public:
    void sub_006610F0(int a1, Vec3_0069E540* a2);
    char m_pad[0x80];
};

class Class_0069E540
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
    virtual void vfunc_17(Vec3_0069E540*);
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
    void sub_0069E540(int a1);
    char m_pad04[0x48];
    Sub4C_0069E540 m_Field4C; // +0x4C
    bool m_FieldCC; // +0xCC
};

void Class_0069E540::sub_0069E540(int a1)
{
    Vec3_0069E540 local;

    if (!m_FieldCC) {
        vfunc_30();
    }
    m_Field4C.sub_006610F0(a1, &local);
    vfunc_17(&local);
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_22 (0x0069E580, 62 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Fetches a vector for the input and passes it with a second value to the virtual handler, initializing first if needed.
// ============================================================================
// bin: pc
// va: 0x0069E580
// what: Fetches a vector for the input and passes it with a second value to the virtual handler, initializing first if needed.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069E580.cpp --va 0x0069E580 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_22@VectorCamera@pure3d@@|vfunc_22@VectorCamera@pure3d@' --size 62

class Sub4C {
  public:
    void sub_006610F0(int, int);
    int m_Field00;
};

class Class_0069E580 {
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
    virtual void vfunc_19(int, int);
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
    void sub_0069E580(int arg0, int arg1);
    char m_pad04[0x48]; /* off 0x4 */
    Sub4C m_Field4C;    /* off 0x4C */
    char m_pad50[0x7C]; /* off 0x50 */
    bool m_FieldCC;     /* off 0xCC */
};

void Class_0069E580::sub_0069E580(int arg0, int arg1) {
    struct {
        int x, y, z;
    } value;

    if (!m_FieldCC) {
        vfunc_30();
    }
    m_Field4C.sub_006610F0(arg0, (int)(&value));
    vfunc_19((int)(&value), arg1);
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_21 (0x0069E5C0, 57 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Fetches a four-value result for the input and passes it to the virtual handler, initializing first if needed.
// ============================================================================
// bin: pc
// va: 0x0069E5C0
// what: Fetches a four-value result for the input and passes it to the virtual handler, initializing first if needed.
// how: read
// tool: claude-haiku
class Sub_0069E5C0
{
public:
    void sub_006611F0(int a, int *p);
};

class Class_0069E5C0
{
public:
    virtual void v00(void); virtual void v01(void); virtual void v02(void); virtual void v03(void); virtual void v04(void); virtual void v05(void); virtual void v06(void); virtual void v07(void); virtual void v08(void); virtual void v09(void);
    virtual void v10(void); virtual void v11(void); virtual void v12(void); virtual void v13(void); virtual void v14(void); virtual void v15(void); virtual void v16(void); virtual void v17(void);
    virtual void vfunc_18(int *p);
    virtual void v19(void); virtual void v20(void); virtual void v21(void); virtual void v22(void); virtual void v23(void); virtual void v24(void); virtual void v25(void); virtual void v26(void); virtual void v27(void); virtual void v28(void); virtual void v29(void);
    virtual void vfunc_30(void);
    void sub_0069E5C0(int a1);
    char m_pad04[0x48];
    int m_Field4C; // +0x4C
    char m_pad50[0x7C];
    bool m_FieldCC; // +0xCC
};

void Class_0069E5C0::sub_0069E5C0(int a1)
{
    int local[4];

    if (!m_FieldCC) {
        vfunc_30();
    }
    ((Sub_0069E5C0*)((char*)this + 0x4C))->sub_006611F0(a1, local);
    vfunc_18(local);
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_23 (0x0069E600, 140 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Computes a bit mask describing which side of a set of limits the given point lies on.
// ============================================================================
// bin: pc
// va: 0x0069E600
// what: Computes a bit mask describing which side of a set of limits the given point lies on.
// tool: claude-haiku
extern "C" int __fastcall sub_0069E600(char* self, int dummy, float* v) {
  float A = *(float*)(self + 0x24) * v[0];
  float B = *(float*)(self + 0x28) * v[1];
  float z = v[2];
  int r = 0;
  if (z > *(float*)(self + 0x20)) {
    r = 2;
  } else if (z < *(float*)(self + 0x1c)) {
    r = 1;
  }
  if (B > z) {
    r |= 4;
  } else if (-B > z) {
    r |= 8;
  }
  if (A > z) {
    r |= 0x20;
  } else if (-A > z) {
    r |= 0x10;
  }
  return r;
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_24 (0x0069E690, 51 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies three stored values to the output, first calling a refresh hook if the flag is not set.
// ============================================================================
// bin: pc
// va: 0x0069E690
// what: Copies three stored values to the output, first calling a refresh hook if the flag is not set.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_0027F2A0 (Proto 0x0027F2A0), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0069E690 (Proto 0x0069E690, 51 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_0069E690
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
    void sub_0069E690(int a1);
    char m_pad04[0xB8];
    int m_FieldBC; // +0xBC
    int m_FieldC0; // +0xC0
    int m_FieldC4; // +0xC4
    char m_padC8[0x4];
    bool m_FieldCC; // +0xCC
};

void Class_0069E690::sub_0069E690(int a1)
{
    if (!m_FieldCC) {
        vfunc_30();
    }
    *(int*)a1 = m_FieldBC;
    *(int*)(a1 + 4) = m_FieldC0;
    *(int*)(a1 + 8) = m_FieldC4;
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_26 (0x0069E6D0, 86 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks a state value and runs update hooks on the owner and a second object when they need refresh.
// ============================================================================
// bin: pc
// va: 0x0069E6D0
// what: Checks a state value and runs update hooks on the owner and a second object when they need refresh.
// tool: claude-haiku
extern "C" struct Obj1* DAT_00831680;
extern "C" struct Obj2* DAT_00831684;
struct Shorty { short w; };

struct Obj1 {
virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
virtual void d20(); virtual void d21(); virtual void d22(); virtual Shorty* d23();
};
struct Obj2 {
virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
virtual void d30(int a, int b, int c, int d);
};
struct Self {
virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6();
virtual void d7(int a, int b);
virtual void d8(); virtual void d9();
virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
virtual void d30();
char p4[8]; int f0c; int f10; int f14; int f18; int f1c; int f20; char p24[0xa8]; unsigned char bcc; char p_cd[7]; short sd4;
};

extern "C" void __fastcall sub_0069E6D0(Self* s, int unused) {
    Obj1* g = DAT_00831680;
    Shorty* r = g->d23();
    if (r->w != s->sd4) {
        s->d7(s->f10, s->f14);
    }
    if (!s->bcc) {
        s->d30();
    }
    Obj2* h = DAT_00831684;
    h->d30(s->f1c, s->f20, s->f0c, s->f18);
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_29 (0x0069E760, 109 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Computes two output triples by dividing the input pair by stored scale combinations and preserving a distinct scalar in each output.
// ============================================================================
// bin: pc
// va: 0x0069E760
// what: Computes two output triples by dividing the input pair by stored scale combinations and preserving a distinct scalar in each output.
// tool: claude-haiku
// how: read

extern "C" float DAT_00763ffc;
extern "C" float DAT_007644ec;

struct Q_0069E760 {
    float x;
    float y;
    int z;
};

class Self_0069E760 {
public:
    void sub_0069E760(float* a, Q_0069E760* o1, Q_0069E760* o2);
    char pad0[0x1c];
    float m1c;
    float m20;
    float m24;
    float m28;
};

void Self_0069E760::sub_0069E760(float* a, Q_0069E760* o1, Q_0069E760* o2) {
    float x = DAT_00763ffc / m1c;
    float y = DAT_00763ffc / m20;
    float p1 = x * m24;
    o1->x = a[0] / (p1 * DAT_007644ec);
    float p2 = x * m28;
    o1->y = a[1] / (p2 * DAT_007644ec);
    o1->z = *(int*)&m1c;
    float p3 = y * m24;
    o2->x = a[0] / (p3 * DAT_007644ec);
    float p4 = y * m28;
    o2->y = a[1] / (p4 * DAT_007644ec);
    o2->z = *(int*)&m20;
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_28 (0x0069E7D0, 69 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Splits an input into two values through a virtual query and passes each one to a virtual handler with its own parameter.
// ============================================================================
// bin: pc
// va: 0x0069E7D0
// what: Splits an input into two values through a virtual query and passes each one to a virtual handler with its own parameter.
// how: read
// tool: claude-haiku
class Class_0069E7D0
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
    virtual void vfunc_27(int* p, int v);
    virtual void vfunc_28();
    virtual void vfunc_29(int a, int* p, int* q);
    void sub_0069E7D0(int a1, int a2, int a3);
};

void Class_0069E7D0::sub_0069E7D0(int a1, int a2, int a3)
{
    int l[6];
    vfunc_29(a1, &l[0], &l[3]);
    vfunc_27(&l[0], a2);
    vfunc_27(&l[3], a3);
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_27 (0x0069E820, 42 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069E820
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::VectorCamera::vfunc_27 (PC 0x0069E820, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field8C
{
    void sub_006610F0(int, int);
};

namespace pure3d {

class VectorCamera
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
    virtual void vfunc_27(int a1, int a2);
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    char m_pad04[0x88];
    Field8C m_Field8C; // +0x8C
    char m_pad8D[0x3F];
    unsigned char m_FieldCC; // +0xCC
};

void VectorCamera::vfunc_27(int a1, int a2)
{
    if (!m_FieldCC) {
        vfunc_30();
    }
    m_Field8C.sub_006610F0(a1, a2);
}

}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_07 (0x0069E970, 287 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069E970
// what: Sets a camera's field of view and aspect: keeps the angle (turned from a horizontal one when
// what: flagged), the projection scales, and the four side planes' normals from the half angle.
// tool: Claude Opus 5.5

// Sine and cosine of one angle at once. The compiler never emits fsincos from C++; the game's math
// library used it directly, and so does this helper (AGENTS.md rule 3, the fsincos exception).
inline void SinCos(float angle, float* sine, float* cosine)
{
    __asm {
        fld angle
        fsincos
        mov edx, cosine
        fstp dword ptr [edx]
        mov edx, sine
        fstp dword ptr [edx]
    }
}

extern "C" double __cdecl tan(double);
extern "C" double __cdecl atan(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(tan, atan, sqrt)

// The display's description.
struct Class_0069E970_Display
{
    short m_Field00;
    char m_Pad02[6];
    float m_Field08;
    float m_Field0C;
    float m_Width;      // +0x10
    float m_Height;     // +0x14
};

class Class_0069E970_Context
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
    virtual Class_0069E970_Display* GetDisplay();
};

extern "C" Class_0069E970_Context* DAT_00831680;

namespace pure3d {
class VectorCamera
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void SetFOV(float fov, float aspect);
    char m_Pad04[8];
    float m_FOV;                // +0x0C
    float m_RequestedFOV;       // +0x10
    float m_Aspect;             // +0x14
    float m_Field18;            // +0x18
    char m_Pad1C[8];
    float m_Field24;            // +0x24
    float m_Field28;            // +0x28
    float m_Planes[8];          // +0x2C
    char m_Pad4C[0x81];
    bool m_HorizontalFOV;       // +0xCD
    char m_PadCE[2];
    float m_Field0D0;           // +0xD0
    short m_Field0D4;           // +0xD4
};
}

void pure3d::VectorCamera::SetFOV(float fov, float aspect)
{
    Class_0069E970_Display* display = DAT_00831680->GetDisplay();
    m_Field0D4 = display->m_Field00;
    if (m_HorizontalFOV) {
        float t = (float)tan(fov * 0.5f) * 0.75f;
        m_FOV = (float)(2.0 * atan((t * (display->m_Field08 / display->m_Field0C)) / display->m_Field08 * display->m_Width));
    } else {
        m_FOV = fov;
    }
    m_RequestedFOV = fov;
    m_Aspect = aspect;
    float ratio = display->m_Width / display->m_Height;
    m_Field18 = ratio * m_Field0D0 * aspect;
    float t = (float)tan(m_FOV * 0.5f);
    m_Field24 = 1.0f / t;
    m_Field28 = m_Field24 * m_Field18;
    float sine;
    float cosine;
    SinCos(m_FOV * 0.5f, &sine, &cosine);
    float u = t / m_Field18;
    float n = 1.0f / (float)sqrt(u * u + 1.0f);
    float un = u * n;
    m_Planes[0] = -cosine;
    m_Planes[1] = -sine;
    m_Planes[2] = cosine;
    m_Planes[3] = -sine;
    m_Planes[4] = n;
    m_Planes[5] = -un;
    m_Planes[6] = -n;
    m_Planes[7] = -un;
}

// ============================================================================
// [VERIFIED] pure3d::VectorCamera::vfunc_25 (0x0069EA90, 65 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies the 64-byte input through two stored blocks, sets a ready flag, applies the block's update, and bumps a counter.
// ============================================================================
// bin: pc
// va: 0x0069EA90
// what: Copies the 64-byte input through two stored blocks, sets a ready flag, applies the block's update, and bumps a counter.
// how: read
// tool: claude-haiku
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

struct Blob_0069EA90
{
    int v[16];
    void sub_00660F70();
};

class Class_0069EA90
{
public:
    void sub_0069EA90(Blob_0069EA90* a1);
    char m_pad00[0x4C];
    Blob_0069EA90 m_Field4C;
    Blob_0069EA90 m_Field8C;
    bool m_FieldCC;
    char m_padCD[0xB];
    int m_FieldD8;
};

void Class_0069EA90::sub_0069EA90(Blob_0069EA90* a1)
{
    memcpy(&m_Field8C, a1, 64);
    memcpy(&m_Field4C, &m_Field8C, 64);
    m_FieldCC = true;
    m_Field4C.sub_00660F70();
    m_FieldD8 += 1;
}

