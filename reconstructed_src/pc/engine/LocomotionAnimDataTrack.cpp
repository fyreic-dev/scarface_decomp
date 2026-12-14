// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LocomotionAnimDataTrack.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LocomotionAnimDataTrack::vfunc_08 (0x0041E7D0, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041E7D0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041E7D0.cpp --va 0x0041E7D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@LocomotionAnimDataTrack@@|vfunc_08@LocomotionAnimDataTrack@' --size 25

// Same machine code as LocomotionAnimDataTrack::vfunc_08 (0x000E9840), which was matched first;
// its addresses and names were swapped for this function's.
// LocomotionAnimDataTrack::vfunc_08 (0x0041E7D0, 25 bytes)

extern "C" int DAT_007BB364[];

class LocomotionAnimDataTrack {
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

int LocomotionAnimDataTrack::vfunc_08(int arg0) {
    int result = 0;

    if (arg0 >= 0 && (unsigned int)arg0 < 3) {
        result = DAT_007BB364[arg0];
    }
    return result;
}

// ============================================================================
// [VERIFIED] LocomotionAnimDataTrack::vfunc_03 (0x0041E870, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LocomotionAnimDataTrack::vfunc_03 (0x0041E870, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041E770(void);
extern "C" void __cdecl sub_006E9810(int);

class LocomotionAnimDataTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual LocomotionAnimDataTrack* vfunc_03(int a1);
};

LocomotionAnimDataTrack* LocomotionAnimDataTrack::vfunc_03(int a1)
{
    sub_0041E770();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] LocomotionAnimDataTrack::vfunc_22 (0x0041E890, 70 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041E890
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041E890.cpp --va 0x0041E890 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_22@LocomotionAnimDataTrack@@|vfunc_22@LocomotionAnimDataTrack@' --size 70

// unit: byte twin of xb 0x000E98C0 (LocomotionAnimDataTrack::vfunc_22): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Object {
    int sub_0040D400(int);
    bool sub_005722B0();
};

extern "C" int __cdecl sub_00443A00(int);

struct Unk_000041E890 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
    char pad_14[0x8];  /* off 0x14 */
    int unk1c;         /* off 0x1c */
};

class LocomotionAnimDataTrack {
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
    virtual bool vfunc_22(int a1);
};

bool LocomotionAnimDataTrack::vfunc_22(int a1) {
    Unk_000041E890 *obj = (Unk_000041E890 *)a1;
    int value;

    if (a1 != 0) {
        value = obj->unk10;
        if (value != 0 && !((Object *)sub_00443A00(obj->unk1c))->sub_005722B0()) {
            return ((Object *)value)->sub_0040D400((int)this + 20);
        }
    }
    return true;
}

