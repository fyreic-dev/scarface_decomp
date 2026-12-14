// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/CameraAnimationController.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 6 functions matched (66.67%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_28 (0x0069EB80, 36 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true if the record has entries and its tag matches a global value.
// ============================================================================
// bin: pc
// va: 0x0069EB80
// what: Returns true if the record has entries and its tag matches a global value.
// tool: x86-msvc71-r001 (fine-tuned local model)
extern "C" char DAT_004D4143[];

struct Unk_0069EB80 {
    char pad_00[0x18]; /* off 0x0 */
    int unk18;         /* off 0x18 */
    char pad_1C[0x08]; /* off 0x1C */
    int unk24;         /* off 0x24 */
};

bool __stdcall sub_0069EB80(Unk_0069EB80 *arg0) {
    if (arg0 != 0 && arg0->unk24 > 0) {
        return arg0->unk18 == (int)DAT_004D4143;
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_03 (0x0069F4C0, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// pure3d::CameraAnimationController::vfunc_03 (0x0069F4C0, 63 bytes, the PC game)
// The scalar deleting destructor of CameraAnimationController, written out by hand so that
// the function carries the vfunc_03 name: it puts the class's own vtable back, drops the
// reference kept at +0xAC, runs BlendFrameController's destructor (0x0066AD80), and frees
// the memory when asked (flag bit 0).

extern "C" char DAT_0076B60C[];                    // CameraAnimationController's vtable
extern "C" void __cdecl sub_006E9810(void* p);     // library operator delete

namespace core {
struct IRefCount
{
    virtual void vfunc_00();   // keeps a reference
    virtual void vfunc_01();   // drops one
};

// Drops the reference held in a pointer slot and clears the slot.
template <class T>
inline void ReleaseAndClear(T*& slot)
{
    if (slot)
    {
        slot->vfunc_01();
        slot = 0;
    }
}
}

namespace pure3d {

// The base class, as far as this function needs it.
class BlendFrameController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    void sub_0066AD80();       // BlendFrameController's destructor body
};

class CameraAnimationController : public BlendFrameController
{
public:
    virtual void* vfunc_03(unsigned int flags);
    char m_pad04[0xA8];
    core::IRefCount* m_FieldAC;   // +0xAC
};

void* CameraAnimationController::vfunc_03(unsigned int flags)
{
    // The vtable pointer is written back first, exactly where a destructor does it.
    *(char**)this = DAT_0076B60C;

    core::ReleaseAndClear(m_FieldAC);

    sub_0066AD80();

    if (flags & 1)
    {
        sub_006E9810(this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_05 (0x0069F500, 81 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069F500
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069F500.cpp --va 0x0069F500 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@CameraAnimationController@pure3d@@|vfunc_05@CameraAnimationController@pure3d@' --size 81

// Same machine code as pure3d::CameraAnimationController::vfunc_05 (0x0028CC20), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CameraAnimationController::vfunc_05 (0x0069F500, 81 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_0066AB90(int);
    void sub_0069ED30(int);
};

struct Unk_0069F500 {
    int unk00;         /* off 0x0 */
    char pad_04[0xA4]; /* off 0x4 */
    int unkA8;         /* off 0xA8 */
    int unkAC;         /* off 0xAC */
};

extern "C" char DAT_0076B60C[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class CameraAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0xA8];
    int m_FieldAC; // +0xAC
};

int CameraAnimationController::vfunc_05() {
    int result;

    result = sub_006E97D0(176);
    if (result) {
        ((Object *)result)->sub_0066AB90((int)this);
        ((Unk_0069F500 *)result)->unk00 = (int)DAT_0076B60C;
        ((Unk_0069F500 *)result)->unkA8 = -1;
        ((Unk_0069F500 *)result)->unkAC = 0;
        ((Object *)result)->sub_0069ED30(m_FieldAC);
        return result;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::CameraAnimationController::vfunc_07 (0x0069F560, 42 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CameraAnimationController::vfunc_07 (Proto 0x00248B20), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CameraAnimationController::vfunc_07 (Proto 0x0069F560, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B9190[];
extern "C" char DAT_007BD8D4[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace pure3d {

class CameraAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    void sub_0069ED30(int);
};

void CameraAnimationController::vfunc_07(int a1)
{
    sub_0069ED30(sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007BD8D4, 0));
}

}

