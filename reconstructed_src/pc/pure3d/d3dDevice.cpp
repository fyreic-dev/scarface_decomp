// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dDevice.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 10 functions matched (80.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dDevice::vfunc_05 (0x00702FE0, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00702FE0
// what: Fills in what this drawing library is: version 18.11, build 0, kind 2, and its description text.
// tool: Claude Fable 5.2

// pure3d::d3dDevice::vfunc_05 (PC 0x00702FE0, 63 bytes)
#include <string.h>

extern "C" char DAT_007FB4F4[];   // the library's description

namespace pure3d {

struct LibraryInfo
{
    int m_Major;              // +0x00
    int m_Minor;              // +0x04
    int m_Build;              // +0x08
    int m_Kind;               // +0x0C
    char m_Description[1];    // +0x10
};

class d3dDevice
{
public:
    void vfunc_05(LibraryInfo* info);
};

void d3dDevice::vfunc_05(LibraryInfo* info)
{
    info->m_Kind = 2;
    info->m_Major = 0x12;
    info->m_Minor = 0xB;
    info->m_Build = 0;
    strcpy(info->m_Description, DAT_007FB4F4);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDevice::vfunc_06 (0x00703300, 10 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dDevice::vfunc_05 (Proto 0x0024EC50), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dDevice::vfunc_06 (Proto 0x00703300, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dDevice
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

int d3dDevice::vfunc_06(int a1)
{
    m_Field0C = a1;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDevice::vfunc_08 (0x00703310, 78 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00703310
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00703310.cpp --va 0x00703310 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@d3dDevice@pure3d@@|vfunc_08@d3dDevice@pure3d@' --size 78

// origin-what:
// origin-tool: the portal's starter code (no AI)

// pure3d::d3dDevice::vfunc_08 (PC 0x00703310, 78 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00703310 {
    int sub_00654130(int, int);
};

extern "C" Unk_00703310 *__cdecl sub_0043CE00(int);

namespace pure3d {

class d3dDevice {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1);
    char m_pad04[0x10];
    int m_Field14; // +0x14
    int m_Field18; // +0x18
};

int d3dDevice::vfunc_08(int arg0) {
    int value;
    Unk_00703310 *ptr;

    vfunc_04((int)&value);
    ptr = sub_0043CE00(564);
    if (ptr) {
        return ptr->sub_00654130(m_Field14 + arg0 * 284, m_Field18);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dDevice::vfunc_09 (0x00703360, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00703360
// what: Makes the device's drawing context for a display: a new 0x558-byte context built from the
// what: display and this device, one reference taken (0x0064AC70), and returned.
// tool: Claude Fable 5.2

// pure3d::d3dDevice::NewRenderContext (PC 0x00703360, 63 bytes)
extern "C" void* __cdecl OperatorNew(unsigned int size);

namespace pure3d {

class d3dDevice;

// The context 0x006517B0 sets up.
class Class_006517B0
{
public:
    Class_006517B0* sub_006517B0(void* display, d3dDevice* device);
    void sub_0064AC70();     // takes a reference
    char m_pad00[0x558];
};

class d3dDevice
{
public:
    Class_006517B0* NewRenderContext(void* display);
};

Class_006517B0* d3dDevice::NewRenderContext(void* display)
{
    Class_006517B0* context = (Class_006517B0*)OperatorNew(sizeof(Class_006517B0));
    context = context ? context->sub_006517B0(display, this) : 0;
    context->sub_0064AC70();
    return context;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDevice::vfunc_11 (0x00703460, 109 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00703460
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00703460.cpp --va 0x00703460 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@d3dDevice@pure3d@@|vfunc_11@d3dDevice@pure3d@' --size 109

// origin-what:
// origin-tool: the portal's starter code (no AI)

// pure3d::d3dDevice::vfunc_11 (PC 0x00703460, 109 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    virtual void vfunc_03(int);
    int sub_00703F80(int);
    void sub_00703FF0(int, int, int, int, int, int, int);
};

struct Unk_00703460 {
    char pad_00[0x30]; /* off 0x0 */
    int unk30;         /* off 0x30 */
    int unk34;         /* off 0x34 */
    int unk38;         /* off 0x38 */
    int unk3C;         /* off 0x3C */
    char pad_40[0x4];  /* off 0x40 */
    char unk44;        /* off 0x44 */
};

extern "C" int __cdecl sub_0043CE00(int);

namespace pure3d {

class d3dDevice {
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
    virtual int vfunc_11(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

int d3dDevice::vfunc_11(int arg0) {
    Unk_00703460 *ptr = (Unk_00703460 *)arg0;
    int raw = sub_0043CE00(76);
    Object *obj;
    if (raw) {
        obj = (Object *)((Object *)raw)->sub_00703F80(m_Field0C);
    } else {
        obj = 0;
    }
    obj->sub_00703FF0(ptr->unk44, ptr->unk30, 0, ptr->unk34, ptr->unk38, ptr->unk3C, 0);
    int value = obj->vfunc_02();
    m_Field08 = value;
    if (value != 1) {
        obj->vfunc_03(1);
        return 0;
    }
    return (int)obj;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dDevice::vfunc_15 (0x007034D0, 112 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x007034D0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_007034D0.cpp --va 0x007034D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@d3dDevice@pure3d@@|vfunc_15@d3dDevice@pure3d@' --size 112

// origin-what:
// origin-tool: the portal's starter code (no AI)

// pure3d::d3dDevice::vfunc_15 (PC 0x007034D0, 112 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    virtual void vfunc_03(int);
    int sub_00703F80(int);
    void sub_00703FF0(int, int, int, int, int, int, int);
};

struct Unk_007034D0 {
    char pad_00[0x30]; /* off 0x0 */
    int unk30;         /* off 0x30 */
    int unk34;         /* off 0x34 */
    int unk38;         /* off 0x38 */
    int unk3C;         /* off 0x3C */
    char pad_40[0x4];  /* off 0x40 */
    char unk44;        /* off 0x44 */
};

extern "C" int __cdecl sub_0043CE00(int);

namespace pure3d {

class d3dDevice {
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
    virtual int vfunc_15(int a1, int a2);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

int d3dDevice::vfunc_15(int arg0, int arg1) {
    Unk_007034D0 *ptr = (Unk_007034D0 *)arg0;
    int raw = sub_0043CE00(76);
    Object *obj;
    if (raw) {
        obj = (Object *)((Object *)raw)->sub_00703F80(m_Field0C);
    } else {
        obj = 0;
    }
    obj->sub_00703FF0(ptr->unk44, ptr->unk30, 0, ptr->unk34, ptr->unk38, ptr->unk3C, arg1);
    int value = obj->vfunc_02();
    m_Field08 = value;
    if (value != 1) {
        obj->vfunc_03(1);
        return 0;
    }
    return (int)obj;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dDevice::vfunc_12 (0x00703540, 22 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dDevice::vfunc_11 (Proto 0x0024EE00), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dDevice::vfunc_12 (Proto 0x00703540, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00652AB0(int, int, int);

namespace pure3d {

class d3dDevice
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
    virtual void vfunc_12(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

void d3dDevice::vfunc_12(int a1, int a2)
{
    sub_00652AB0(m_Field0C, a1, 0);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDevice::vfunc_03 (0x00703590, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dDevice::vfunc_03 (0x00703590, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00702F70(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dDevice
{
public:
    virtual d3dDevice* vfunc_03(int a1);
};

d3dDevice* d3dDevice::vfunc_03(int a1)
{
    sub_00702F70();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

