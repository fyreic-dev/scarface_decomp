// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Animation360Action.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 9 functions matched (77.78%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_01 (0x00414E10, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Drops one reference; when none are left the object deletes itself through its virtual destructor.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00414E10.cpp --va 0x00414E10 --bin pc
// bin: pc
// va: 0x00414E10
// what: Drops one reference; when none are left the object deletes itself through its virtual destructor.
// unit: the 2003 engine's pure3d library
// how: written from the PC disassembly; name and declaration from the 2003 Hit & Run reference pack (hnr-src-2003), checked here by the compiler
// tool: claude-opus-5-5

// hnr-src-2003: the 2003 engine declares this function as `virtual void __thiscall pddiObject::Release(void)`.

namespace pure3d {
class pddiObject
{
public:
    virtual void vfunc_00();
    virtual void Release();
    virtual void vfunc_02();
    virtual ~pddiObject();
    int m_RefCount; // +0x04
};

void pddiObject::Release()
{
    m_RefCount--;
    if (m_RefCount < 1)
    {
        delete this;
    }
}
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_08 (0x00415020, 81 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00415020
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00415020.cpp --va 0x00415020 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@Animation360Action@@|vfunc_08@Animation360Action@' --size 81

// unit: byte twin of xb 0x000E1050 (Animation360Action::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Field10
{
    void sub_0040AA60();
    void sub_0040AAE0(int);
};

struct Object
{
    void sub_00576330(int);
};

extern "C" int DAT_00825A78;
extern "C" int __cdecl sub_00443A00(int);

class Animation360Action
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
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    Field10* m_Field10; // +0x10
};

void Animation360Action::vfunc_08()
{
    int value;

    m_Field10->sub_0040AA60();
    m_Field10->sub_0040AAE0(0);
    value = sub_00443A00(m_Field0C);
    if (DAT_00825A78 && value == DAT_00825A78) {
        ((Object*)value)->sub_00576330(16);
        return;
    }
    ((Object*)sub_00443A00(m_Field0C))->sub_00576330(21);
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_03 (0x00415130, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Action::vfunc_03 (0x00415130, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00414DA0(void);
extern "C" void __cdecl sub_0043CE70(int);

class Animation360Action
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Animation360Action* vfunc_03(int a1);
};

Animation360Action* Animation360Action::vfunc_03(int a1)
{
    sub_00414DA0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_09 (0x00434980, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Dispatches to one of two virtual checks based on the first argument, returning false for other values.
// ============================================================================
// bin: pc
// va: 0x00434980
// what: Dispatches to one of two virtual checks based on the first argument, returning false for other values.
// tool: claude-haiku
// sub_00434980 (0x00434980, 45 bytes)

struct Class_00434980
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
    virtual bool vfunc_12(int a);
    virtual bool vfunc_13(int a);
    bool sub_00434980(int a1, int a2);
};

bool Class_00434980::sub_00434980(int a1, int a2)
{
    switch (a1)
    {
    case 0:
        return vfunc_12(a2);
    case 1:
        return vfunc_13(a2);
    }
    return false;
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_10 (0x00438400, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: CollisionBehaviourTypeGroup: Does nothing (an empty function, e.g. a base-class default).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00438400.cpp --va 0x00438400 --bin pc --match 'vfunc_05@CollisionBehaviourTypeGroup@@|vfunc_05@CollisionBehaviourTypeGroup@'
// bin: pc
// va: 0x00438400
// what: CollisionBehaviourTypeGroup: Does nothing (an empty function, e.g. a base-class default).
// how: twin
// unit: byte twin of xb 0x00022710 (CollisionBehaviourTypeGroup::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CollisionBehaviourTypeGroup::vfunc_05 (0x00022710, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CollisionBehaviourTypeGroup
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
};

void CollisionBehaviourTypeGroup::vfunc_05(int a1)
{
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_05 (0x005A4810, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Memory allocator: always answers true (the default for this yes/no query).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A4810.cpp --va 0x005A4810 --bin pc --match 'vfunc_13@IMemoryAllocator@core@@|vfunc_13@IMemoryAllocator@core@'
// bin: pc
// va: 0x005A4810
// what: Memory allocator: always answers true (the default for this yes/no query).
// how: twin
// unit: byte twin of xb 0x0006F990 (core::IMemoryAllocator::vfunc_13): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// core::IMemoryAllocator::vfunc_13 (0x0006F990, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class IMemoryAllocator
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
    virtual void vfunc_12();
    virtual bool vfunc_13();
};

bool IMemoryAllocator::vfunc_13()
{
    return true;
}

}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_14 (0x00652580, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_27 (0x001284A0), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Action::vfunc_14 (0x00652580, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Animation360Action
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
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual int vfunc_14();
};

int Animation360Action::vfunc_14()
{
    return 0;
}

