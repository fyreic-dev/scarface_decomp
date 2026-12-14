// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/TextureAnimationController.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::TextureAnimationController::vfunc_28 (0x006A2AC0, 36 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A2AC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A2AC0.cpp --va 0x006A2AC0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_28@TextureAnimationController@pure3d@@|vfunc_28@TextureAnimationController@pure3d@' --size 36

// sub_006A2AC0 (Proto 0x006A2AC0, 36 bytes)

extern "C" char DAT_00584554[];

struct Unk_006A2AC0 {
    char pad_00[0x18]; /* off 0x0 */
    int unk18;         /* off 0x18 */
    char pad_1C[0x8];  /* off 0x1C */
    int unk24;         /* off 0x24 */
};

bool __stdcall sub_006A2AC0(int a1) {
    Unk_006A2AC0 *obj = (Unk_006A2AC0 *)a1;

    if (a1) {
        if (obj->unk24 > 0) {
            return obj->unk18 == (int)DAT_00584554;
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::TextureAnimationController::vfunc_09 (0x006A2AF0, 149 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A2AF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A2AF0.cpp --va 0x006A2AF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@TextureAnimationController@pure3d@@|vfunc_09@TextureAnimationController@pure3d@' --size 149

// origin-tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_006A2AF0 (PC 0x006A2AF0, 149 bytes)

struct Field30
{
    int sub_0066DF70(int);
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int, int);
    int sub_0066DF10(int);
    void sub_0066FDC0(int, int);
};

struct Unk_006A2AF0_2
{
    char pad_00[0xC]; /* off 0x0 */
    int unk0C; /* off 0xC */
};

struct Unk_006A2AF0_3
{
    char pad_00[0x8]; /* off 0x0 */
    int unk08; /* off 0x8 */
    char pad_0C[0x4]; /* off 0xC */
};

struct Unk_006A2AF0_5
{
    char pad_00[0xC]; /* off 0x0 */
    int unk0C; /* off 0xC */
};

struct Unk_006A2AF0_4
{
    char pad_00[0xC]; /* off 0x0 */
    int unk0C; /* off 0xC */
    int unk10; /* off 0x10 */
};

extern "C" char DAT_007B9190[];
extern "C" char DAT_007C0260[];
extern "C" char DAT_007F24FC[];
extern "C" char DAT_007F2748[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class Class_006A2AF0
{
public:
    void sub_006A2AF0();
    char m_pad00[0x28];
    int m_Field28; // +0x28
    char m_pad2C[0x4];
    Field30* m_Field30; // +0x30
    int m_Field34; // +0x34
};

void Class_006A2AF0::sub_006A2AF0()
{
    int value, ptr_a, index, ptr_b, ptr_c, ptr_d, ptr_e;

    ptr_a = m_Field30->sub_0066DF70(0);
    index = ((Unk_006A2AF0_2 *)ptr_a)->unk0C;
    index -= 1;
    while (index >= 0) {
        ptr_b = sub_007027CC(((Object*)ptr_a)->sub_0066DF10(index), 0, (int)DAT_007F24FC, (int)DAT_007F2748, 0);
        if (ptr_b) {
            ((Object*)ptr_b)->sub_0066FDC0(m_Field28, (int)(&value));
            ptr_c = sub_007027CC(value, 0, (int)DAT_007B9190, (int)DAT_007C0260, 0);
            ptr_d = ((Unk_006A2AF0_3 *)ptr_b)->unk08;
            if (ptr_c) {
                ptr_e = m_Field34;
                ((Unk_006A2AF0_4 *)ptr_e)->unk10 = ptr_c;
                ((Object*)((Unk_006A2AF0_4 *)ptr_e)->unk0C)->vfunc_05(ptr_d, ((Unk_006A2AF0_5 *)ptr_c)->unk0C);
            }
        }
        index -= 1;
    }
}

// ============================================================================
// [VERIFIED] pure3d::TextureAnimationController::vfunc_03 (0x006A2B90, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::VertexAnimController::vfunc_03 (PC 0x006A1830), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::TextureAnimationController::vfunc_03 (PC 0x006A2B90, 57 bytes)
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

extern "C" char DAT_0076BADC[];
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class TextureAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual TextureAnimationController* vfunc_03(int flags);
    void sub_0066A7C0();
    char m_pad04[0x30];
    RefCounted* m_Field34; // +0x34
};

TextureAnimationController* TextureAnimationController::vfunc_03(int flags)
{
    *(int*)this = (int)DAT_0076BADC;
    ReleaseAndClear(m_Field34);
    sub_0066A7C0();
    if (flags & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::TextureAnimationController::vfunc_05 (0x006A2BD0, 79 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A2BD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A2BD0.cpp --va 0x006A2BD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@TextureAnimationController@pure3d@@|vfunc_05@TextureAnimationController@pure3d@' --size 79

// Same machine code as pure3d::VertexAnimController::vfunc_05 (0x002A6DF0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::TextureAnimationController::vfunc_05 (0x006A2BD0, 79 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    void sub_0066A730(int);
};

struct Unk_006A2BD0 {
    int unk00;         /* off 0x0 */
    char pad_04[0x30]; /* off 0x4 */
    int unk34;         /* off 0x34 */
};

struct Unk_006A2BD0_2 {
    char pad_00[0x34]; /* off 0x0 */
    int unk34;         /* off 0x34 */
};

extern "C" char DAT_0076BADC[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class TextureAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int TextureAnimationController::vfunc_05() {
    Unk_006A2BD0_2 *self = (Unk_006A2BD0_2 *)this;
    Unk_006A2BD0 *obj;
    int value;
    int ptr;

    obj = (Unk_006A2BD0 *)sub_006E97D0(56);
    if (obj) {
        ((Object *)obj)->sub_0066A730((int)this);
        obj->unk00 = (int)DAT_0076BADC;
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

