// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_CarjackingResponse.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_CarjackingResponse::vfunc_45 (0x00536EB0, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: After 3 seconds of the monitor, clears the byte +0x64 and asks the character.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00536EB0.cpp --va 0x00536EB0 --bin pc --match '?sub_00536EB0@'
// bin: pc
// va: 0x00536EB0
// what: After 3 seconds of the monitor, clears the byte +0x64 and asks the character.
// how: clean room, written from docs/cleanroom/SPEC-047-ai-tasks-idle-chat-danger-reactions-carjacking-and-loop-monitor.md section 9
// tool: claude-opus-5-5

class CharacterObject
{
public:
    bool sub_005775F0();
};

class Class_005293B0
{
public:
    bool sub_005293B0(int time);
    char m_pad[0x0C];
};

class AITask_CarjackingResponse
{
public:
    bool sub_00536EB0();
    CharacterObject* sub_0050D6B0();    // the task's character
    char m_pad00[0x58];
    Class_005293B0 m_Monitor;           // +0x58
    bool m_Field64;                     // +0x64
};

bool AITask_CarjackingResponse::sub_00536EB0()
{
    bool result = false;
    if (m_Monitor.sub_005293B0(3000)) {
        m_Field64 = result;
        result = sub_0050D6B0()->sub_005775F0();
    }
    return result;
}

// ============================================================================
// [VERIFIED] AITask_CarjackingResponse::vfunc_47 (0x00536EE0, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_CarjackingResponse" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00536EE0.cpp --va 0x00536EE0 --bin pc --size 101 --match 'vfunc_47@AITask_CarjackingResponse@@|vfunc_47@AITask_CarjackingResponse@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00536EE0
// what: Returns the id 0x4920B0 gives for "gAITW_CarjackingResponse" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x001297F0 (AITask_CarjackingResponse::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CarjackingResponse::vfunc_47 (0x001297F0, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_CarjackingResponse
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

int AITask_CarjackingResponse::vfunc_47()
{
    static int id = sub_004920B0("gAITW_CarjackingResponse", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_CarjackingResponse::vfunc_00 (0x00536F50, 56 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably handles an event code: code 0 triggers a lookup chain and notifies an object, code 1 sends a fixed value.
// ============================================================================
// bin: pc
// va: 0x00536F50
// what: Probably handles an event code: code 0 triggers a lookup chain and notifies an object, code 1 sends a fixed value.
// tool: claude-haiku
extern "C" void sub_006404A0(int v);

class Obj {
public:
  void* sub_0050D6B0();
  void* sub_005755D0();
  void sub_00550040();
  void sub_00536F50(int a1);
};

void Obj::sub_00536F50(int a1) {
  switch (a1) {
  case 0: {
    Obj* t = (Obj*)((char*)this - 0x54);
    Obj* r = (Obj*)t->sub_0050D6B0();
    void* q = r->sub_005755D0();
    Obj* o = *(Obj**)((char*)q + 0xcc);
    o->sub_00550040();
    break;
  }
  case 1:
    sub_006404A0(0x32);
    break;
  }
}

// ============================================================================
// [VERIFIED] AITask_CarjackingResponse::vfunc_50 (0x00536F90, 24 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_CarjackingResponse::vfunc_47 (Proto 0x0010DD00), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CarjackingResponse::vfunc_50 (Proto 0x00536F90, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004FB480(int, int);
};

extern "C" int __cdecl sub_00443A00(int);

class AITask_CarjackingResponse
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
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    char m_pad04[0x20];
    int m_Field24; // +0x24
};

void AITask_CarjackingResponse::vfunc_50()
{
    ((Object*)sub_00443A00(m_Field24))->sub_004FB480(1, 0);
}

// ============================================================================
// [VERIFIED] AITask_CarjackingResponse::vfunc_48 (0x00536FB0, 352 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds and returns combined AI actions, optionally adding actor-name or default dialogue according to actor and object state.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00536FB0.cpp --va 0x00536FB0 --bin pc --match sub_00536FB0@Self
// bin: pc
// what: Builds and returns combined AI actions, optionally adding actor-name or default dialogue according to actor and object state.
// va: 0x00536FB0
// tool: floor-recovery
// how: read

struct Actor {int sub_00575CE0();const char* sub_00576E10();};
extern "C" Actor* DAT_00825A78;
extern "C" char DAT_00744A2C[];
struct Class_0049B310_and_0041A6E0 {char bytes[44];Class_0049B310_and_0041A6E0(const char*,int,int,int);~Class_0049B310_and_0041A6E0();void sub_0041A6E0();};
typedef Class_0049B310_and_0041A6E0 Str;
struct State {int sub_00517A10();};
struct Large {char pad[0x51c];State state;State&get(){return state;}};
struct Receiver {int sub_00529DD0(void*,bool);int sub_0052A120();int sub_00529590(int,int);int sub_00529600(int,int,int);int sub_005299A0(const Str*,bool);};
struct Self {Large* sub_0050D6C0();Actor* sub_0050D6B0();int sub_00536FB0(Receiver*);};
int Self::sub_00536FB0(Receiver* r) {
 if(DAT_00825A78->sub_00575CE0()) {
  int a=r->sub_00529DD0(this?(char*)this+0x54:0,true);
  int b=r->sub_0052A120();
  return r->sub_00529590(a,b);
 }
 if(sub_0050D6C0()->get().sub_00517A10()>=2) {
  Str str(sub_0050D6B0()->sub_00576E10(),1,1,1);
  int a=r->sub_005299A0(&str,true);
  int b=r->sub_00529DD0(this?(char*)this+0x54:0,true);
  int c=r->sub_0052A120();
  return r->sub_00529600(a,b,c);
 } else {
  Str str(DAT_00744A2C,1,1,0);
  int a=r->sub_005299A0(&str,false);
  int b=r->sub_00529DD0(this?(char*)this+0x54:0,false);
  return r->sub_00529590(a,b);
 }
}

// ============================================================================
// [VERIFIED] AITask_CarjackingResponse::vfunc_00 (0x005371A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CarjackingResponse::vfunc_00 (0x005371A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824424[];

class AITask_CarjackingResponse
{
public:
    virtual void* vfunc_00();
};

void* AITask_CarjackingResponse::vfunc_00()
{
    return DAT_00824424;
}

// ============================================================================
// [VERIFIED] AITask_CarjackingResponse::vfunc_01 (0x005371B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CarjackingResponse::vfunc_01 (0x005371B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005371D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_CarjackingResponse
{
public:
    virtual void vfunc_00();
    virtual AITask_CarjackingResponse* vfunc_01(int a1);
};

AITask_CarjackingResponse* AITask_CarjackingResponse::vfunc_01(int a1)
{
    sub_005371D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

