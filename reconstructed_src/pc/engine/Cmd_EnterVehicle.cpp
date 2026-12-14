// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Cmd_EnterVehicle.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommands::Cmd_EnterVehicle::vfunc_04 (0x0053C100, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0053C100
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0053C100.cpp --va 0x0053C100 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@Cmd_EnterVehicle@AICommands@@|vfunc_04@Cmd_EnterVehicle@AICommands@' --size 46

// Same machine code as AICommands::Cmd_EnterVehicle::vfunc_04 (0x0012E600), which was matched first;
// its addresses and names were swapped for this function's.
// AICommands::Cmd_EnterVehicle::vfunc_04 (0x0053C100, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005755D0();
    bool sub_00580920();
};

namespace AICommands {

class Cmd_EnterVehicle {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1, int a2);
};

int Cmd_EnterVehicle::vfunc_04(int a1, int a2) {
    if (((Object *)a2)->sub_005755D0()) {
        if (((Object *)a2 + 744)->sub_00580920()) {
            return 1;
        }
    }
    return 0;
}

} // namespace AICommands

// ============================================================================
// [VERIFIED] AICommands::Cmd_EnterVehicle::vfunc_05 (0x0053C130, 65 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommands::Cmd_EnterVehicle::vfunc_05 (0x0012E630), which was matched first;
// its addresses and names were swapped for this function's.
// AICommands::Cmd_EnterVehicle::vfunc_05 (0x0053C130, 65 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00516350(int);
    void sub_00516480(int);
};

extern "C" char DAT_007C89A0[];
extern "C" char DAT_007C9390[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

namespace AICommands {

class Cmd_EnterVehicle
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual bool vfunc_05(int a1, int a2, int a3);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    char m_Field0C; // +0x0C
};

bool Cmd_EnterVehicle::vfunc_05(int a1, int a2, int a3)
{
    if (sub_007027CC(a3, 0, (int)DAT_007C89A0, (int)DAT_007C9390, 0)) {
        ((Object*)a3)->sub_00516480(m_Field08);
        ((Object*)a3)->sub_00516350(m_Field0C);
    }
    return true;
}

}

