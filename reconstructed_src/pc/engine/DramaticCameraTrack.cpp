// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DramaticCameraTrack.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DramaticCameraTrack::vfunc_33 (0x0041D510, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_12 (0x00065430), which was matched first;
// its addresses and names were swapped for this function's.
// DramaticCameraTrack::vfunc_33 (0x0041D510, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD59C;

class DramaticCameraTrack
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
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual int vfunc_33();
};

int DramaticCameraTrack::vfunc_33()
{
    return DAT_007FD59C;
}

// ============================================================================
// [VERIFIED] DramaticCameraTrack::vfunc_08 (0x0041D540, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// DramaticCameraTrack::vfunc_08 (0x0041D540, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD5A0;

class DramaticCameraTrack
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

int DramaticCameraTrack::vfunc_08(int a1)
{
    return *(int*)(DAT_007FD5A0 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] DramaticCameraTrack::vfunc_20 (0x0041D550, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041D550
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041D550.cpp --va 0x0041D550 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@DramaticCameraTrack@@|vfunc_20@DramaticCameraTrack@' --size 46

// Same machine code as DramaticCameraTrack::vfunc_20 (0x000E8A00), which was matched first;
// its addresses and names were swapped for this function's.
// DramaticCameraTrack::vfunc_20 (0x0041D550, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0041D550 {
    int sub_00418C40(int, int);
};

extern "C" int DAT_007BD6D0;
extern "C" int __cdecl sub_0043CE20(int, int);

class DramaticCameraTrack {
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

int DramaticCameraTrack::vfunc_20(int arg0) {
    int value;

    value = sub_0043CE20(16, DAT_007BD6D0);
    if (value) {
        return ((Unk_0041D550 *)value)->sub_00418C40((int)this, arg0);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] DramaticCameraTrack::vfunc_03 (0x0041D6F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DramaticCameraTrack::vfunc_03 (0x0041D6F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041D4B0(void);
extern "C" void __cdecl sub_006E9810(int);

class DramaticCameraTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DramaticCameraTrack* vfunc_03(int a1);
};

DramaticCameraTrack* DramaticCameraTrack::vfunc_03(int a1)
{
    sub_0041D4B0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

