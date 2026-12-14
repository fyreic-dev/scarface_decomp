// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDTrackable.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 10 of 11 functions matched (90.91%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_00 (0x005CF420, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTrackable::vfunc_00 (0x005CF420, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829714[];

class HUDTrackable
{
public:
    virtual void* vfunc_00();
};

void* HUDTrackable::vfunc_00()
{
    return DAT_00829714;
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_04 (0x005CF570, 74 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTrackable::vfunc_04 (0x001A2A70), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTrackable::vfunc_04 (0x005CF570, 74 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field84
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int, int, int);
};

extern "C" void __stdcall sub_005A38A0(int);

class HUDTrackable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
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
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59(int);
    virtual void vfunc_60();
    char m_pad04[0x68];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    char m_pad74[0x4];
    int m_Field78; // +0x78
    char m_pad7C[0x8];
    Field84* m_Field84; // +0x84
    char m_pad88[0x10];
    int m_Field98; // +0x98
};

void HUDTrackable::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    vfunc_29();
    vfunc_59(m_Field98);
    vfunc_60();
    m_Field84->vfunc_07(m_Field78, (int)(&m_Field6C), (int)(&m_Field70));
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_60 (0x005CF5C0, 40 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies a fixed 4-byte value into two fields of this object.
// ============================================================================
// bin: pc
// va: 0x005CF5C0
// what: Copies a fixed 4-byte value into two fields of this object.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001A5440 (0x001A5440), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005CF5C0 (0x005CF5C0, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0072FC64[];
extern "C" void __cdecl sub_006DE9B0(int, int, int);

class Class_005CF5C0
{
public:
    void sub_005CF5C0();
    char m_pad00[0x6C];
    int m_Field6C; // +0x6C
};

void Class_005CF5C0::sub_005CF5C0()
{
    sub_006DE9B0((int)(&m_Field6C), (int)DAT_0072FC64, 4);
    sub_006DE9B0((int)this + 112, (int)DAT_0072FC64, 4);
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_54 (0x005CF5F0, 124 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates two linked components while active and clears the active flag on completion.
// ============================================================================
// bin: pc
// va: 0x005CF5F0
// what: Updates two linked components while active and clears the active flag on completion.
// how: read
// tool: gpt-6-luna
extern "C" void __stdcall sub_005A3990(int a);
struct V2 { virtual void v0(int a)=0; virtual void v1(int a)=0; virtual unsigned char v2()=0; };
struct V3 { virtual void v0(int a)=0; virtual unsigned char v1()=0; virtual void v2(unsigned char a)=0; };
struct Obj { char pad0[0x60]; unsigned char f60; char pad1[0x84-0x61]; V2* f84; V3* f88; void sub_005CF5F0(int a); };
void Obj::sub_005CF5F0(int a) {
 unsigned char bl=1;
 if (f60&1) {
  sub_005A3990(a);
  if (f84->v2()) f84->v1(a); else bl=0;
  if (f88) {
   f88->v2(!bl);
   if (!bl && f88->v1()) { f60 &= 0xfe; return; }
   f88->v0(a);
  } else if (!bl) f60 &= 0xfe;
 }
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_45 (0x005CF670, 83 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: HUDTrackable: unless the base step (0x193D50) says yes, registers its second base (+0x64) under valueDBKey and valueMaxDBKey (0xEBA00); false.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005CF670.cpp --va 0x005CF670 --bin pc --match 'vfunc_45@HUDTrackable@'
// bin: pc
// va: 0x005CF670
// what: HUDTrackable: unless the base step (0x193D50) says yes, registers its second base (+0x64) under valueDBKey and valueMaxDBKey (0xEBA00); false.
// how: twin
// unit: byte twin of xb 0x001A2B40 (xb_001A2B40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Class_004309D0
{
public:
    virtual void vfunc_00();
};

class Class_00430570
{
public:
    void sub_004309D0(int key, Class_004309D0* listener);
};

extern "C" Class_00430570* __cdecl sub_00430570();

class Class_005A44F0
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
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool vfunc_45(int a1);
    bool sub_005A44F0(int a1);
    char m_pad04[0x60];
};

class HUDTrackable : public Class_005A44F0, public Class_004309D0
{
public:
    virtual bool vfunc_45(int a1);
    char m_pad68[0x28];
    int m_valueDBKey;      // +0x90
    int m_valueMaxDBKey;   // +0x94
};

bool HUDTrackable::vfunc_45(int a1)
{
    if (sub_005A44F0(a1)) {
        return true;
    }
    sub_00430570()->sub_004309D0(m_valueDBKey, this);
    sub_00430570()->sub_004309D0(m_valueMaxDBKey, this);
    return false;
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_37 (0x005CF6D0, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDTrackable::vfunc_37 (0x001A2BA0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005CF6D0
// what: Calls sub_005A4580(a1, 0) on this trackable HUD element and returns whether the result is non-zero.
// tool: Gemini 4 Neon

class HUDTrackable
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
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual unsigned char vfunc_37(int a1, int a2);
    unsigned char sub_005A4580(int a1, int a2);
};

unsigned char HUDTrackable::vfunc_37(int a1, int)
{
    return sub_005A4580(a1, 0) != 0;
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_59 (0x005CF6F0, 33 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When the part at +0x74 is set, passes it the float argument as a whole number through its slot 29.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005CF6F0.cpp --va 0x005CF6F0 --bin pc --match '?sub_005CF6F0@'
// bin: pc
// va: 0x005CF6F0
// what: When the part at +0x74 is set, passes it the float argument as a whole number through its slot 29.
// how: clean room, written from docs/cleanroom/SPEC-051-hud-members-weapons-timer-trackables-and-dialogs.md
// tool: claude-opus-5-5

class Class_005CF6F0_Part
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
    virtual void vfunc_29(unsigned char value);
};

class Class_005CF6F0
{
public:
    void sub_005CF6F0(float value);
    char m_pad00[0x74];
    Class_005CF6F0_Part* m_Field74;
};

void Class_005CF6F0::sub_005CF6F0(float value)
{
    if (m_Field74)
        m_Field74->vfunc_29((unsigned char)value);
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_01 (0x005CFC00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTrackable::vfunc_01 (0x005CFC00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005CF390(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDTrackable
{
public:
    virtual void vfunc_00();
    virtual HUDTrackable* vfunc_01(int a1);
};

HUDTrackable* HUDTrackable::vfunc_01(int a1)
{
    sub_005CF390();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_00 (0x005CFC20, 39 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CFC20
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CFC20.cpp --va 0x005CFC20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@HUDTrackable@@|vfunc_00@HUDTrackable@' --size 39

// Same machine code as HUDTrackable::vfunc_00 (0x001A30E0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDTrackable::vfunc_00 (0x005CFC20, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005CFC20 {
    char pad_00[0x8]; // +0x00
    int field_08;     // +0x08
};

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
};

class HUDTrackable {
  public:
    virtual void vfunc_00(int a1, int a2);
    int m_Field04; // +0x04
    char m_pad08[0x18];
    int m_Field20; // +0x20
    char m_pad24[0x8];
    int m_Field2C; // +0x2C
};

void HUDTrackable::vfunc_00(int arg0, int arg1) {
    if (arg0 == m_Field2C) {
        Unk_005CFC20 *ptr = (Unk_005CFC20 *)arg1;
        int value = ptr->field_08;
        m_Field04 = value;
        ((Object *)m_Field20)->vfunc_03(value);
        *(unsigned char *)((char *)this - 0x4) |= 1;
    }
}

// ============================================================================
// [VERIFIED] HUDTrackable::vfunc_44 (0x005CFC50, 118 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: HUDTrackable: unless the base step (0x193620) says yes, reads valueDBKey into +0x68 (0xEB690), gives it to +0x84, sets bit 0 of +0x60, registers for both keys.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005CFC50.cpp --va 0x005CFC50 --bin pc --match 'vfunc_44@HUDTrackable@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005CFC50
// what: HUDTrackable: unless the base step (0x193620) says yes, reads valueDBKey into +0x68 (0xEB690), gives it to +0x84, sets bit 0 of +0x60, registers for both keys.
// how: twin
// unit: same source as xb 0x001A3110 (xb_001A3110): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Class_00430920
{
public:
    virtual void vfunc_00();
};

class Class_00430570
{
public:
    int sub_00430580(int key, int a2);
    void sub_00430920(int key, Class_00430920* listener, int a3);
};

extern "C" Class_00430570* __cdecl sub_00430570();

class Class_005CFC50
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int value);
};

class Class_005A3D20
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
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual bool vfunc_44(int a1);
    bool sub_005A3D20(int a1);
    char m_pad04[0x5C];
    unsigned char m_Flag60_0 : 1;   // +0x60
};

class HUDTrackable : public Class_005A3D20, public Class_00430920
{
public:
    virtual bool vfunc_44(int a1);
    int m_Field68;                // +0x68
    char m_pad6C[0x18];
    Class_005CFC50* m_Field84;    // +0x84
    char m_pad88[0x08];
    int m_valueDBKey;             // +0x90
    int m_valueMaxDBKey;          // +0x94
};

bool HUDTrackable::vfunc_44(int a1)
{
    if (sub_005A3D20(a1)) {
        return true;
    }
    m_Field68 = sub_00430570()->sub_00430580(m_valueDBKey, 0);
    m_Field84->vfunc_04(m_Field68);
    m_Flag60_0 = 1;
    sub_00430570()->sub_00430920(m_valueDBKey, this, 0);
    sub_00430570()->sub_00430920(m_valueMaxDBKey, this, 0);
    return false;
}

