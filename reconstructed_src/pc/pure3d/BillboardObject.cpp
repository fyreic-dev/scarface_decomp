// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/BillboardObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::BillboardObject::vfunc_05 (0x00696780, 55 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00696780
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00696780.cpp --va 0x00696780 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@BillboardObject@pure3d@@|vfunc_05@BillboardObject@pure3d@' --size 55

// unit: byte twin of xb 0x0027A220 (pure3d::BillboardObject::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

extern "C" char DAT_0076AF04[];
extern "C" int __cdecl sub_006E97D0(int);

struct Unk_00696780 {
    char *vtable;      /* off 0x00 */
    char pad_04[0x4C]; /* off 0x04 */
    bool unk50;        /* off 0x50 */
    char pad_51[0x3];  /* off 0x51 */
    int unk54;         /* off 0x54 */

    void sub_00683BA0(int);
};

namespace pure3d {

class BillboardObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int BillboardObject::vfunc_05() {
    Unk_00696780 *result = (Unk_00696780 *)sub_006E97D0(92);

    if (result) {
        result->sub_00683BA0((int)this);
        result->vtable = DAT_0076AF04;
        result->unk50 = false;
        result->unk54 = 0;
        return (int)result;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::BillboardObject::vfunc_03 (0x00697630, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LOSManager::LOSManagerFlowClient::vfunc_00 (0x000179C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BillboardObject::vfunc_03 (0x00697630, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0076AF04[];
extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_00683D30(void);

namespace pure3d {

class BillboardObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual BillboardObject* vfunc_03(int a1);
};

BillboardObject* BillboardObject::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076AF04;
    sub_00683D30();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::BillboardObject::vfunc_10 (0x00697660, 85 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::BillboardObject::vfunc_10 (Proto 0x0022C6E0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::BillboardObject::vfunc_10 (Proto 0x00697660, 85 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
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
    virtual void vfunc_18(int);
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25(int, int);
};

extern "C" int DAT_00831688;

namespace pure3d {

class BillboardObject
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
    virtual void vfunc_10(int a1, int a2);
    void sub_006834C0(int, int);
    char m_pad04[0x40];
    int m_Field44; // +0x44
    char m_pad48[0x10];
    int m_Field58; // +0x58
};

void BillboardObject::vfunc_10(int a1, int a2)
{
    ((Object*)*(int*)DAT_00831688)->vfunc_25(0, *(int*)m_Field44 + 56);
    *(int*)(*(int*)m_Field44 + 120) = m_Field58;
    sub_006834C0(a1, a2);
    *(int*)(*(int*)m_Field44 + 120) = 0x3F800000;
    ((Object*)*(int*)DAT_00831688)->vfunc_18(0);
}

}

