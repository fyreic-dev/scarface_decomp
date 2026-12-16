// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_DealerAttractTony.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_DealerAttractTony::vfunc_00 (0x00531F00, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets the next announcement time: the game clock plus a time from slot 53 scaled by one half.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00531F00.cpp --va 0x00531F00 --bin pc --match '?vfunc_00@AITask_FaceAndAnnounceRepeatedly@@'
// bin: pc
// va: 0x00531F00
// what: Sets the next announcement time: the game clock plus a time from slot 53 scaled by one half.
// how: clean room, written from docs/cleanroom/SPEC-047-ai-tasks-idle-chat-danger-reactions-carjacking-and-loop-monitor.md section 1
// tool: claude-opus-5-5

class Clock
{
public:
    char m_pad00[0x2C];
    int m_Time;                 // +0x2C
};
extern Clock* DAT_0080AC04;     // the game clock

int __cdecl sub_00511610(int value, float scale);

class AITask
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
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual int vfunc_53();
    char m_pad04[0x54 - 0x04];
};

class AIActionCustomLogicalEffectImplementor
{
public:
    virtual void vfunc_00(int unused);
};

class AITask_FaceAndAnnounceRepeatedly : public AITask, public AIActionCustomLogicalEffectImplementor
{
public:
    virtual void vfunc_00(int unused);
    int m_NextAnnounceTime;     // +0x58
};

void AITask_FaceAndAnnounceRepeatedly::vfunc_00(int unused)
{
    int delay = sub_00511610(vfunc_53(), 0.5f);
    m_NextAnnounceTime = DAT_0080AC04->m_Time + delay;
}

// ============================================================================
// [VERIFIED] AITask_DealerAttractTony::vfunc_47 (0x00531F30, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_DealerAttractTony" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00531F30.cpp --va 0x00531F30 --bin pc --size 101 --match 'vfunc_47@AITask_DealerAttractTony@@|vfunc_47@AITask_DealerAttractTony@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00531F30
// what: Returns the id 0x4920B0 gives for "gAITW_DealerAttractTony" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00125400 (AITask_DealerAttractTony::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_DealerAttractTony::vfunc_47 (0x00125400, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_DealerAttractTony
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

