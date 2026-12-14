// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/LoadInventory.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] content::LoadInventory::vfunc_04 (0x006E9850, 126 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006E9850
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E9850.cpp --va 0x006E9850 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@LoadInventory@content@@|vfunc_04@LoadInventory@content@' --size 126

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_006E9850 (PC 0x006E9850, 126 bytes)

struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int, int);
};

struct Object
{
    virtual int vfunc_00(int);
    void sub_006E9280(int);
    int sub_006E92A0(int);
    int sub_006E9340();
};

class Class_006E9850
{
public:
    int sub_006E9850(int a1, int a2);
    char m_pad00[0x8];
    int m_Field08; // +0x08
    Field0C* m_Field0C; // +0x0C
};

int Class_006E9850::sub_006E9850(int a1, int a2)
{
    char scratch[16];
    Object* iter;
    Object* target;
    int result;

    if (!a2) {
        return 0;
    }
    iter = (Object*)scratch;
    iter->sub_006E9280(m_Field08);
    result = iter->sub_006E92A0(a2);
    target = (Object*)a1;
    while (result != 0 && !target->vfunc_00(result)) {
        result = iter->sub_006E9340();
    }
    if (result != 0) {
        return result;
    }
    if (m_Field0C) {
        result = m_Field0C->vfunc_04(a1, a2);
    }
    return result;
}

// ============================================================================
// [VERIFIED] content::LoadInventory::vfunc_03 (0x006E9AE0, 81 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: LoadInventory's deleting destructor: frees its inventory at +0x08, releases the object at +0x0C, then frees itself when asked.
// ============================================================================
// bin: pc
// va: 0x006E9AE0
// what: LoadInventory's deleting destructor: frees its inventory at +0x08, releases the object at +0x0C, then frees itself when asked.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006E9AE0.cpp --va 0x006E9AE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@LoadInventory@content@@|vfunc_03@LoadInventory@content@' --size 81

// Same machine code as content::LoadInventory::vfunc_03 (Proto 0x001FD230), which was matched first;
// its addresses and names were swapped for this function's.
// content::LoadInventory::vfunc_03 (Proto 0x006E9AE0, 81 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_006E9AE0_2
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

struct Unk_006E9AE0_3
{
    void sub_006EA020();
    void sub_006E9160();
};

struct Unk_006E9AE0
{
    int vtable; /* off 0x0 */
};

extern "C" char DAT_0073523C[];
extern "C" char DAT_007723EC[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_006E9810(int);

namespace content {

class LoadInventory
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual LoadInventory* vfunc_03(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

LoadInventory* LoadInventory::vfunc_03(int flags)
{
    int ptr, value;
    Unk_006E9AE0 *self = (Unk_006E9AE0 *)this;

    ptr = m_Field08;
    self->vtable = (int)DAT_007723EC;
    if (m_Field08) {
        ((Unk_006E9AE0_3*)ptr)->sub_006EA020();
        ((Unk_006E9AE0_3*)ptr)->sub_006E9160();
        sub_0043CE70(ptr);
    }
    value = m_Field0C;
    if (m_Field0C) {
        ((Unk_006E9AE0_2*)value)->vfunc_01();
    }
    self->vtable = (int)DAT_0073523C;
    if (flags & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

