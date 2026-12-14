// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_ReactToDangerReaction.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 10 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_00 (0x0041F030, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_ReactToDangerReaction::vfunc_00 (Proto 0x0015E1B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToDangerReaction::vfunc_00 (Proto 0x0041F030, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_ReactToDangerReaction
{
public:
    virtual bool vfunc_00();
    char m_pad04[0x1C];
    bool m_Field20; // +0x20
};

bool AITask_ReactToDangerReaction::vfunc_00()
{
    return m_Field20;
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_45 (0x005344C0, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Asks the task character about the next danger-reaction time, passing the task timers.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005344C0.cpp --va 0x005344C0 --bin pc --match '?sub_005344C0@'
// bin: pc
// va: 0x005344C0
// what: Asks the task character about the next danger-reaction time, passing the task timers.
// how: clean room, written from docs/cleanroom/SPEC-047-ai-tasks-idle-chat-danger-reactions-carjacking-and-loop-monitor.md section 6
// tool: claude-opus-5-5

class CharacterObject
{
public:
    int sub_00577BA0(void* a1, void* a2, const char* name);
};

class AITask_ReactToDangerReaction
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
    virtual int sub_005344C0();

    CharacterObject* sub_0050D6B0();    // the task's character

    char m_pad04[0x5C - 0x04];
    char m_Field5C[0x14];               // +0x5C
    char m_Field70[0x04];               // +0x70
};

int AITask_ReactToDangerReaction::sub_005344C0()
{
    return sub_0050D6B0()->sub_00577BA0(m_Field70, m_Field5C, "nextReactToDangerReactionTime");
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_47 (0x005344E0, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_ReactToObservedReactions" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005344E0.cpp --va 0x005344E0 --bin pc --size 101 --match 'vfunc_47@AITask_ReactToDangerReaction@@|vfunc_47@AITask_ReactToDangerReaction@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005344E0
// what: Returns the id 0x4920B0 gives for "gAITW_ReactToObservedReactions" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00127430 (AITask_ReactToDangerReaction::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToDangerReaction::vfunc_47 (0x00127430, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_ReactToDangerReaction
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
    virtual int vfunc_47();
};

// C++ linkage: it may throw, so the PC build guards the first call with an exception frame.
int __cdecl sub_004920B0(const char* name, int a2);

int AITask_ReactToDangerReaction::vfunc_47()
{
    static int id = sub_004920B0("gAITW_ReactToObservedReactions", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_49 (0x00534560, 50 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00534560
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00534560.cpp --va 0x00534560 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_49@AITask_ReactToDangerReaction@@|vfunc_49@AITask_ReactToDangerReaction@' --size 50

// Same machine code as AITask_ReactToDangerReaction::vfunc_46 (Proto 0x0010B970), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToDangerReaction::vfunc_49 (Proto 0x00534560, 50 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_0057A5D0();
};

extern "C" void __cdecl sub_00511EC0(int);

class AITask_ReactToDangerReaction {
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
    virtual void vfunc_48();
    virtual void vfunc_49();
    int sub_0050D6B0(int, int);
    char m_pad04[0x50];
    int m_Field54; // +0x54
    char m_pad58[0x1C];
    bool m_Field74; // +0x74
};

void AITask_ReactToDangerReaction::vfunc_49() {
    int value;

    if (this) {
        value = (int)(&m_Field54);
    } else {
        value = 0;
    }
    sub_00511EC0(value);
    value = sub_0050D6B0(3, 4000);
    ((Object *)value)->sub_0057A5D0();
    m_Field74 = false;
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_00 (0x005345A0, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_ReactToDangerReaction::vfunc_00 (Proto 0x0010B9F0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToDangerReaction::vfunc_00 (Proto 0x005345A0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_ReactToDangerReaction
{
public:
    virtual void vfunc_00(int a1);
    char m_pad04[0x18];
    bool m_Field1C; // +0x1C
};

void AITask_ReactToDangerReaction::vfunc_00(int a1)
{
    m_Field1C = true;
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_48 (0x005345B0, 315 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably combines several timed operations for the same position handle.
// ============================================================================
// bin: pc
// va: 0x005345B0
// what: Probably combines several timed operations for the same position handle.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_005345B0.cpp --va 0x005345B0 --bin pc --match sub_005345B0@Self
struct Pos;
struct Manager{
 int sub_00529BE0(int);int sub_00529F10(const Pos*,float,int);int sub_00529DD0(const int*,int);int sub_00529600(int,int,int);
};
extern "C" int __cdecl sub_00511610(int,float);
extern "C" float __cdecl sub_005709D0();
extern "C" int __cdecl sub_004013C0(int);
struct Vec{float x,y,z;};
struct Pos{
 int handle;Vec pos;int callback;
 void sub_004015D0();
 Pos(int h){handle=h;callback=0;sub_004015D0();}
 int apply(Manager* m,int x)const{return m->sub_00529F10(this,sub_005709D0(),x);}
 bool valid()const{return callback==0 && sub_004013C0(handle)!=0;}
};
struct Self{char pad0[88];int f58;Pos pos;int handle;int sub_005345B0(Manager*);};
int Self::sub_005345B0(Manager* m) {
 int n0=m->sub_00529BE0(sub_00511610(1000,0.5f));
 int a=Pos(handle).apply(m,n0);
 int n1=m->sub_00529BE0(sub_00511610(1500,0.5f));
 int b=pos.apply(m,n1);
 int c=m->sub_00529BE0(100);
 int d=m->sub_00529DD0(&f58,0);
 int n2=m->sub_00529BE0(sub_00511610(1600,0.5f));
 int e=(pos.valid()?(const Pos&)pos:(const Pos&)Pos(handle)).apply(m,n2);
 int ab=m->sub_00529600(a,b,c);
 return m->sub_00529600(ab,d,e);
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_02 (0x005346F0, 36 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005346F0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005346F0.cpp --va 0x005346F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@AITask_ReactToDangerReaction@@|vfunc_02@AITask_ReactToDangerReaction@' --size 36

// unit: byte twin of xb 0x00127610 (AITask_ReactToDangerReaction::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AITask_ReactToDangerReaction::vfunc_02 (Proto 0x0010BC20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToDangerReaction::vfunc_02 (Proto 0x00127610, 36 bytes)

struct Unk_005346F0 {
    int unk00; /* off 0x00 */
    int unk04; /* off 0x04 */
    int unk08; /* off 0x08 */
    int unk0C; /* off 0x0C */
    int unk10; /* off 0x10 */
};

class AITask_ReactToDangerReaction {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
    int m_Field14; // +0x14
    int m_Field18; // +0x18
};

int AITask_ReactToDangerReaction::vfunc_02(int arg0) {
    Unk_005346F0 *ptr = (Unk_005346F0 *)arg0;
    ptr->unk00 = m_Field08;
    ptr->unk04 = m_Field0C;
    ptr->unk08 = m_Field10;
    ptr->unk0C = m_Field14;
    ptr->unk10 = m_Field18;
    return arg0;
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_00 (0x00534770, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToDangerReaction::vfunc_00 (0x00534770, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008244D4[];

class AITask_ReactToDangerReaction
{
public:
    virtual void* vfunc_00();
};

void* AITask_ReactToDangerReaction::vfunc_00()
{
    return DAT_008244D4;
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_01 (0x00534790, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToDangerReaction::vfunc_01 (0x00534790, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005347B0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_ReactToDangerReaction
{
public:
    virtual void vfunc_00();
    virtual AITask_ReactToDangerReaction* vfunc_01(int a1);
};

AITask_ReactToDangerReaction* AITask_ReactToDangerReaction::vfunc_01(int a1)
{
    sub_005347B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AITask_ReactToDangerReaction::vfunc_50 (0x00534C50, 25 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_MonitorCustomLoopState::vfunc_37 (PC 0x00534060), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x00534C50
// what: Passes the address of an internal field to a routine, or zero when the object is null.
// tool: claude-haiku
extern "C" void __cdecl sub_00511EE0(int);

class Class_00534C50
{
public:
    void sub_00534C50();
    char m_pad00[0x54];
    int m_Field54; // +0x54
};

void Class_00534C50::sub_00534C50()
{
    int a;

    if (this) {
        a = (int)((char*)this + 0x54);
    } else {
        a = 0;
    }
    sub_00511EE0(a);
}

