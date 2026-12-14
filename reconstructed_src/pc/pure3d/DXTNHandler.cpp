// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/DXTNHandler.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::DXTNHandler::vfunc_07 (0x0068B5E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::DXTNHandler::vfunc_07 (0x0068B5E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0076A610[];

namespace pure3d {

class DXTNHandler
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void* vfunc_07();
};

void* DXTNHandler::vfunc_07()
{
    return DAT_0076A610;
}

}

// ============================================================================
// [VERIFIED] pure3d::DXTNHandler::vfunc_09 (0x006A8B60, 24 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A8B60
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A8B60.cpp --va 0x006A8B60 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@DXTNHandler@pure3d@@|vfunc_09@DXTNHandler@pure3d@' --size 24

// pure3d::DXTNHandler::vfunc_09: the goto is replaced by one range test (same bytes).

namespace pure3d {

class DXTNHandler {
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
    virtual bool vfunc_09(int a1);
};

bool DXTNHandler::vfunc_09(int arg0) {
    if (arg0 >= 5 && arg0 <= 10) {
        return true;
    }
    return false;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::DXTNHandler::vfunc_10 (0x006A8D60, 21 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::MemoryAllocatorMalloc::vfunc_07 (Proto 0x00248F00), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::DXTNHandler::vfunc_10 (Proto 0x006A8D60, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006A8B80(int, int);

namespace pure3d {

class DXTNHandler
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
};

void DXTNHandler::vfunc_10(int a1, int a2)
{
    sub_006A8B80(a1, a2);
}

}

