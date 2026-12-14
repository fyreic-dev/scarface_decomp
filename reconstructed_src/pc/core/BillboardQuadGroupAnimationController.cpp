// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/BillboardQuadGroupAnimationController.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroupAnimationController::vfunc_28 (0x006A2CB0, 30 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the given record's field equals a fixed value.
// ============================================================================
// bin: pc
// va: 0x006A2CB0
// what: Returns true when the given record's field equals a fixed value.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00240460 (Proto 0x00240460), which was matched first;
// its addresses and names were swapped for this function's.
// sub_006A2CB0 (Proto 0x006A2CB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00475142[];

bool __stdcall sub_006A2CB0(int a1)
{
    if (a1) {
        return *(int*)(a1 + 24) == (int)DAT_00475142;
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroupAnimationController::vfunc_03 (0x006A2F30, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::VertexAnimController::vfunc_03 (PC 0x006A1830), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BillboardQuadGroupAnimationController::vfunc_03 (PC 0x006A2F30, 57 bytes)
// Scalar deleting destructor: releases the ref-counted object at +0x34, runs the base
// destructor, and frees the memory when bit 0 of the flags is set.

struct RefCounted
{
    virtual void AddRef();
    virtual void Release();
};

// Releases a ref-counted pointer and clears it.
template <class T>
inline void ReleaseAndClear(T*& ptr)
{
    if (ptr) {
        ptr->Release();
        ptr = 0;
    }
}

extern "C" char DAT_0076BB74[];
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class BillboardQuadGroupAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual BillboardQuadGroupAnimationController* vfunc_03(int flags);
    void sub_0066A7C0();
    char m_pad04[0x30];
    RefCounted* m_Field34; // +0x34
};

BillboardQuadGroupAnimationController* BillboardQuadGroupAnimationController::vfunc_03(int flags)
{
    *(int*)this = (int)DAT_0076BB74;
    ReleaseAndClear(m_Field34);
    sub_0066A7C0();
    if (flags & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroupAnimationController::vfunc_05 (0x006A2F70, 79 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A2F70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A2F70.cpp --va 0x006A2F70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@BillboardQuadGroupAnimationController@pure3d@@|vfunc_05@BillboardQuadGroupAnimationController@pure3d@' --size 79

// Same machine code as pure3d::VertexAnimController::vfunc_05 (0x002A6DF0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BillboardQuadGroupAnimationController::vfunc_05 (0x006A2F70, 79 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    void sub_0066A730(int);
};

struct Unk_006A2F70 {
    int unk00;         /* off 0x0 */
    char pad_04[0x30]; /* off 0x4 */
    int unk34;         /* off 0x34 */
};

struct Unk_006A2F70_2 {
    char pad_00[0x34]; /* off 0x0 */
    int unk34;         /* off 0x34 */
};

extern "C" char DAT_0076BB74[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class BillboardQuadGroupAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int BillboardQuadGroupAnimationController::vfunc_05() {
    Unk_006A2F70_2 *self = (Unk_006A2F70_2 *)this;
    Unk_006A2F70 *obj;
    int value;
    int ptr;

    obj = (Unk_006A2F70 *)sub_006E97D0(56);
    if (obj) {
        ((Object *)obj)->sub_0066A730((int)this);
        obj->unk00 = (int)DAT_0076BB74;
        obj->unk34 = 0;
        value = self->unk34;
        if (value) {
            ((Object *)value)->vfunc_00();
        }
        ptr = obj->unk34;
        if (obj->unk34) {
            ((Object *)ptr)->vfunc_01();
        }
        obj->unk34 = value;
        return (int)obj;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::BillboardQuadGroupAnimationController::vfunc_07 (0x006A2FC0, 63 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A2FC0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A2FC0.cpp --va 0x006A2FC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@BillboardQuadGroupAnimationController@pure3d@@|vfunc_07@BillboardQuadGroupAnimationController@pure3d@' --size 63

// Same machine code as pure3d::BillboardQuadGroupAnimationController::vfunc_07 (Proto 0x0025C950), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BillboardQuadGroupAnimationController::vfunc_07 (Proto 0x006A2FC0, 63 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_006A2FC0 {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_007B9190[];
extern "C" char DAT_007C0C8C[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace pure3d {

class BillboardQuadGroupAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    char m_pad04[0x30];
    int m_Field34; // +0x34
};

void BillboardQuadGroupAnimationController::vfunc_07(int arg0) {
    Unk_006A2FC0 *result, *value;

    result = (Unk_006A2FC0 *)sub_007027CC(arg0, 0, (int)DAT_007B9190, (int)DAT_007C0C8C, 0);
    if (result) {
        result->vfunc_00();
    }
    value = (Unk_006A2FC0 *)m_Field34;
    if (m_Field34) {
        value->vfunc_01();
    }
    m_Field34 = (int)result;
}

} // namespace pure3d

