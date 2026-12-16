// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/VertexAnimController.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::VertexAnimController::vfunc_28 (0x006A16D0, 36 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the drive's count is positive and its tag matches the expected code.
// ============================================================================
// bin: pc
// va: 0x006A16D0
// what: Returns true when the drive's count is positive and its tag matches the expected code.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_006A16D0.cpp --va 0x006A16D0 --bin pc --match 'sub_006A16D0'
// bin: pc
// va: 0x006A16D0
// what: Says whether the drive at +0x24 of the object is greater than 0 and the tag at +0x18 is 0x58545256.
// how: twin
// unit: byte twin of xb 0x00293670 (sub_00293670): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'drive letter of a drive object', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

struct DriveObject_006A16D0
{
    char m_pad00[0x18];
    unsigned int m_Field18; // +0x18
    char m_pad1C[0x8];
    int m_Field24; // +0x24
};

bool __stdcall sub_006A16D0(DriveObject_006A16D0* drive)
{
    if (drive && drive->m_Field24 > 0) {
        return drive->m_Field18 == 0x58545256;
    }
    return false;
}

// ============================================================================
// [VERIFIED] pure3d::VertexAnimController::vfunc_09 (0x006A1700, 170 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets a controller from the lower key's integer value and, when a distinct upper key exists, passes its value, blend fraction, and track mode.
// ============================================================================
// bin: pc
// va: 0x006A1700
// what: Sets a controller from the lower key's integer value and, when a distinct upper key exists, passes its value, blend fraction, and track mode.
// tool: floor-recovery
// how: read

struct Track {int pad,mode;void sub_0066F060(float,int*,int*);void sub_0066F150(int,float*,int*);};
struct Node {Track*sub_0066DF20();};
struct Finder {Node*sub_0066DF70(int,unsigned,unsigned);};
struct Controller {void sub_006AA280(int,int);void sub_006AA300(int,float,int);};
struct Root {char pad[40];float frame;int pad2c;Finder*finder;Controller*controller;void sub_006A1700();};
void Root::sub_006A1700() {
 Track*t=finder->sub_0066DF70(0,0x58545256,0x544e49)->sub_0066DF20();
 if(t) {
 int lower,upper,value1,value2;float time1,time2;
 t->sub_0066F060(frame,&lower,&upper);
 t->sub_0066F150(lower,&time1,&value1);
 controller->sub_006AA280(value1,1);
 if(lower!=upper) {
 t->sub_0066F150(upper,&time2,&value2);
 controller->sub_006AA300(value2,(frame-time1)/(time2-time1),t->mode);
 }
 }
}

// ============================================================================
// [VERIFIED] pure3d::VertexAnimController::vfunc_05 (0x006A17B0, 79 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A17B0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A17B0.cpp --va 0x006A17B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@VertexAnimController@pure3d@@|vfunc_05@VertexAnimController@pure3d@' --size 79

struct Unk_006A17B0_2 {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_0076B86C[];
extern "C" void *__cdecl sub_006E97D0(int);

namespace pure3d {

class VertexAnimController {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

struct Unk_006A17B0 {
    void sub_0066A730(VertexAnimController *);

    char *vtable;          /* off 0x00 */
    char pad_04[0x30];     /* off 0x04 */
    Unk_006A17B0_2 *unk34; /* off 0x34 */
};

int VertexAnimController::vfunc_05() {
    Unk_006A17B0 *self = (Unk_006A17B0 *)this;
    Unk_006A17B0 *ptr = (Unk_006A17B0 *)sub_006E97D0(sizeof(Unk_006A17B0));
    if (ptr) {
        ptr->sub_0066A730(this);
        ptr->vtable = DAT_0076B86C;
        ptr->unk34 = 0;
        Unk_006A17B0_2 *value = self->unk34;
        if (value) {
            value->vfunc_00();
        }
        Unk_006A17B0_2 *ptr2 = ptr->unk34;
        if (ptr2) {
            ptr2->vfunc_01();
        }
        ptr->unk34 = value;
        return (int)ptr;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::VertexAnimController::vfunc_03 (0x006A1830, 57 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// pure3d::VertexAnimController::vfunc_03 (PC 0x006A1830, 57 bytes)
// Scalar deleting destructor: releases the ref-counted object at +0x34, runs the base
// destructor, and frees the memory when bit 0 of the flags is set.

// Interface of the object held at +0x34. Slot 0 is called when a second holder takes
// the pointer (vfunc_05, vfunc_07) and slot 1 when a holder drops it (here), hence
// AddRef / Release.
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

// Vtable of VertexAnimController: stored into the object's first word here and in
// vfunc_05 right after the new copy is constructed. Name kept (address-checked).
extern "C" char DAT_0076B86C[];

// Frees the object's memory; called only when the delete flag is set. Name kept
// (address-checked).
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class VertexAnimController
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual VertexAnimController* vfunc_03(int flags);

    // Base-class teardown: called on this after the derived part is released.
    // Name kept (address-checked).
    void sub_0066A7C0();

    char m_pad04[0x30];

    // +0x34: ref-counted object this controller holds a reference to. Named for what
    // the code does with it: Release()d and cleared here, AddRef()ed when copied in
    // vfunc_05 and when replaced in vfunc_07. What kind of object it is isn't shown.
    RefCounted* m_OwnedRef; // +0x34
};

VertexAnimController* VertexAnimController::vfunc_03(int flags)
{
    // Reset the vtable pointer to this class's vtable (the vptr is implicit, so it
    // can only be written through the raw first word).
    *(int*)this = (int)DAT_0076B86C;

    // Drop our reference to the held object.
    ReleaseAndClear(m_OwnedRef);

    // Run the base-class destructor.
    sub_0066A7C0();

    // Bit 0 of the flags: the object was heap-allocated and must be freed.
    if (flags & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::VertexAnimController::vfunc_07 (0x006A1870, 64 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A1870
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A1870.cpp --va 0x006A1870 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@VertexAnimController@pure3d@@|vfunc_07@VertexAnimController@pure3d@' --size 64

// Same machine code as sub_002930A0 (Proto 0x002930A0), which was matched first;
// its addresses and names were swapped for this function's.
// sub_006A1870 (Proto 0x006A1870, 64 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_007B9190[];
extern "C" char DAT_007C0360[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class Class_006A1870 {
  public:
    void sub_006A1870(int a1);
    char m_pad00[0x34];
    int m_Field34; // +0x34
};

void Class_006A1870::sub_006A1870(int a1) {
    int ptr, value;

    ptr = *(int *)(sub_007027CC(a1, 0, (int)DAT_007B9190, (int)DAT_007C0360, 0) + 96);
    if (ptr) {
        ((Object *)ptr)->vfunc_00();
    }
    value = m_Field34;
    if (m_Field34) {
        ((Object *)value)->vfunc_01();
    }
    m_Field34 = ptr;
}

