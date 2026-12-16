// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_IdleChatResponse.cpp (16 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 16 functions are matched.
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
// [VERIFIED] AITask_IdleChatResponse::vfunc_45 (0x00533630, 243 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: On passing state and character checks, invokes callbacks, sets state to one and returns a random threshold test; otherwise returns false.
// ============================================================================
// bin: pc
// va: 0x00533630
// what: On passing state and character checks, invokes callbacks, sets state to one and returns a random threshold test; otherwise returns false.
// tool: floor-recovery
// how: read

struct CGlob { char p[0xac]; int f_ac; };
extern "C" CGlob* __cdecl sub_0050D6B0(void);
extern "C" bool __cdecl sub_00401410(int);
extern "C" float __cdecl sub_004C10F0(void);
extern "C" float __cdecl sub_00492110(const char*, int) throw(...);
extern "C" int DAT_00824af8;
extern "C" float DAT_00824af4;
extern "C" char DAT_00743a4c;

class CA {
public:
    char p[8];
    bool sub_005292E0(int);
    int sub_0050C1F0(void);
    bool sub_0050C2A0(void);
    void sub_00673C00(void);
};

class CFoo {
public:
    virtual void v0(){} virtual void v1(){} virtual void v2(){} virtual void v3(){}
    virtual void v4(){} virtual void v5(){} virtual void v6(){} virtual void v7(){}
    virtual void v8(){} virtual void v9(){} virtual void v10(){} virtual void v11(){}
    virtual void v12(){} virtual void v13(){} virtual void v14(){} virtual void v15(){}
    virtual void v16(){} virtual void v17(){} virtual void v18(){} virtual void v19(){}
    virtual void v20(){} virtual void v21(){} virtual void v22(){} virtual void v23(){}
    virtual void v24(){} virtual void v25(){} virtual void v26(){} virtual void v27(){}
    virtual void v28(){} virtual void v29(){} virtual void v30(){} virtual void v31(){}
    virtual void v32(){} virtual void v33(){} virtual void v34(){} virtual void v35(){}
    virtual void v36(){} virtual void v37(){} virtual void v38(){} virtual void v39(){}
    virtual void v40(){} virtual void v41(){} virtual void v42(){} virtual void v43(){}
    virtual void v44(){} virtual void v45(){} virtual void v46(){} virtual void v47(){}
    virtual void v48(){} virtual void v49(){} virtual void v50(){} virtual void v51(){}
    virtual void vf52(int);
    char p1[0x58 - 4];
    CA a58;
    CA a60;
    char p2[0xb0 - 0x68];
    int fb0;
    void sub_0050D6C0(void);
    bool sub_00533630(void);
};

bool CFoo::sub_00533630(void) {
    bool bl = false;
    if (sub_0050D6B0()->f_ac <= 2) {
        if (a58.sub_005292E0(0x5dc)) {
            if (sub_00401410(a60.sub_0050C1F0()) && a60.sub_0050C2A0()) {
                sub_0050D6C0();
                a60.sub_00673C00();
                sub_0050D6C0();
                static float DAT_00824AF4 = sub_00492110(&DAT_00743a4c, 0);
                if (sub_004C10F0() < DAT_00824AF4) {
                    bl = true;
                    sub_0050D6C0();
                }
                vf52(1);
                fb0 = 1;
            }
        }
    }
    return bl;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatResponse::vfunc_48 (0x00533850, 272 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a result using a handle-based AI action, a 1500-valued object, refreshed coordinates, and a final call with 15000.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00533850.cpp --va 0x00533850 --bin pc --match sub_00533850@Obj
// bin: pc
// what: Returns a result using a handle-based AI action, a 1500-valued object, refreshed coordinates, and a final call with 15000.
// va: 0x00533850
// tool: claude-haiku
// how: read

extern "C" char DAT_00743054[];
struct Class_006EBBD0{int data[3];~Class_006EBBD0();};
struct Root:Class_006EBBD0{int x;Class_006EBBD0 b;char pad[12];int y;};
Root __cdecl sub_0049BA80(int);
extern "C" float __cdecl sub_005709E0();
struct Loc{int value,xyz[3],callback;void sub_004015D0();};
struct Handle{int sub_0050C1F0();};
struct Builder{
 int sub_0052B120(int,const Root&,int,const char*,int);
 int sub_00529BE0(int);int sub_005296A0(int,int,int);int sub_00529590(int,int);
 int sub_00529F10(Loc*,float,int);int sub_00529FB0(int,int);
};
struct Obj{char pad[0x60];Handle handle;int sub_005333D0(int);int sub_005334A0(int);int sub_00533730(Builder*,int);int sub_00533850(Builder*);};
int Obj::sub_00533850(Builder*b){
 int h=handle.sub_0050C1F0();
 Root root=sub_0049BA80(sub_005334A0(sub_005333D0(h)));
 int a=b->sub_0052B120(h,root,24,DAT_00743054,0);
 int wait=b->sub_00529BE0(1500);
 int t=b->sub_005296A0(wait,sub_00533730(b,h),2);
 int item=b->sub_00529590(a,t);
 Loc loc;loc.value=h;loc.callback=0;loc.sub_004015D0();
 int u=b->sub_00529F10(&loc,sub_005709E0(),item);
 return b->sub_00529FB0(15000,u);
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

