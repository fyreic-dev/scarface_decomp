// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AnimationTrack.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AnimationTrack::vfunc_33 (0x0041BBD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_12 (0x00065430), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationTrack::vfunc_33 (0x0041BBD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD550;

class AnimationTrack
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

int AnimationTrack::vfunc_33()
{
    return DAT_007FD550;
}

// ============================================================================
// [VERIFIED] AnimationTrack::vfunc_08 (0x0041BC00, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationTrack::vfunc_08 (0x0041BC00, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD554;

class AnimationTrack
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

int AnimationTrack::vfunc_08(int a1)
{
    return *(int*)(DAT_007FD554 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] AnimationTrack::vfunc_20 (0x0041BC10, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041BC10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041BC10.cpp --va 0x0041BC10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@AnimationTrack@@|vfunc_20@AnimationTrack@' --size 45

// unit: byte twin of xb 0x000E7540 (AnimationTrack::vfunc_20): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AnimationTrack::vfunc_20 (Proto 0x000D4EB0), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationTrack::vfunc_20 (Proto 0x000E7540, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00415F20(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class AnimationTrack {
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

int AnimationTrack::vfunc_20(int a1) {
    int value;

    value = sub_0043CE20(224, 10);
    if (value) {
        return ((Object *)value)->sub_00415F20((int)this, a1);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] AnimationTrack::vfunc_03 (0x0041BD10, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationTrack::vfunc_03 (0x0041BD10, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041BB70(void);
extern "C" void __cdecl sub_006E9810(int);

class AnimationTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual AnimationTrack* vfunc_03(int a1);
};

AnimationTrack* AnimationTrack::vfunc_03(int a1)
{
    sub_0041BB70();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AnimationTrack::vfunc_22 (0x0041BD30, 70 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041BD30
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041BD30.cpp --va 0x0041BD30 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_22@AnimationTrack@@|vfunc_22@AnimationTrack@' --size 70

// unit: byte twin of xb 0x000E9670 (AnimationTrack::vfunc_22): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Object {
    int sub_0040D400(int);
    bool sub_005722B0();
};

extern "C" int __cdecl sub_00443A00(int);

struct Unk_000041BD30 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
    char pad_14[0x8];  /* off 0x14 */
    int unk1c;         /* off 0x1c */
};

class AnimationTrack {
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

bool AnimationTrack::vfunc_22(int a1) {
    Unk_000041BD30 *obj = (Unk_000041BD30 *)a1;
    int value;

    if (a1 != 0) {
        value = obj->unk10;
        if (value != 0 && !((Object *)sub_00443A00(obj->unk1c))->sub_005722B0()) {
            return ((Object *)value)->sub_0040D400((int)this + 28);
        }
    }
    return true;
}

// ============================================================================
// [VERIFIED] AnimationTrack::vfunc_27 (0x0041F5A0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041F5A0.cpp --va 0x0041F5A0 --bin pc --match 'vfunc_27@AnimationTrack@@|vfunc_27@AnimationTrack@'
// bin: pc
// va: 0x0041F5A0
// unit: byte twin of xb 0x002D6850 (AnimationTrack::vfunc_27): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AnimationTrack::vfunc_27 (Proto 0x000D5F30), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationTrack::vfunc_27 (Proto 0x002D6850, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AnimationTrack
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
    virtual int vfunc_27();
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

int AnimationTrack::vfunc_27()
{
    return m_Field20;
}

// ============================================================================
// [VERIFIED] AnimationTrack::vfunc_28 (0x00699480, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00699480.cpp --va 0x00699480 --bin pc --match 'vfunc_02@FunctionDeclStmtNode@@|vfunc_02@FunctionDeclStmtNode@'
// bin: pc
// va: 0x00699480
// unit: byte twin of xb 0x0006BD80 (FunctionDeclStmtNode::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FunctionDeclStmtNode::vfunc_02 (0x0006BD80, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FunctionDeclStmtNode
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02(int a1);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

int FunctionDeclStmtNode::vfunc_02(int a1)
{
    m_Field20 = a1;
    return a1;
}

