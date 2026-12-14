// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_IdleChatResponse.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 14 of 16 functions matched (87.50%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_00 (0x00527A50, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_00 (0x00527A50, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824138[];

class AITask_IdleChatResponse
{
public:
    virtual void* vfunc_00();
};

void* AITask_IdleChatResponse::vfunc_00()
{
    return DAT_00824138;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_01 (0x00527A60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_01 (0x00527A60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00533F70(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_IdleChatResponse
{
public:
    virtual void vfunc_00();
    virtual AITask_IdleChatResponse* vfunc_01(int a1);
};

AITask_IdleChatResponse* AITask_IdleChatResponse::vfunc_01(int a1)
{
    sub_00533F70();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_00 (0x00532EB0, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00532EB0.cpp --va 0x00532EB0 --bin pc --match 'vfunc_00@AITask_IdleChatResponse@@|vfunc_00@AITask_IdleChatResponse@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00532EB0
// unit: same source as xb 0x00126040 (AITask_IdleChatResponse::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AITask_IdleChatResponse::vfunc_00 (Proto 0x0010A630), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_00 (Proto 0x00126040, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00824A48;

class AITask_IdleChatResponse
{
public:
    virtual bool vfunc_00(int a1);
};

bool AITask_IdleChatResponse::vfunc_00(int a1)
{
    return DAT_00824A48 > 1;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_50 (0x00532EC0, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Ends an idle chat: one fewer running, then hands on to slot 52 with 1.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00532EC0.cpp --va 0x00532EC0 --bin pc --match '?sub_00532EC0@'
// bin: pc
// va: 0x00532EC0
// what: Ends an idle chat: one fewer running, then hands on to slot 52 with 1.
// how: clean room, written from docs/cleanroom/SPEC-047-ai-tasks-idle-chat-danger-reactions-carjacking-and-loop-monitor.md
// tool: claude-opus-5-5

static int DAT_00824A48;     // how many idle chats are running (file-local)

class Class_00532EC0
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15();
    virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19();
    virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23();
    virtual void vfunc_24(); virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29(); virtual void vfunc_30(); virtual void vfunc_31();
    virtual void vfunc_32(); virtual void vfunc_33(); virtual void vfunc_34(); virtual void vfunc_35();
    virtual void vfunc_36(); virtual void vfunc_37(); virtual void vfunc_38(); virtual void vfunc_39();
    virtual void vfunc_40(); virtual void vfunc_41(); virtual void vfunc_42(); virtual void vfunc_43();
    virtual void vfunc_44(); virtual void vfunc_45(); virtual void vfunc_46(); virtual void vfunc_47();
    virtual void vfunc_48(); virtual void vfunc_49();
    virtual int sub_00532EC0();
    virtual void vfunc_51();
    virtual int vfunc_52(int a1);
};

int Class_00532EC0::sub_00532EC0()
{
    DAT_00824A48--;
    return vfunc_52(1);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_52 (0x005330B0, 30 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Writes a fixed label and a value looked up from the argument to the output.
// ============================================================================
// bin: pc
// va: 0x005330B0
// what: Writes a fixed label and a value looked up from the argument to the output.
// tool: claude-haiku
extern "C" char DAT_007439B4[];
extern "C" int __stdcall sub_00532FC0(int);

class Class_005330B0
{
public:
    void sub_00532EE0(int, int);
    void sub_005330B0(int a1);
};

void Class_005330B0::sub_005330B0(int a1)
{
    sub_00532EE0((int)DAT_007439B4, sub_00532FC0(a1));
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_49 (0x005332B0, 15 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Increments a global counter and forwards the call to a sub-object's routine.
// ============================================================================
// bin: pc
// va: 0x005332B0
// what: Increments a global counter and forwards the call to a sub-object's routine.
// tool: claude-haiku
extern "C" int DAT_00824A48;

class Class_0050C220
{
public:
    void sub_0050C220();
};

class Class_005332B0
{
public:
    void sub_005332B0();
};

void Class_005332B0::sub_005332B0()
{
    DAT_00824A48 += 1;
    ((Class_0050C220*)((char*)this + 96))->sub_0050C220();
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_23 (0x005332C0, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleChatResponse::vfunc_23 (0x00126350), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_23 (0x005332C0, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445890(int, int, int, int);

class AITask_IdleChatResponse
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
    virtual void vfunc_23(int a1);
    char m_pad04[0xC0];
    int m_FieldC4; // +0xC4
};

void AITask_IdleChatResponse::vfunc_23(int a1)
{
    sub_00445890((int)this, a1, (int)(&m_FieldC4), 2);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_24 (0x005332E0, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleChatResponse::vfunc_23 (0x00126350), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_24 (0x005332E0, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004458D0(int, int, int, int);

class AITask_IdleChatResponse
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
    virtual void vfunc_24(int a1);
    char m_pad04[0xC0];
    int m_FieldC4; // +0xC4
};

void AITask_IdleChatResponse::vfunc_24(int a1)
{
    sub_004458D0((int)this, a1, (int)(&m_FieldC4), 2);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_25 (0x00533300, 44 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00533300
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00533300.cpp --va 0x00533300 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_25@AITask_IdleChatResponse@@|vfunc_25@AITask_IdleChatResponse@' --size 44

// unit: byte twin of xb 0x00126390 (AITask_IdleChatResponse::vfunc_25): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

extern "C" int __cdecl sub_004439C0(void);
extern "C" bool __cdecl sub_00445920(int, int *, int);

struct Unk_00533300 {
    char pad_00[0xC4]; /* off 0x00 */
    int unkC4;         /* off 0xC4 */
};

class AITask_IdleChatResponse {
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
    virtual bool vfunc_25(int a1);
};

bool AITask_IdleChatResponse::vfunc_25(int arg0) {
    Unk_00533300 *self = (Unk_00533300 *)this;

    if (sub_004439C0() == arg0) {
        return true;
    }
    return sub_00445920(arg0, &self->unkC4, 2);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_26 (0x00533330, 17 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleChatResponse::vfunc_24 (Proto 0x0010A990), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_26 (Proto 0x00533330, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445720(int, int);

class AITask_IdleChatResponse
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
    char m_pad04[0xC0];
    int m_FieldC4; // +0xC4
};

void AITask_IdleChatResponse::vfunc_26()
{
    sub_00445720((int)this, (int)(&m_FieldC4));
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_27 (0x00533350, 18 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleChatResponse::vfunc_25 (Proto 0x0010A9B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_27 (Proto 0x00533350, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445760(int, int);

class AITask_IdleChatResponse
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
};

void AITask_IdleChatResponse::vfunc_27()
{
    sub_00445760((int)this + 196, 2);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_28 (0x00533370, 27 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleChatResponse::vfunc_26 (Proto 0x0010A9D0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_28 (Proto 0x00533370, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00445790(int, int, int);

class AITask_IdleChatResponse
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
    virtual int vfunc_28(int a1);
};

int AITask_IdleChatResponse::vfunc_28(int a1)
{
    return *(int*)sub_00445790(a1, (int)this + 196, 2);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_47 (0x00533580, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_47 (0x00533580, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00533240(void);

class AITask_IdleChatResponse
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
};

void AITask_IdleChatResponse::vfunc_47()
{
    sub_00533240();
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_44 (0x00533DD0, 59 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00533DD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00533DD0.cpp --va 0x00533DD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@AITask_IdleChatResponse@@|vfunc_44@AITask_IdleChatResponse@' --size 59

// Same machine code as AITask_IdleChatResponse::vfunc_44 (0x00126E00), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatResponse::vfunc_44 (0x00533DD0, 59 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void vfunc_29(int);
    int sub_004BF5D0(int);
};

extern "C" int __cdecl sub_00533CA0(void);

class AITask_IdleChatResponse {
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
    virtual bool vfunc_25(int);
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
};

struct Unk_00533DD0 {
    char pad_00[4]; /* off 0x0 */
    int unk04;      /* off 0x4 */
};

void AITask_IdleChatResponse::vfunc_44() {
    int value;

    value = sub_00533CA0();
    if (!vfunc_25(((Object *)value)->sub_004BF5D0(((Unk_00533DD0 *)value)->unk04))) {
        value = sub_00533CA0();
        ((Object *)((Object *)value)->sub_004BF5D0(((Unk_00533DD0 *)value)->unk04))->vfunc_29((int)this);
    }
}

