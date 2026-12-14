// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/ExpressionAnimationController.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ExpressionAnimationController::vfunc_28 (0x0069F5B0, 102 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks the input type and verifies that each required entry exists in a linked table.
// ============================================================================
// bin: pc
// va: 0x0069F5B0
// what: Checks the input type and verifies that each required entry exists in a linked table.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_0069F5B0.cpp --va 0x0069F5B0 --bin pc --match 'sub_0069F5B0' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x0028B020 (sub_0028B020): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as sub_0023F530 (Proto 0x0023F530), which was matched first;
// its addresses and names were swapped for this function's.

extern "C" char DAT_00505845[];

struct Unk_0069F5B0_3 {
    int sub_0068FF90(int);
};

struct Unk_0069F5B0_2 {
    char pad_00[0xC];       /* off 0x0 */
    Unk_0069F5B0_3 *unk0C;  /* off 0xC */
};

struct Unk_0069F5B0 {
    int sub_0066DF70(int);
    char pad_00[0x18];      /* off 0x0 */
    int unk18;              /* off 0x18 */
    char pad_1C[0x8];       /* off 0x1C */
    int unk24;              /* off 0x24 */
};

class Class_0069F5B0 {
  public:
    bool sub_0069F5B0(int arg0);
    char m_pad00[0x34];    /* off 0x0 */
    Unk_0069F5B0_2 *unk34; /* off 0x34 */
};

bool Class_0069F5B0::sub_0069F5B0(int arg0) {
    Unk_0069F5B0 *ptr = (Unk_0069F5B0 *)arg0;
    if (ptr && ptr->unk24 > 0 && ptr->unk18 == (int)DAT_00505845) {
        Unk_0069F5B0_2 *obj = unk34;
        if (obj) {
            Unk_0069F5B0_3 *sub = obj->unk0C;
            for (int i = 0; i < ptr->unk24; i++) {
                if (sub->sub_0068FF90(ptr->sub_0066DF70(i) + 4) == -1) {
                    return false;
                }
            }
        }
        return true;
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::ExpressionAnimationController::vfunc_03 (0x0069F780, 88 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069F780
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069F780.cpp --va 0x0069F780 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@ExpressionAnimationController@pure3d@@|vfunc_03@ExpressionAnimationController@pure3d@' --size 88

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// pure3d::ExpressionAnimationController::vfunc_03 (PC 0x0069F780, 88 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_0076B6B4[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ExpressionAnimationController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ExpressionAnimationController* vfunc_03(int a1);
    void sub_0066A7C0();
    char m_pad04[0x30];
    int m_Field34; // +0x34
    int m_Field38; // +0x38
    char m_pad3C[0x4];
    int m_Field40; // +0x40
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

ExpressionAnimationController* ExpressionAnimationController::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076B6B4;
    Release_01(*(Object**)&(m_Field34));
    Release_01(*(Object**)&(m_Field38));
    sub_0043CE70(m_Field40);
    sub_0066A7C0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::ExpressionAnimationController::vfunc_05 (0x0069F7E0, 72 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069F7E0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069F7E0.cpp --va 0x0069F7E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ExpressionAnimationController@pure3d@@|vfunc_05@ExpressionAnimationController@pure3d@' --size 72

// unit: byte twin of xb 0x0028CF00 (pure3d::ExpressionAnimationController::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ExpressionAnimationController::vfunc_05 (Proto 0x00248DA0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ExpressionAnimationController::vfunc_05 (Proto 0x0028CF00, 72 bytes)

struct Unk_0069F7E0 {
    void sub_0066A730(int);
    void sub_0069F620(int);

    int unk00;         /* off 0x00 */
    char pad_04[0x30]; /* off 0x04 */
    int unk34;         /* off 0x34 */
    int unk38;         /* off 0x38 */
    int unk3C;         /* off 0x3C */
    int unk40;         /* off 0x40 */
};

extern "C" char DAT_0076B6B4[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ExpressionAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0x30];
    int m_Field34; // +0x34
};

int ExpressionAnimationController::vfunc_05() {
    Unk_0069F7E0 *result = (Unk_0069F7E0 *)sub_006E97D0(sizeof(Unk_0069F7E0));
    if (result) {
        result->sub_0066A730((int)this);
        result->unk00 = (int)DAT_0076B6B4;
        result->unk34 = 0;
        result->unk38 = 0;
        result->unk3C = 0;
        result->unk40 = 0;
        result->sub_0069F620(m_Field34);
        return (int)result;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ExpressionAnimationController::vfunc_07 (0x0069F830, 104 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069F830
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069F830.cpp --va 0x0069F830 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@ExpressionAnimationController@pure3d@@|vfunc_07@ExpressionAnimationController@pure3d@' --size 104

// Same machine code as pure3d::ExpressionAnimationController::vfunc_07 (Proto 0x00248DF0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ExpressionAnimationController::vfunc_07 (Proto 0x0069F830, 104 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

struct Unk_0069F830 {
    char pad_00[0x68]; /* off 0x00 */
    Object *unk68;     /* off 0x68 */
};

extern "C" char DAT_007B9190[];
extern "C" char DAT_007C0598[];
extern "C" char DAT_007D19BC[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace pure3d {

class ExpressionAnimationController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    void sub_0069F620(int);
    char m_pad04[0x34];
    int m_Field38; // +0x38
};

void ExpressionAnimationController::vfunc_07(int arg0) {
    int value;
    Object *ptr;

    value = sub_007027CC(arg0, 0, (int)DAT_007B9190, (int)DAT_007D19BC, 0);
    if (value) {
        sub_0069F620(value);
        return;
    }
    ptr = ((Unk_0069F830 *)sub_007027CC(arg0, 0, (int)DAT_007B9190, (int)DAT_007C0598, 0))->unk68;
    if (ptr) {
        ptr->vfunc_00();
    }
    if (m_Field38) {
        ((Object *)m_Field38)->vfunc_01();
    }
    m_Field38 = (int)ptr;
}

} // namespace pure3d

