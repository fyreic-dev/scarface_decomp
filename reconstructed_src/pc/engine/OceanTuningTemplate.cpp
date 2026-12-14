// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/OceanTuningTemplate.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] OceanTuningTemplate::vfunc_00 (0x0061B140, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// OceanTuningTemplate::vfunc_00 (0x0061B140, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D354[];

class OceanTuningTemplate
{
public:
    virtual void* vfunc_00();
};

void* OceanTuningTemplate::vfunc_00()
{
    return DAT_0082D354;
}

// ============================================================================
// [VERIFIED] OceanTuningTemplate::vfunc_04 (0x0061B150, 53 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0061B150
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0061B150.cpp --va 0x0061B150 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@OceanTuningTemplate@@|vfunc_04@OceanTuningTemplate@' --size 53

// Same machine code as OceanTuningTemplate::vfunc_05 (Proto 0x001C4A80), which was matched first;
// its addresses and names were swapped for this function's.
// OceanTuningTemplate::vfunc_04 (Proto 0x0061B150, 53 bytes)

struct Object {
    int sub_004BF5D0(int);
    void sub_005E0270(int, int);
};

extern "C" Object DAT_0082FF08;
extern "C" int DAT_0082FF0C;
extern "C" void __stdcall sub_004444D0(int);

class OceanTuningTemplate {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
};

void OceanTuningTemplate::vfunc_04(int a1) {
    sub_004444D0(a1);
    if (!((unsigned char)a1)) {
        int result = DAT_0082FF08.sub_004BF5D0(DAT_0082FF0C);
        if (result) {
            ((Object *)result)->sub_005E0270((int)this, 0);
        }
    }
}

