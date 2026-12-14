// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Camera.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Camera::vfunc_30 (0x0069E730, 48 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies a stored 64-byte block into place, sets a flag, runs a helper, and bumps a counter.
// ============================================================================
// bin: pc
// va: 0x0069E730
// what: Copies a stored 64-byte block into place, sets a flag, runs a helper, and bumps a counter.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069E730.cpp --va 0x0069E730 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@Camera@pure3d@@|vfunc_30@Camera@pure3d@' --size 48

struct Unk_0069E730_2 {
    int unk00[16]; /* off 0x00 */
    void sub_00660F70();
};

class Class_0069E730 {
  public:
    void sub_0069E730();
    char m_pad00[0x4C];       /* off 0x00 */
    Unk_0069E730_2 m_Field4C; /* off 0x4C */
    Unk_0069E730_2 m_Field8C; /* off 0x8C */
    bool m_FieldCC;           /* off 0xCC */
    char m_padCD[0xB];        /* off 0xCD */
    int m_FieldD8;            /* off 0xD8 */
};

void Class_0069E730::sub_0069E730() {
    m_Field4C = m_Field8C;
    m_FieldCC = true;
    m_Field4C.sub_00660F70();
    m_FieldD8 += 1;
}

// ============================================================================
// [VERIFIED] pure3d::Camera::vfunc_03 (0x0069E940, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LOSManager::LOSManagerFlowClient::vfunc_00 (0x000179C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Camera::vfunc_03 (0x0069E940, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0076B55C[];
extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_0043D6E0(void);

namespace pure3d {

class Camera
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Camera* vfunc_03(int a1);
};

Camera* Camera::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076B55C;
    sub_0043D6E0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

