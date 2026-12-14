// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Animation360Track.cpp (16 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 16 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_33 (0x0041B960, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlobalVehicleSound::vfunc_12 (0x00065430), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Track::vfunc_33 (0x0041B960, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD544;

class Animation360Track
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

int Animation360Track::vfunc_33()
{
    return DAT_007FD544;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_08 (0x0041B990, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Track::vfunc_08 (0x0041B990, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007FD548;

class Animation360Track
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

int Animation360Track::vfunc_08(int a1)
{
    return *(int*)(DAT_007FD548 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_20 (0x0041B9A0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041B9A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041B9A0.cpp --va 0x0041B9A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_20@Animation360Track@@|vfunc_20@Animation360Track@' --size 42

// unit: byte twin of xb 0x000E73A0 (Animation360Track::vfunc_20): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as Animation360Track::vfunc_20 (Proto 0x000D4D20), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Track::vfunc_20 (Proto 0x000E73A0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00415080(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class Animation360Track {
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

int Animation360Track::vfunc_20(int a1) {
    int value;

    value = sub_0043CE20(40, 10);
    if (value) {
        return ((Object *)value)->sub_00415080((int)this, a1);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_22 (0x0041B9D0, 39 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041B9D0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041B9D0.cpp --va 0x0041B9D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_22@Animation360Track@@|vfunc_22@Animation360Track@' --size 39

// unit: byte twin of xb 0x000E73D0 (Animation360Track::vfunc_22): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// Animation360Track::vfunc_22 (0x000E73D0, 39 bytes)

struct Object {
    int sub_0040D400(int);
};

struct Unk_0041B9D0 {
    char pad_00[0x10]; /* off 0x00 */
    Object *field_10;  /* off 0x10 */
};

struct Unk_0041B9D0_2 {
    char pad_00[0x1C]; /* off 0x00 */
    int field_1C;      /* off 0x1C */
};

class Animation360Track {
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

bool Animation360Track::vfunc_22(int arg0) {
    Unk_0041B9D0 *ptr = (Unk_0041B9D0 *)arg0;
    Unk_0041B9D0_2 *self = (Unk_0041B9D0_2 *)this;
    Object *obj;

    if (ptr) {
        obj = ptr->field_10;
        if (obj) {
            return obj->sub_0040D400((int)&self->field_1C);
        }
    }
    return true;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_23 (0x0041BA00, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the float member at +0xC.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041BA00.cpp --va 0x0041BA00 --bin pc --match sub_0041BA00
// bin: pc
// va: 0x0041BA00
// what: Returns the float member at +0xC.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0041BA00
{
public:
    char m_Pad00[0xC];
    float m_Field0C;
    float sub_0041BA00();
};

float Class_0041BA00::sub_0041BA00()
{
    return m_Field0C;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_24 (0x0041BA10, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a number at +0xC and returns true.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041BA10.cpp --va 0x0041BA10 --bin pc --match 'vfunc_24@?$FightActionController@VEnterExitScriptTrack@fight@@@FightTree@@|vfunc_24@?$FightActionController@'
// bin: pc
// va: 0x0041BA10
// what: Stores a number at +0xC and returns true.
// how: twin
// unit: same source as xb 0x000226F0 (FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_24): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'set float field, return true', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_0041BA10
{
public:
    bool sub_0041BA10(float value);
    char m_pad00[0xC];
    float m_FieldC; // +0xC
};

bool Class_0041BA10::sub_0041BA10(float value)
{
    m_FieldC = value;
    return true;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_03 (0x0041BA20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Track::vfunc_03 (0x0041BA20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041B900(void);
extern "C" void __cdecl sub_006E9810(int);

class Animation360Track
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Animation360Track* vfunc_03(int a1);
};

Animation360Track* Animation360Track::vfunc_03(int a1)
{
    sub_0041B900();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_18 (0x0041E550, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041E550.cpp --va 0x0041E550 --bin pc --match 'vfunc_18@FightTrack@@|vfunc_18@FightTrack@'
// bin: pc
// va: 0x0041E550
// unit: same source as xb 0x000E7430 (FightTrack::vfunc_18): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as FightTrack::vfunc_18 (Proto 0x000D6C30), which was matched first;
// its addresses and names were swapped for this function's.
// FightTrack::vfunc_18 (Proto 0x000E7430, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FightTrack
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
    virtual int vfunc_18(int a1);
};

int FightTrack::vfunc_18(int a1)
{
    *(int*)a1 = -0x10000;
    return a1;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_19 (0x00435D80, 18 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00435D80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00435D80.cpp --va 0x00435D80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_19@?$FightActionController@VEnterExitScriptTrack@fight@@@FightTree@@|vfunc_19@?$FightActionController@' --size 18

// unit: byte twin of xb 0x000226C0 (FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_19): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_19 (0x000226C0, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace fight {
class EnterExitScriptTrack;
}

struct Unk_00435D80 {
    int(__cdecl **vtable)(void); /* off 0x0 */
};

namespace FightTree {
template <class T0> class FightActionController {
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
    virtual int vfunc_19(int a1);
};
} // namespace FightTree

template <> int FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_19(int arg0) {
    Unk_00435D80 *obj;
    int result;

    result = 0;
    if (arg0) {
        obj = (Unk_00435D80 *)arg0;
        result = obj->vtable[4]();
    }
    return result;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_25 (0x004DA2F0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the float member at +0x10.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004DA2F0.cpp --va 0x004DA2F0 --bin pc --match sub_004DA2F0
// bin: pc
// va: 0x004DA2F0
// what: Returns the float member at +0x10.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_004DA2F0
{
public:
    char m_Pad00[0x10];
    float m_Field10;
    float sub_004DA2F0();
};

float Class_004DA2F0::sub_004DA2F0()
{
    return m_Field10;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_16 (0x004E1420, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as TimedFightTrack::vfunc_16 (Proto 0x00020640), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Track::vfunc_16 (Proto 0x004E1420, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Animation360Track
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
    virtual float vfunc_16();
    char m_pad04[0x10];
    float m_Field14; // +0x14
};

float Animation360Track::vfunc_16()
{
    return m_Field14;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_32 (0x0050DF80, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the constant 0x1.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0050DF80.cpp --va 0x0050DF80 --bin pc --match sub_0050DF80
// bin: pc
// va: 0x0050DF80
// what: Returns the constant 0x1.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

int __cdecl sub_0050DF80()
{
    return 0x1;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_21 (0x00643DC0, 79 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up an object through a virtual call and tests whether its x and y position passes the given query.
// ============================================================================
// bin: pc
// va: 0x00643DC0
// what: Looks up an object through a virtual call and tests whether its x and y position passes the given query.
// tool: claude-haiku
class Q_00643DC0 {
public:
    bool sub_00645280(float x, float y, void* p);
};

class Obj_00643DC0 {
public:
    bool sub_00643DC0(void* p, Q_00643DC0* q);
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {} virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {} virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual float v16();
    virtual float v17();
    virtual void v18() {}
    virtual void v19() {}
    virtual void* v20(void* p);
};

bool Obj_00643DC0::sub_00643DC0(void* p, Q_00643DC0* q) {
    void* edi = v20(p);
    if (edi == 0) {
        return false;
    }
    float x = v16();
    float y = v17();
    return q->sub_00645280(x, y, edi);
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_26 (0x006484B0, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006484B0.cpp --va 0x006484B0 --bin pc --match 'sub_006484B0'
// bin: pc
// va: 0x006484B0
// unit: byte twin of xb 0x00182910 (sub_00182910): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_006484B0 (0x00182910, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_006484B0
{
public:
    bool sub_006484B0(int a1);
    char m_pad00[0x10];
    int m_Field10; // +0x10
};

bool Class_006484B0::sub_006484B0(int a1)
{
    m_Field10 = a1;
    return true;
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_31 (0x0064F920, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: FightTree::FightActionController<fight::EnterExitScriptTrack>: Does nothing (an empty function, e.g. a base-class default).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064F920.cpp --va 0x0064F920 --bin pc --match 'vfunc_31@?$FightActionController@VEnterExitScriptTrack@fight@@@FightTree@@|vfunc_31@?$FightActionController@'
// bin: pc
// va: 0x0064F920
// what: FightTree::FightActionController<fight::EnterExitScriptTrack>: Does nothing (an empty function, e.g. a base-class default).
// how: twin
// unit: byte twin of xb 0x001E0B70 (FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_31): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: gemini-3.8-flash (the xb match), carried over by port_twins.py

// FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_31 (0x001E0B70, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace fight { class EnterExitScriptTrack; }

namespace FightTree { 
template <class T0> class FightActionController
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
    virtual void vfunc_31(int a1, int a2);
};
}

template <> void FightTree::FightActionController<fight::EnterExitScriptTrack>::vfunc_31(int a1, int a2)
{
}

// ============================================================================
// [VERIFIED] Animation360Track::vfunc_17 (0x00673700, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as TimedFightTrack::vfunc_17 (Proto 0x00020650), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Track::vfunc_17 (Proto 0x00673700, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Animation360Track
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
    virtual float vfunc_17();
    char m_pad04[0x14];
    float m_Field18; // +0x18
};

float Animation360Track::vfunc_17()
{
    return m_Field18;
}