int AITask_DealerAttractTony::vfunc_47()
{
    static int id = sub_004920B0("gAITW_DealerAttractTony", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_DealerAttractTony::vfunc_53 (0x00531FA0, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gDealerAverageDelayBetweenAttracts" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00531FA0.cpp --va 0x00531FA0 --bin pc --size 101 --match 'vfunc_53@AITask_DealerAttractTony@@|vfunc_53@AITask_DealerAttractTony@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00531FA0
// what: Returns the id 0x4920B0 gives for "gDealerAverageDelayBetweenAttracts" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00125440 (AITask_DealerAttractTony::vfunc_53): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_DealerAttractTony::vfunc_53 (0x00125440, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_DealerAttractTony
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
    virtual int vfunc_53();
};

// C++ linkage: it may throw, so the PC build guards the first call with an exception frame.
int __cdecl sub_004920B0(const char* name, int a2);

int AITask_DealerAttractTony::vfunc_53()
{
    static int id = sub_004920B0("gDealerAverageDelayBetweenAttracts", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_DealerAttractTony::vfunc_45 (0x005320F0, 50 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true when a looked-up record's value matches the value this object reports.
// ============================================================================
// bin: pc
// va: 0x005320F0
// what: Returns true when a looked-up record's value matches the value this object reports.
// how: read
// tool: claude-haiku
extern "C" void* __cdecl sub_0050D6B0();

struct Ptr_00571660
{
    int* sub_00571660();
    int m_pad;
};

class Cls_005320F0
{
public:
    bool sub_005320F0();
    virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4();
    virtual int v5(); virtual int v6(); virtual int v7(); virtual int v8(); virtual int v9();
    virtual int v10(); virtual int v11(); virtual int v12(); virtual int v13(); virtual int v14();
    virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18(); virtual int v19();
    virtual int v20(); virtual int v21(); virtual int v22(); virtual int v23(); virtual int v24();
    virtual int v25(); virtual int v26(); virtual int v27(); virtual int v28(); virtual int v29();
    virtual int v30(); virtual int v31(); virtual int v32(); virtual int v33(); virtual int v34();
    virtual int v35(); virtual int v36(); virtual int v37(); virtual int v38(); virtual int v39();
    virtual int v40(); virtual int v41(); virtual int v42(); virtual int v43(); virtual int v44();
    virtual int v45(); virtual int v46(); virtual int v47(); virtual int v48(); virtual int v49();
    virtual int v50(); virtual int v51(); virtual int v52(); virtual int v53(); virtual int v54();
};

bool Cls_005320F0::sub_005320F0()
{
    bool bl = false;
    Ptr_00571660* p = (Ptr_00571660*)sub_0050D6B0();
    int* rec = p->sub_00571660();
    if (rec != 0) {
        int edi = rec[2];
        bl = (edi == v54());
    }
    return bl;
}

// ============================================================================
// [VERIFIED] AITask_DealerAttractTony::vfunc_48 (0x00532130, 287 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds an AI action chain with a game-time wait, a virtual action and owner mode 0, then wraps it using the global owner reference.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00532130.cpp --va 0x00532130 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_00532130@Cls
// bin: pc
// what: Builds an AI action chain with a game-time wait, a virtual action and owner mode 0, then wraps it using the global owner reference.
// va: 0x00532130
// tool: floor-recovery
// how: read

struct Class_0052C290{int x;void sub_0052C240(int);void sub_0052C290();Class_0052C290(int v){sub_0052C240(v);}~Class_0052C290(){sub_0052C290();}};
struct Val{int owner;int p[3];int state;void sub_004015D0();Val(int v):owner(v),state(0){sub_004015D0();}void Init(int v){owner=v;state=0;sub_004015D0();}};
struct Ctx{
 int sub_0052A0B0(Class_0052C290*,void*);int sub_0052AD90(Class_0052C290*);
 int sub_00529590(int,int);int sub_00529DD0(void*,int);
 int sub_00529600(int,int,int);int sub_00529710(int);
 int sub_0052ACD0(Val*,float);int sub_00529F10(Val*,float,int);
};
struct Global{char p[16];int owner;};
extern "C" Global* DAT_00825A78;
extern "C" float sub_005709E0();
struct Cls{
 virtual int v0();
virtual int v1();
virtual int v2();
virtual int v3();
virtual int v4();
virtual int v5();
virtual int v6();
virtual int v7();
virtual int v8();
virtual int v9();
virtual int v10();
virtual int v11();
virtual int v12();
virtual int v13();
virtual int v14();
virtual int v15();
virtual int v16();
virtual int v17();
virtual int v18();
virtual int v19();
virtual int v20();
virtual int v21();
virtual int v22();
virtual int v23();
virtual int v24();
virtual int v25();
virtual int v26();
virtual int v27();
virtual int v28();
virtual int v29();
virtual int v30();
virtual int v31();
virtual int v32();
virtual int v33();
virtual int v34();
virtual int v35();
virtual int v36();
virtual int v37();
virtual int v38();
virtual int v39();
virtual int v40();
virtual int v41();
virtual int v42();
virtual int v43();
virtual int v44();
virtual int v45();
virtual int v46();
virtual int v47();
virtual int v48();
virtual int v49();
virtual int v50();
virtual int v51();
virtual int v52(Ctx*);
 char p[0x50];int field54,field58;
 void* Get(){return this?&field54:0;}
 int sub_00532130(Ctx*);
};
int Cls::sub_00532130(Ctx*c){
 Class_0052C290 scope(0);
 int a=c->sub_0052A0B0(&scope,&field58);
 int b=c->sub_0052AD90(&scope);
 int result=c->sub_00529590(a,b);
 result=c->sub_00529600(result,v52(c),c->sub_00529DD0(Get(),0));
 result=c->sub_00529710(result);
 int owner=DAT_00825A78->owner;
 Val v(owner);result=c->sub_00529590(c->sub_0052ACD0(&v,0.15f),result);
 v.Init(owner);
 return c->sub_00529F10(&v,sub_005709E0(),result);
}

// ============================================================================
// [VERIFIED] AITask_DealerAttractTony::vfunc_52 (0x00532250, 299 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns an action built from a title selected by whether the actor's counter is at least two, plus text formatted for the owner.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00532250.cpp --va 0x00532250 --bin pc --match sub_00532250@Obj
// bin: pc
// what: Returns an action built from a title selected by whether the actor's counter is at least two, plus text formatted for the owner.
// va: 0x00532250
// tool: floor-recovery
// how: read

struct Class_006EBBD0{char bytes[12];void sub_006EBBD0();~Class_006EBBD0(){sub_006EBBD0();}};
struct Msg{Class_006EBBD0 a;int pad0;Class_006EBBD0 b;int pad1,f20,f24,f28;};
extern "C" Msg __cdecl sub_0049BBA0(const char*);
extern "C" char DAT_0072fc64[],DAT_00743570[];
extern "C" char* __cdecl strcpy(char*,const char*);
struct Text {char value[36];void set(const char*s){strcpy(value,s?s:DAT_0072fc64);}};
extern "C" const Text* __cdecl sub_00533390();
extern "C" const char* __cdecl sub_00535B50(Text*);
extern "C" const char* __cdecl sub_00492520(void*,int,const char*);
struct Counter{int sub_00517A10();};
struct Actor{char pad[0x51c];Counter c;Counter& value(){return *(Counter*)((char*)this+0x51c);}};
struct Manager{int sub_0052B210(Msg*,const char*,int,int);};
struct Obj{Actor*sub_0050D6C0();void*sub_0050D6B0();int sub_00532250(Manager*);};
int Obj::sub_00532250(Manager*mgr){
 Text title=*sub_00533390();
 if(sub_0050D6C0()->value().sub_00517A10()>=2){Text temp;title.set(sub_00535B50(&temp));}
 Text other;
 other.set(sub_00492520(sub_0050D6B0(),1,DAT_00743570));
 Msg msg=sub_0049BBA0(title.value);
 return mgr->sub_0052B210(&msg,other.value,0,0);
}

// ============================================================================
// [VERIFIED] AITask_DealerAttractTony::vfunc_00 (0x00532590, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_DealerAttractTony::vfunc_00 (0x00532590, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008245DC[];

class AITask_DealerAttractTony
{
public:
    virtual void* vfunc_00();
};

void* AITask_DealerAttractTony::vfunc_00()
{
    return DAT_008245DC;
}

// ============================================================================
// [VERIFIED] AITask_DealerAttractTony::vfunc_01 (0x00532660, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_DealerAttractTony::vfunc_01 (0x00532660, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00532610(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_DealerAttractTony
{
public:
    virtual void vfunc_00();
    virtual AITask_DealerAttractTony* vfunc_01(int a1);
};

AITask_DealerAttractTony* AITask_DealerAttractTony::vfunc_01(int a1)
{
    sub_00532610();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

