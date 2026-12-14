// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PromptHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PromptHUD::vfunc_00 (0x005D87B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PromptHUD::vfunc_00 (0x005D87B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082A140[];

class PromptHUD
{
public:
    virtual void* vfunc_00();
};

void* PromptHUD::vfunc_00()
{
    return DAT_0082A140;
}

// ============================================================================
// [VERIFIED] PromptHUD::vfunc_29 (0x005D8830, 132 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up six stored game strings and stores their numeric IDs in fields at startup.
// ============================================================================
// bin: pc
// va: 0x005D8830
// what: Looks up six stored game strings and stores their numeric IDs in fields at startup.
// tool: claude-haiku
extern "C" char DAT_00756A58[];
extern "C" char DAT_00756A4C[];
extern "C" char DAT_00756A40[];
extern "C" char DAT_00756A34[];
extern "C" char DAT_00756A28[];
extern "C" char DAT_00756A1C[];
extern "C" int __cdecl sub_00438F20(char* s);
extern "C" int __cdecl sub_004C0D70(char* s, int i);

class Class_005D8830
{
public:
    void sub_005D8830();
    void sub_005A3870();
    char m_pad00[0x6C];
    int m_Field6C;
    int m_Field70;
    int m_Field74;
    int m_Arr78[3];
    int m_Field84;
    int m_Field88;
};

void Class_005D8830::sub_005D8830()
{
    sub_005A3870();
    m_Field70 = sub_00438F20(DAT_00756A58);
    m_Field74 = sub_00438F20(DAT_00756A4C);
    m_Field88 = sub_00438F20(DAT_00756A40);
    m_Field84 = sub_00438F20(DAT_00756A34);
    m_Field6C = sub_00438F20(DAT_00756A28);
    for (int i = 0; i < 3; i++) {
        m_Arr78[i] = sub_00438F20((char*)sub_004C0D70(DAT_00756A1C, i));
    }
}

// ============================================================================
// [VERIFIED] PromptHUD::vfunc_04 (0x005D88C0, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PromptHUD::vfunc_04 (0x001AC160), which was matched first;
// its addresses and names were swapped for this function's.
// PromptHUD::vfunc_04 (0x005D88C0, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field6C
{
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
    virtual void vfunc_17(int);
};

extern "C" void __stdcall sub_005A38A0(int);

class PromptHUD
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
    char m_pad04[0x68];
    Field6C* m_Field6C; // +0x6C
};

void PromptHUD::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    vfunc_29();
    a1 = 0;
    m_Field6C->vfunc_17(a1);
}

// ============================================================================
// [VERIFIED] PromptHUD::vfunc_45 (0x005D88F0, 97 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005D88F0.cpp --va 0x005D88F0 --bin pc --match 'vfunc_45@PromptHUD@@|vfunc_45@PromptHUD@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005D88F0
// unit: same source as xb 0x001AC190 (PromptHUD::vfunc_45): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// PromptHUD::vfunc_45 (0x001AC190, 100 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field8C
{
    void sub_0042C1A0();
};

extern "C" bool __stdcall sub_005A44F0(int);

class PromptHUD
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
    char m_pad04[0x88];
    Field8C* m_Field8C; // +0x8C
    Field8C* m_Field90; // +0x90
    Field8C* m_Field94; // +0x94
    int m_Field98; // +0x98
    bool m_Field9C; // +0x9C
};

bool PromptHUD::vfunc_45(int a1)
{
    if (sub_005A44F0(a1)) {
        return true;
    }
    if (*(bool*)((int)m_Field8C + 42)) {
        m_Field8C->sub_0042C1A0();
    }
    if (*(bool*)((int)m_Field90 + 42)) {
        m_Field90->sub_0042C1A0();
    }
    if (*(bool*)((int)m_Field94 + 42)) {
        m_Field94->sub_0042C1A0();
    }
    m_Field9C = false;
    m_Field98 = -1;
    return false;
}

// ============================================================================
// [VERIFIED] PromptHUD::vfunc_01 (0x005D8B80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PromptHUD::vfunc_01 (0x005D8B80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D87C0(void);
extern "C" void __cdecl sub_0043CE70(int);

class PromptHUD
{
public:
    virtual void vfunc_00();
    virtual PromptHUD* vfunc_01(int a1);
};

PromptHUD* PromptHUD::vfunc_01(int a1)
{
    sub_005D87C0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PromptHUD::vfunc_44 (0x005D8FA0, 111 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D8FA0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D8FA0.cpp --va 0x005D8FA0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@PromptHUD@@|vfunc_44@PromptHUD@' --size 111

// unit: same source as xb 0x001AC8C0 (PromptHUD::vfunc_44): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// PromptHUD::vfunc_44 (0x001AC8C0, 114 bytes)

struct Field8C
{
    void sub_0042C1F0();
};

struct Unk_005D8FA0
{
    char pad_00[0x2A]; // +0x00
    bool field_2A;     // +0x2A
};

struct Unk_005D8FA0_2
{
    char pad_00[0x44]; // +0x00
    int field_44;      // +0x44
    char pad_48[0x5];  // +0x48
    bool field_4D;     // +0x4D
};

extern "C" int DAT_00829F2C;
extern "C" bool DAT_00829F35;
extern "C" int DAT_0082A028;
extern "C" bool __stdcall sub_005A3D20(int);

class PromptHUD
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
    void sub_005D8D90();
    char m_pad04[0x88];
    Field8C* m_Field8C; // +0x8C
    Field8C* m_Field90; // +0x90
};

bool PromptHUD::vfunc_44(int arg0)
{
    Unk_005D8FA0* field8C;
    Unk_005D8FA0* field90;
    Unk_005D8FA0_2* ptr;

    if (sub_005A3D20(arg0)) {
        return true;
    }
    if (DAT_00829F2C < 0x7FFFFFFF && !DAT_00829F35) {
        field8C = (Unk_005D8FA0*)m_Field8C;
        if (!field8C->field_2A) {
            m_Field8C->sub_0042C1F0();
        }
    }
    ptr = (Unk_005D8FA0_2*)DAT_0082A028;
    if (ptr->field_44 < 0x7FFFFFFF && !ptr->field_4D) {
        field90 = (Unk_005D8FA0*)m_Field90;
        if (!field90->field_2A) {
            m_Field90->sub_0042C1F0();
        }
    }
    sub_005D8D90();
    return false;
}

// ============================================================================
// [VERIFIED] PromptHUD::vfunc_35 (0x005D90F0, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PromptHUD::vfunc_35 (0x001ACA30), which was matched first;
// its addresses and names were swapped for this function's.
// PromptHUD::vfunc_35 (0x005D90F0, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __stdcall sub_005A3AF0(int, int, int);

class PromptHUD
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
    virtual bool vfunc_35(int a1, int a2, int a3);
    void sub_005D8EA0(int);
};

bool PromptHUD::vfunc_35(int a1, int a2, int a3)
{
    if (sub_005A3AF0(a1, 0, 0)) {
        return true;
    }
    if ((unsigned char)a1) {
        sub_005D8EA0(0);
    }
    return false;
}

