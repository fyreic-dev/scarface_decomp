// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ShadowMesh.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ShadowMesh::vfunc_05 (0x006A43A0, 55 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A43A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A43A0.cpp --va 0x006A43A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ShadowMesh@pure3d@@|vfunc_05@ShadowMesh@pure3d@' --size 55

// Same machine code as pure3d::ShadowMesh::vfunc_05 (0x00292630), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowMesh::vfunc_05 (0x006A43A0, 55 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_00683BA0(int);
};

struct Unk_006A43A0 {
    int unk00;         /* off 0x0 */
    char pad_04[0x4C]; /* off 0x4 */
    bool unk50;        /* off 0x50 */
    char pad_51[0x3];  /* off 0x51 */
    int unk54;         /* off 0x54 */
    char pad_58[0x4];  /* off 0x58 */
};

extern "C" char DAT_0076BF1C[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ShadowMesh {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ShadowMesh::vfunc_05() {
    int result;

    result = sub_006E97D0(88);
    if (result) {
        ((Object *)result)->sub_00683BA0((int)this);
        ((Unk_006A43A0 *)result)->unk50 = false;
        ((Unk_006A43A0 *)result)->unk54 = 0;
        ((Unk_006A43A0 *)result)->unk00 = (int)DAT_0076BF1C;
        return result;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ShadowMesh::vfunc_31 (0x006A4470, 36 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A4470
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A4470.cpp --va 0x006A4470 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@ShadowMesh@pure3d@@|vfunc_31@ShadowMesh@pure3d@' --size 36

// Same machine code as pure3d::ShadowMesh::vfunc_29 (Proto 0x0024F020), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowMesh::vfunc_31 (Proto 0x006A4470, 36 bytes)

namespace pure3d {

struct Unk_006A4470_2 {
    char pad_00[0x4C]; /* off 0x0 */
    bool unk4C;        /* off 0x4C */
    char pad_4D[0x0F]; /* off 0x4D */
    int unk5C;         /* off 0x5C */
    int unk60;         /* off 0x60 */
    int unk64;         /* off 0x64 */
};

struct Unk_006A4470 {
    Unk_006A4470_2 *unk00; /* off 0x0 */
};

struct Unk_006A4470_3 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

class ShadowMesh {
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
    virtual int vfunc_31(bool a1, int a2);
    char m_pad04[0x40];
    int m_Field44; // +0x44
};

int ShadowMesh::vfunc_31(bool arg0, int arg1) {
    Unk_006A4470_2 *result;
    Unk_006A4470_3 *ptr;

    result = ((Unk_006A4470 *)m_Field44)->unk00;
    result->unk4C = arg0;
    ptr = (Unk_006A4470_3 *)arg1;
    result->unk5C = ptr->unk00;
    result->unk60 = ptr->unk04;
    result->unk64 = ptr->unk08;
    return (int)result;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ShadowMesh::vfunc_34 (0x006A44B0, 15 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A44B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A44B0.cpp --va 0x006A44B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_34@ShadowMesh@pure3d@@|vfunc_34@ShadowMesh@pure3d@' --size 15

// Same machine code as pure3d::ShadowMesh::vfunc_32 (Proto 0x0024F050), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowMesh::vfunc_34 (Proto 0x006A44B0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ShadowMesh {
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
    virtual int vfunc_34(int a1);
    char m_pad04[0x40];
    int m_Field44; // +0x44
};

int ShadowMesh::vfunc_34(int a1) {
    int value;

    value = m_Field44;
    *(int *)(*(int *)m_Field44 + 72) = a1;
    return value;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ShadowMesh::vfunc_30 (0x006A44C0, 10 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ShadowMesh::vfunc_28 (Proto 0x0024F070), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowMesh::vfunc_30 (Proto 0x006A44C0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0064F920();
};

namespace pure3d {

class ShadowMesh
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
    char m_pad04[0x40];
    int m_Field44; // +0x44
};

void ShadowMesh::vfunc_30()
{
    ((Object*)*(int*)m_Field44)->sub_0064F920();
}

}

