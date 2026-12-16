// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_WaitWhenTonyIsNear.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_WaitWhenTonyIsNear::vfunc_38 (0x00517340, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_WaitWhenTonyIsNear::vfunc_35 (Proto 0x000F6FF0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WaitWhenTonyIsNear::vfunc_38 (Proto 0x00517340, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_WaitWhenTonyIsNear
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
    char m_pad04[0x48];
    int m_Field4C; // +0x4C
};

void AITask_WaitWhenTonyIsNear::vfunc_38()
{
    m_Field4C = 0;
}

// ============================================================================
// [VERIFIED] AITask_WaitWhenTonyIsNear::vfunc_37 (0x00517350, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably raises a timed threshold to a random amount above the current time whenever it has fallen below it.
// ============================================================================
// bin: pc
// va: 0x00517350
// what: Probably raises a timed threshold to a random amount above the current time whenever it has fallen below it.
// how: read
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00517350.cpp --va 0x00517350 --bin pc --match 'sub_00517350'
// origin-what: Keeps the member at +0x4C inside the range set by the global at 0x48A5C4: below the top it is the floor of the clock time times the constant at 0x3A8E00, plus the top and 500.
// unit: same class as its Xbox twin xb 0x0010E5B0; the same text under both PC rows
// origin-how: the verified source of its Xbox twin with the addresses renamed to the PC ones; the C runtime calls go through the PC import table (__declspec(dllimport))
// origin-tool: claude-opus-5-5

extern "C" __declspec(dllimport) double __cdecl floor(double);
#pragma intrinsic(floor)
extern "C" double __cdecl sub_004C10F0();
extern "C" void __cdecl sub_00443A00(int);
extern "C" int DAT_0080AC04;
extern "C" float DAT_0073EFD0;

class Class_00517350
{
public:
    void sub_00517350();
    char m_pad00[0x20];
    int m_Field20; // +0x20
    char m_pad24[0x28];
    int m_Field4C; // +0x4C
};

void Class_00517350::sub_00517350()
{
    int top;
    sub_00443A00(m_Field20);
    top = *(int*)(DAT_0080AC04 + 40);
    if ((unsigned int)m_Field4C < (unsigned int)top) {
        m_Field4C = (int)floor(sub_004C10F0() * DAT_0073EFD0) + top + 500;
    }
}

// ============================================================================
// [VERIFIED] AITask_WaitWhenTonyIsNear::vfunc_39 (0x005173C0, 62 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005173C0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005173C0.cpp --va 0x005173C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_39@AITask_WaitWhenTonyIsNear@@|vfunc_39@AITask_WaitWhenTonyIsNear@' --size 62

// unit: byte twin of xb 0x0010E470 (AITask_WaitWhenTonyIsNear::vfunc_39): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AITask_WaitWhenTonyIsNear::vfunc_36 (Proto 0x000F7050), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WaitWhenTonyIsNear::vfunc_39 (Proto 0x0010E470, 62 bytes)

struct Object {
    void sub_004FB480(int, int);
    int sub_00572250();
    void sub_00574990(int);
};

struct Unk_005173C0 {
    char pad_00[0x20]; /* off 0x0 */
    int unk20;         /* off 0x20 */
};

extern "C" int __cdecl sub_00443A00(int);

class AITask_WaitWhenTonyIsNear {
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
    int sub_0050D6C0();
};

void AITask_WaitWhenTonyIsNear::vfunc_39() {
    Unk_005173C0 *self = (Unk_005173C0 *)this;
    Object *ptr1 = (Object *)sub_00443A00(self->unk20);
    Object *ptr2 = (Object *)sub_0050D6C0();

    if (ptr1->sub_00572250() >= 90) {
        ptr1->sub_00574990(0);
    }
    ptr2->sub_004FB480(1, 0);
}

// ============================================================================
// [VERIFIED] AITask_WaitWhenTonyIsNear::vfunc_40 (0x00517400, 324 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears the timer after its wait check and returns a configured integer if blocking, state, distance and score checks pass, otherwise zero.
// ============================================================================
// bin: pc
// va: 0x00517400
// what: Clears the timer after its wait check and returns a configured integer if blocking, state, distance and score checks pass, otherwise zero.
// tool: floor-recovery
// how: read

struct Vec { float x,y,z;  };
struct Actor {
 virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void v3()=0;virtual void v4()=0;virtual void v5()=0;virtual void v6()=0;virtual void v7()=0;virtual void v8()=0;virtual void v9()=0;virtual void v10()=0;virtual void v11()=0;virtual void v12()=0;virtual void v13()=0;virtual void v14()=0;virtual void v15()=0;virtual void v16()=0;virtual void v17()=0;virtual bool blocked()=0;
 char pad4[0x60]; Vec pos; char pad70[0x3c]; int state;
};
struct World { char pad[0x2c]; unsigned time; };
struct Check { int sub_004FECD0(Actor*); };
extern "C" Actor* DAT_00825A78;
extern "C" World* DAT_0080AC04;
extern "C" float DAT_00737760,DAT_00764544;
extern "C" char DAT_00740C5C[];
extern "C" Actor* sub_00443A00(int);
extern "C" float sub_004BF9A0(Vec,Vec);
int sub_004920B0(const char*,int);
struct Self {
 char pad[0x20]; int id; char pad24[0x2c]; unsigned time;
 Check* sub_0050D6C0();
 int sub_00517400();
};
int Self::sub_00517400(){
 if(DAT_00825A78->blocked()) return 0;
 Actor* actor=sub_00443A00(id);
 unsigned now=DAT_0080AC04->time;
 if(now<time && time-now<1000000) return 0;
 time=0;
 Check* check=sub_0050D6C0();
 if(actor->state>=3) return 0;
 float dist=sub_004BF9A0(actor->pos,DAT_00825A78->pos);
 if((check->sub_004FECD0(DAT_00825A78)>-2000 && dist<DAT_00737760) || dist<DAT_00764544) {
  static int DAT_008238DC=sub_004920B0(DAT_00740C5C,0);
  return DAT_008238DC;
 }
 return 0;
}

// ============================================================================
// [VERIFIED] AITask_WaitWhenTonyIsNear::vfunc_00 (0x00517840, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WaitWhenTonyIsNear::vfunc_00 (0x00517840, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823F80[];

class AITask_WaitWhenTonyIsNear
{
public:
    virtual void* vfunc_00();
};

void* AITask_WaitWhenTonyIsNear::vfunc_00()
{
    return DAT_00823F80;
}

// ============================================================================
// [VERIFIED] AITask_WaitWhenTonyIsNear::vfunc_01 (0x00517880, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WaitWhenTonyIsNear::vfunc_01 (0x00517880, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005177E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_WaitWhenTonyIsNear
{
public:
    virtual void vfunc_00();
    virtual AITask_WaitWhenTonyIsNear* vfunc_01(int a1);
};

AITask_WaitWhenTonyIsNear* AITask_WaitWhenTonyIsNear::vfunc_01(int a1)
{
    sub_005177E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

