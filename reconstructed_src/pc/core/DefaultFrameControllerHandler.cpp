// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/DefaultFrameControllerHandler.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::DefaultFrameControllerHandler::vfunc_04 (0x0066A580, 116 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns whether the tag matches one of 14 accepted constants.
// ============================================================================
// bin: pc
// va: 0x0066A580
// what: Returns whether the tag matches one of 14 accepted constants.
// tool: floor-recovery
// how: read

extern "C" bool __stdcall sub_0066A580(unsigned int tag) {
    switch (tag) {
    case 0x4e525450u:
    case 0x00584554u:
    case 0x00475142u:
    case 0x004d4143u:
    case 0x00505845u:
    case 0x4554494cu:
    case 0x00584645u:
    case 0x44414853u:
    case 0x53595350u:
    case 0x4e525453u:
    case 0x4e525453u + 0x04f701fdu:
    case 0x4e525453u + 0x04f701fdu + 3u:
    case 0x54525650u:
    case 0x58545256u:
        return true;
    default:
        return false;
    }
}

// ============================================================================
// [VERIFIED] pure3d::DefaultFrameControllerHandler::vfunc_03 (0x006912B0, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::BaseObject::vfunc_00 (0x00026BB0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::DefaultFrameControllerHandler::vfunc_03 (0x006912B0, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073523C[];
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class DefaultFrameControllerHandler
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DefaultFrameControllerHandler* vfunc_03(int a1);
};

DefaultFrameControllerHandler* DefaultFrameControllerHandler::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0073523C;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

