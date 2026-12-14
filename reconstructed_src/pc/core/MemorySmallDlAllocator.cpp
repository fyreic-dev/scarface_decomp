// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/MemorySmallDlAllocator.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 6 functions matched (50.00%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::MemorySmallDlAllocator::vfunc_10 (0x006E1D00, 61 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E1D00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E1D00.cpp --va 0x006E1D00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@MemorySmallDlAllocator@core@@|vfunc_10@MemorySmallDlAllocator@core@' --size 61

// Same machine code as core::MemorySmallDlAllocator::vfunc_10 (Proto 0x0024C630), which was matched first;
// its addresses and names were swapped for this function's.
// core::MemorySmallDlAllocator::vfunc_10 (Proto 0x006E1D00, 61 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

struct Unk_006E1D00 {
    char pad_00[0x18]; /* off 0x0 */
    int unk18;         /* off 0x18 */
    char pad_1C[0xC];  /* off 0x1C */
    int unk28;         /* off 0x28 */
    int unk2C;         /* off 0x2C */
    int unk30;         /* off 0x30 */
};

struct Unk_006E1D00_2 {
    int unk00; /* off 0x0 */
};

struct Unk_006E1D00_3 {
    int unk00; /* off 0x0 */
};

struct Unk_006E1D00_4 {
    int unk00; /* off 0x0 */
};

struct Unk_006E1D00_5 {
    int unk00; /* off 0x0 */
};

class MemorySmallDlAllocator {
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
    virtual bool vfunc_10(int a1, int a2, int a3, int a4);
};

bool MemorySmallDlAllocator::vfunc_10(int arg0, int arg1, int arg2, int arg3) {
    Unk_006E1D00 *self = (Unk_006E1D00 *)this;

    if (arg0) {
        ((Unk_006E1D00_2 *)arg0)->unk00 = self->unk18 - self->unk2C;
    }
    if (arg1) {
        ((Unk_006E1D00_3 *)arg1)->unk00 = 0;
    }
    if (arg2) {
        ((Unk_006E1D00_4 *)arg2)->unk00 = self->unk28;
    }
    if (arg3) {
        ((Unk_006E1D00_5 *)arg3)->unk00 = self->unk30;
    }
    return true;
}

} // namespace core

// ============================================================================
// [VERIFIED] core::MemorySmallDlAllocator::vfunc_03 (0x006E1D40, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// core::MemorySmallDlAllocator::vfunc_03 (0x006E1D40, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_006E1D70(void);

namespace core {

class MemorySmallDlAllocator
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual MemorySmallDlAllocator* vfunc_03(int a1);
};

MemorySmallDlAllocator* MemorySmallDlAllocator::vfunc_03(int a1)
{
    sub_006E1D70();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] core::MemorySmallDlAllocator::vfunc_00 (0x006E1DA0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// core::MemorySmallDlAllocator::vfunc_00 (0x006E1DA0, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x006E1D40. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace core {
class ControllerSystemXBox_Base0 { public: virtual void sub_006E1D40(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_006E1D40(); };

class MemorySmallDlAllocator : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    MemorySmallDlAllocator();
    virtual void sub_006E1D40();          // the real function; the thunk jumps here
};

MemorySmallDlAllocator::MemorySmallDlAllocator() {}                  // building one is what makes the compiler write its tables and the thunk
}

