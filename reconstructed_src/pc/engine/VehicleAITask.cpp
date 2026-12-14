// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleAITask.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleAITask::vfunc_00 (0x00559340, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleAITask::vfunc_00 (0x00559340, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00825034[];

class VehicleAITask
{
public:
    virtual void* vfunc_00();
};

void* VehicleAITask::vfunc_00()
{
    return DAT_00825034;
}

// ============================================================================
// [VERIFIED] VehicleAITask::vfunc_01 (0x00559360, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleAITask::vfunc_01 (0x00559360, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00559350(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleAITask
{
public:
    virtual void vfunc_00();
    virtual VehicleAITask* vfunc_01(int a1);
};

VehicleAITask* VehicleAITask::vfunc_01(int a1)
{
    sub_00559350();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleAITask::vfunc_29 (0x00559380, 25 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00559380
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00559380.cpp --va 0x00559380 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@VehicleAITask@@|vfunc_29@VehicleAITask@' --size 25

// Same machine code as VehicleAITask::vfunc_27 (Proto 0x0012DC60), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleAITask::vfunc_29 (Proto 0x00559380, 25 bytes)

struct Unk_00559380 {
    char pad_00[0x10]; // +0x00
    int field_10;      // +0x10
};

class VehicleAITask {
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
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual int vfunc_29(int a1);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    int m_Field24; // +0x24
};

int VehicleAITask::vfunc_29(int arg0) {
    int result;

    result = arg0;
    m_Field24 = 0;
    m_Field20 = 0;
    if (arg0) {
        Unk_00559380 *ptr = (Unk_00559380 *)arg0;
        result = ptr->field_10;
        m_Field24 = result;
    }
    return result;
}

