// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_CameraManager_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<CameraManager>::vfunc_01 (0x0056A650, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0056A650
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0056A650.cpp --va 0x0056A650 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VCameraManager@@@@|vfunc_01@?$ConcreteClassRep@VCameraManager@@@|vfunc_01@?$ConcreteClassRep@UCameraManager@@@' --size 45

// Same machine code as ConcreteClassRep<CameraManager>::vfunc_01 (0x0015C5D0), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<CameraManager>::vfunc_01 (0x0056A650, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0055F100(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class CameraManager;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<CameraManager>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(256, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_0055F100(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<CameraManager>::vfunc_02 (0x0056A680, 90 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ConcreteClassRep<CameraManager>::vfunc_02 (0x0015C600), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x0056A680
// what: Fills in the script system's description of the CameraManager class and lists its fields.
// tool: Claude Opus 5.5 (transplanted from proto:0x00024510, nearest by portal/tools/similar.py)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_008252C0;
extern "C" int DAT_008252C4;
extern "C" char DAT_007CE914[];
extern "C" char DAT_007CE928[];
extern "C" char DAT_0080F3E0[];
extern "C" int DAT_0080F400;
extern "C" void __cdecl sub_00492600(int, int);
extern "C" void __cdecl sub_00495A00(int, int, int, int, int, int, int, int, int);

class CameraManager;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<CameraManager>::vfunc_02()
{
    sub_00492600(DAT_0080F400, DAT_008252C0);
    DAT_008252C4 = (int)DAT_0080F3E0;
    sub_00495A00((int)DAT_007CE928, 6, 0, 0, 244, 0, 0, 0, 0);
    sub_00495A00((int)DAT_007CE914, 6, 0, 0, 248, 0, 0, 0, 0);
}

