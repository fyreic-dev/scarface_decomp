// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DismemberTrack.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DismemberTrack::vfunc_08 (0x0041D020, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// DismemberTrack::vfunc_08 (0x0041D020, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD594;

class DismemberTrack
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
    virtual int vfunc_08(int a1);
};

int DismemberTrack::vfunc_08(int a1)
{
    return *(int*)(DAT_007FD594 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] DismemberTrack::vfunc_20 (0x0041D030, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041D030
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041D030.cpp --va 0x0041D030 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@DismemberTrack@@|vfunc_20@DismemberTrack@' --size 42

// unit: byte twin of xb 0x000E8580 (DismemberTrack::vfunc_20): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as DismemberTrack::vfunc_20 (Proto 0x000D5FC0), which was matched first;
// its addresses and names were swapped for this function's.
// DismemberTrack::vfunc_20 (Proto 0x000E8580, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00418320(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class DismemberTrack {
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
    virtual int vfunc_20(int a1);
};

int DismemberTrack::vfunc_20(int a1) {
    int value;

    value = sub_0043CE20(36, 10);
    if (value) {
        return ((Object *)value)->sub_00418320((int)this, a1);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] DismemberTrack::vfunc_33 (0x0041D060, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041D060.cpp --va 0x0041D060 --bin pc --match 'vfunc_33@DismemberTrack@@|vfunc_33@DismemberTrack@'
// bin: pc
// va: 0x0041D060
// unit: byte twin of xb 0x000E85B0 (DismemberTrack::vfunc_33): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// Same machine code as GlobalVehicleSound::vfunc_12 (0x00065430), which was matched first;
// its addresses and names were swapped for this function's.
// DismemberTrack::vfunc_33 (0x000E85B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD590;

class DismemberTrack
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
    virtual int vfunc_33();
};

int DismemberTrack::vfunc_33()
{
    return DAT_007FD590;
}

// ============================================================================
// [VERIFIED] DismemberTrack::vfunc_03 (0x0041D100, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DismemberTrack::vfunc_03 (0x0041D100, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041CFA0(void);
extern "C" void __cdecl sub_006E9810(int);

class DismemberTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DismemberTrack* vfunc_03(int a1);
};

DismemberTrack* DismemberTrack::vfunc_03(int a1)
{
    sub_0041CFA0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

