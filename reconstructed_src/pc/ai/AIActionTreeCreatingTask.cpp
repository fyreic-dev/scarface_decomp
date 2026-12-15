// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionTreeCreatingTask.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 14 of 15 functions matched (93.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_00 (0x004F7B60, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether sub_000CA1C0 on the member at +0x108 answers no.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F7B60.cpp --va 0x004F7B60 --bin pc --match 'vfunc_00@AIActionTreeCreatingTask@@|vfunc_00@AIActionTreeCreatingTask@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F7B60
// what: Says whether sub_000CA1C0 on the member at +0x108 answers no.
// how: twin
// unit: same source as xb 0x000EF270 (AIActionTreeCreatingTask::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'not of a member's answer', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Member_004F7B60
{
public:
    bool sub_00401220();
};

class Class_004F7B60
{
public:
    int sub_004F7B60();
    char m_pad00[0x108];
    Member_004F7B60 m_Field108; // +0x108
};

int Class_004F7B60::sub_004F7B60()
{
    return !m_Field108.sub_00401220();
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_40 (0x004F7D30, 84 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004F7D30
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004F7D30.cpp --va 0x004F7D30 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_40@AIActionTreeCreatingTask@@|vfunc_40@AIActionTreeCreatingTask@' --size 84

// unit: same source as xb 0x000EF380 (AIActionTreeCreatingTask::vfunc_40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// AIActionTreeCreatingTask::vfunc_40 (0x000EF380, 83 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field5C {
    int sub_0052C360();
};

extern "C" int DAT_0080AC04;
extern "C" bool __cdecl sub_00535EE0(int, int);
extern "C" int __cdecl sub_00535F20(void);

class AIActionTreeCreatingTask {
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
    virtual int vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual int vfunc_44();
    char m_pad04[0x54];
    int m_Field58;     // +0x58
    Field5C m_Field5C; // +0x5C
    char m_pad5D[0x3];
    int m_Field60; // +0x60
};

struct Unk_004F7D30_2 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

int AIActionTreeCreatingTask::vfunc_40() {
    int value, limit;

    value = vfunc_44();
    if (value > 0 && m_Field58 != 0) {
        if (sub_00535EE0((int)(&m_Field60), 2000)) {
            return sub_00535F20() + 1;
        }
        limit = ((Unk_004F7D30_2 *)DAT_0080AC04)->unk2C;
        if (m_Field5C.sub_0052C360() > limit) {
            return sub_00535F20() + 1;
        }
    }
    return value;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_02 (0x004F7DD0, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIActionTreeCreatingTask::vfunc_02 (0x00123920), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_02 (0x004F7DD0, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004015D0();
};

extern "C" int DAT_00825A78;

class AIActionTreeCreatingTask
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02(int a1);
};

int AIActionTreeCreatingTask::vfunc_02(int a1)
{
    *(int*)a1 = *(int*)(DAT_00825A78 + 16);
    *(int*)(a1 + 16) = 0;
    ((Object*)a1)->sub_004015D0();
    return a1;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_00 (0x004F7E00, 244 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Chooses a condition test by mode and returns false for unsupported modes.
// ============================================================================
// bin: pc
// va: 0x004F7E00
// what: Chooses a condition test by mode and returns false for unsupported modes.
// how: read
// tool: gpt-6.1-sol
struct Timer{bool sub_00401220();void sub_00401200(int);};
struct Test{bool sub_005292E0(int);};
struct Player{bool sub_005720D0();};
struct Action{bool sub_0050C1B0();bool sub_0050C230();};
struct Owner{Player* sub_0050D6B0();void* sub_0050D6C0();};
struct Group{bool sub_0050B3A0();Action* sub_0050B3B0();};
extern "C" bool __cdecl sub_00535EE0(void*,int);
struct Obj{bool sub_004F7E00(int);};
bool Obj::sub_004F7E00(int mode){
 char* self=(char*)this;
 switch(mode){
 case 0:return sub_00535EE0(self+0x14,2000);
 case 1:return !((Owner*)(self-0x4c))->sub_0050D6B0()->sub_005720D0();
 case 2:{
  if(((Test*)(self+0xa0))->sub_005292E0(3000)){
   Timer* timer=(Timer*)(self+0x110);
   if(timer->sub_00401220()){
    timer->sub_00401200(4000);
    self[0x10c]=1;*(int*)(self+0xf8)=1;
   }
  }
  bool result=!((Timer*)(self+0x110))->sub_00401220();
  if(!result){
   Group* group=(Group*)((char*)((Owner*)(self-0x4c))->sub_0050D6C0()+0x3ec);
   if(group->sub_0050B3A0() &&group->sub_0050B3B0()->sub_0050C1B0() &&group->sub_0050B3B0()->sub_0050C230())result=true;
  }
  return result;
 }
 default:return 0;
 }
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_00 (0x004F8740, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_00 (0x004F8740, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823FD8[];

class AIActionTreeCreatingTask
{
public:
    virtual void* vfunc_00();
};

void* AIActionTreeCreatingTask::vfunc_00()
{
    return DAT_00823FD8;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_01 (0x004F8750, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_01 (0x004F8750, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F8770(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIActionTreeCreatingTask
{
public:
    virtual void vfunc_00();
    virtual AIActionTreeCreatingTask* vfunc_01(int a1);
};

AIActionTreeCreatingTask* AIActionTreeCreatingTask::vfunc_01(int a1)
{
    sub_004F8770();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_30 (0x0050EDB0, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores the result of virtual 36 in flag bit 1 of the byte at +0x37, then calls virtual 37.
// ============================================================================
// bin: pc
// va: 0x0050EDB0
// what: Stores the result of virtual 36 in flag bit 1 of the byte at +0x37, then calls virtual 37.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class AIActionTreeCreatingTask {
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
    virtual bool vfunc_36();
    virtual void vfunc_37();
    char pad[0x33];
    unsigned char m_b0 : 1;
    unsigned char m_b1 : 1;
};
void AIActionTreeCreatingTask::vfunc_30() { m_b1 = vfunc_36(); vfunc_37(); }

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_31 (0x0050EDD0, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIActionTreeCreatingTask::vfunc_31 (0x001065C0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_31 (0x0050EDD0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AIActionTreeCreatingTask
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
    char m_pad04[0x44];
    bool m_Field48; // +0x48
};

void AIActionTreeCreatingTask::vfunc_31()
{
    m_Field48 = false;
    vfunc_39();
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_29 (0x0050F0B0, 67 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0050F0B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0050F0B0.cpp --va 0x0050F0B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@AIActionTreeCreatingTask@@|vfunc_29@AIActionTreeCreatingTask@' --size 67

// Same machine code as AIActionTreeCreatingTask::vfunc_29 (0x001067B0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// AIActionTreeCreatingTask::vfunc_29 (0x0050F0B0, 67 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

class AIActionTreeCreatingTask {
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
    virtual bool vfunc_29();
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
    virtual bool vfunc_43();
    char m_pad04[0x34];
    int m_Field38; // +0x38
    int m_Field3C; // +0x3C
    char m_pad40[0x9];
    unsigned char m_Field49; // +0x49
};

bool AIActionTreeCreatingTask::vfunc_29() {
    Object **cursor;
    Object **last;
    bool result;

    last = (Object **)m_Field3C;
    cursor = (Object **)m_Field38;
    if (cursor != last) {
        do {
            ((Object *)*cursor)->vfunc_02();
            cursor += 1;
        } while (cursor != last);
    }
    vfunc_38();
    vfunc_42();
    result = vfunc_43();
    m_Field49 = result;
    return result;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_35 (0x0050F100, 51 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0050F100
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0050F100.cpp --va 0x0050F100 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_35@AIActionTreeCreatingTask@@|vfunc_35@AIActionTreeCreatingTask@' --size 51

// Same machine code as AIActionTreeCreatingTask::vfunc_32 (Proto 0x000EFDC0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_35 (Proto 0x0050F100, 51 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

extern "C" int __cdecl sub_00443A00(int);

struct Unk_0050F100 {
    char pad_00[0x20]; /* off 0x0 */
    int unk20;         /* off 0x20 */
    char pad_24[0x14]; /* off 0x24 */
    void *unk38;       /* off 0x38 */
    void *unk3C;       /* off 0x3C */
};

class AIActionTreeCreatingTask {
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
};

void AIActionTreeCreatingTask::vfunc_35() {
    Unk_0050F100 *self = (Unk_0050F100 *)this;
    int value;
    int *cur;
    int *end;

    value = sub_00443A00(self->unk20);
    end = (int *)self->unk3C;
    cur = (int *)self->unk38;
    if (cur != end) {
        do {
            ((Object *)*cur)->vfunc_01(value);
            cur++;
        } while (cur != end);
    }
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_32 (0x0050F140, 82 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Decides the task's next state value: asks for a new one when it is forced or the current mission matches, clears it when it is told to stop, otherwise asks only
// ============================================================================
// bin: pc
// va: 0x0050F140
// what: Decides the task's next state value: asks for a new one when it is forced or the current mission matches, clears it when it is told to stop, otherwise asks only when not yet started.
// tool: Claude Opus 5.5 (matching swarm)

extern "C" int DAT_008237DC;
int* __cdecl sub_0041EB80();

class AIActionTreeCreatingTask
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
    virtual int vfunc_40();
    char m_Pad04[0x24];
    int m_Field28;
    char m_Pad2C[0x1C];
    bool m_Field48;
    bool m_Field49;
};

void AIActionTreeCreatingTask::vfunc_32()
{
    bool run = m_Field49 == true || DAT_008237DC == *sub_0041EB80();
    if (run)
        m_Field28 = vfunc_40();
    else if (m_Field48 == true)
        m_Field28 = 0;
    else
        m_Field28 = (m_Field49 == false) ? vfunc_40() : 0;
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_33 (0x0050F1A0, 85 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates an activation flag from shared state and invokes the active handler.
// ============================================================================
// bin: pc
// va: 0x0050F1A0
// what: Updates an activation flag from shared state and invokes the active handler.
// how: read
// tool: claude-haiku
extern "C" void *__cdecl sub_0041EB80();
extern "C" int DAT_008237DC;

struct Unk_0050F1A0 {
    int field_00; /* off 0x0 */
};

struct Unk_0050F1A0_2 {
    void sub_0057A030();
};

class Class_0050F1A0 {
  public:
    virtual void vfunc_00() = 0;
    virtual void vfunc_01() = 0;
    virtual void vfunc_02() = 0;
    virtual void vfunc_03() = 0;
    virtual void vfunc_04() = 0;
    virtual void vfunc_05() = 0;
    virtual void vfunc_06() = 0;
    virtual void vfunc_07() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_09() = 0;
    virtual void vfunc_10() = 0;
    virtual void vfunc_11() = 0;
    virtual void vfunc_12() = 0;
    virtual void vfunc_13() = 0;
    virtual void vfunc_14() = 0;
    virtual void vfunc_15() = 0;
    virtual void vfunc_16() = 0;
    virtual void vfunc_17() = 0;
    virtual void vfunc_18() = 0;
    virtual void vfunc_19() = 0;
    virtual void vfunc_20() = 0;
    virtual void vfunc_21() = 0;
    virtual void vfunc_22() = 0;
    virtual void vfunc_23() = 0;
    virtual void vfunc_24() = 0;
    virtual void vfunc_25() = 0;
    virtual void vfunc_26() = 0;
    virtual void vfunc_27() = 0;
    virtual void vfunc_28() = 0;
    virtual void vfunc_29() = 0;
    virtual void vfunc_30() = 0;
    virtual void vfunc_31() = 0;
    virtual void vfunc_32() = 0;
    virtual void vfunc_33() = 0;
    virtual void vfunc_34() = 0;
    virtual void vfunc_35() = 0;
    virtual void vfunc_36() = 0;
    virtual void vfunc_37() = 0;
    virtual void vfunc_38() = 0;
    virtual void vfunc_39() = 0;
    virtual void vfunc_40() = 0;
    virtual void vfunc_41() = 0;
    void sub_0050F1A0();
    Unk_0050F1A0_2 *sub_0050D6B0();
    char m_pad04[0x44];      /* off 0x4 */
    unsigned char m_Field48; /* off 0x48 */
    unsigned char m_Field49; /* off 0x49 */
};

void Class_0050F1A0::sub_0050F1A0() {
    if (m_Field48 != 1) {
        if (m_Field49 == 1) {
            goto S;
        }
        Unk_0050F1A0 *ptr = (Unk_0050F1A0 *)sub_0041EB80();
        if (DAT_008237DC == ptr->field_00) {
        S:
            m_Field48 = 1;
        } else {
            Unk_0050F1A0 *value = (Unk_0050F1A0 *)sub_0041EB80();
            if (DAT_008237DC != value->field_00) {
                Unk_0050F1A0_2 *ptr = sub_0050D6B0();
                ptr->sub_0057A030();
            }
        }
    }
    if (m_Field48 == 1) {
        vfunc_41();
    }
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_01 (0x00534550, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_RunToAssistCorpse::vfunc_01 (Proto 0x0010B960), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_01 (Proto 0x00534550, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0050D6B0();
};

class AIActionTreeCreatingTask
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void AIActionTreeCreatingTask::vfunc_01()
{
    ((Object*)(int)this + -84)->sub_0050D6B0();
}

// ============================================================================
// [VERIFIED] AIActionTreeCreatingTask::vfunc_03 (0x00534780, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTreeCreatingTask::vfunc_03 (0x00534780, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00763E28;

class AIActionTreeCreatingTask
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float vfunc_03();
};

float AIActionTreeCreatingTask::vfunc_03()
{
    return DAT_00763E28;
}

