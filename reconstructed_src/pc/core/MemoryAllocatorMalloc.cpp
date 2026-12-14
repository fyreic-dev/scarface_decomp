// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/MemoryAllocatorMalloc.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::MemoryAllocatorMalloc::vfunc_04 (0x006DF730, 26 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DF730
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DF730.cpp --va 0x006DF730 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@MemoryAllocatorMalloc@core@@|vfunc_04@MemoryAllocatorMalloc@core@' --size 26

// core::MemoryAllocatorMalloc::vfunc_04 (PC 0x006DF730, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F158;

namespace core {

class MemoryAllocatorMalloc {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1);
};

int MemoryAllocatorMalloc::vfunc_04(int a1) {
    int result;

    result = a1;
    if (!a1) {
        result = 1;
    }
    result = ((int(__cdecl *)(int))DAT_0072F158)(result);
    return result;
}

} // namespace core

// ============================================================================
// [VERIFIED] core::MemoryAllocatorMalloc::vfunc_05 (0x006DF750, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DF750
// what: 
// tool: the portal's starter code (no AI)

// core::MemoryAllocatorMalloc::vfunc_05 (PC 0x006DF750, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F15C;

namespace core {

class MemoryAllocatorMalloc
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
};

void MemoryAllocatorMalloc::vfunc_05(int a1)
{
    ((void (__cdecl*)(int))DAT_0072F15C)(a1);
}

}

// ============================================================================
// [VERIFIED] core::MemoryAllocatorMalloc::vfunc_07 (0x006DF760, 21 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryAllocatorMalloc::vfunc_07 (Proto 0x00248F00), which was matched first;
// its addresses and names were swapped for this function's.
// core::MemoryAllocatorMalloc::vfunc_07 (Proto 0x006DF760, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006DF780(int, int);

namespace core {

class MemoryAllocatorMalloc
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1, int a2);
};

void MemoryAllocatorMalloc::vfunc_07(int a1, int a2)
{
    sub_006DF780(a1, a2);
}

}

// ============================================================================
// [VERIFIED] core::MemoryAllocatorMalloc::vfunc_08 (0x006DF7C0, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DF7C0
// what: 
// tool: the portal's starter code (no AI)

// core::MemoryAllocatorMalloc::vfunc_08 (PC 0x006DF7C0, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0072F15C;

namespace core {

class MemoryAllocatorMalloc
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
    virtual void vfunc_08(int a1);
};

void MemoryAllocatorMalloc::vfunc_08(int a1)
{
    if (a1) {
        ((void (__cdecl*)(int))DAT_0072F15C)(*(int*)(a1 + -4));
    }
}

}

// ============================================================================
// [VERIFIED] core::MemoryAllocatorMalloc::vfunc_12 (0x006DF7F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryAllocatorMalloc::vfunc_12 (0x0028D100), which was matched first;
// its addresses and names were swapped for this function's.
// core::MemoryAllocatorMalloc::vfunc_12 (0x006DF7F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0085AF08;

namespace core {

class MemoryAllocatorMalloc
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
    virtual int vfunc_12();
};

int MemoryAllocatorMalloc::vfunc_12()
{
    return DAT_0085AF08;
}

}

