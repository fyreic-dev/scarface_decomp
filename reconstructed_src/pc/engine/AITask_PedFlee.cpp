// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_PedFlee.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 9 of 10 functions matched (90.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_40 (0x005116B0, 136 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the civilian retreat time (the gAITW_CivilianRetreat tuning value, read once) when the task is forced or its 5-second timer has run, else 0.
// ============================================================================
// bin: pc
// va: 0x005116B0
// what: Returns the civilian retreat time (the gAITW_CivilianRetreat tuning value, read once) when the task is forced or its 5-second timer has run, else 0.
// tool: Claude Opus 5.5 (matching swarm)

#define _DLL
#include <stdlib.h>

extern "C" char DAT_0073F9A8[];

const char* __cdecl sub_00491F50(const char* name);

struct Class_005116B0_Timer
{
    bool sub_005292E0(int ms);
};

class AITask_PedFlee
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
    char m_Pad04[0x4C];
    Class_005116B0_Timer m_Field50;
    char m_Pad51[0xC4 - 0x51];
    int m_FieldC4;
};

int AITask_PedFlee::vfunc_40()
{
    int delay = 0;
    if (m_FieldC4 != 0 || m_Field50.sub_005292E0(5000)) {
        static int s_00823810 = atoi(sub_00491F50(DAT_0073F9A8));
        delay = s_00823810;
    }
    return delay;
}

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_00 (0x00511790, 23 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_PedFlee::vfunc_00 (Proto 0x000F1EB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PedFlee::vfunc_00 (Proto 0x00511790, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080AC04;

class AITask_PedFlee
{
public:
    virtual bool vfunc_00();
    char m_pad04[0x70];
    int m_Field74; // +0x74
};

bool AITask_PedFlee::vfunc_00()
{
    return (*(int*)(DAT_0080AC04 + 44) - m_Field74) > 500;
}

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_01 (0x005117B0, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_PedFlee::vfunc_01 (Proto 0x000F1ED0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PedFlee::vfunc_01 (Proto 0x005117B0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0050D6B0();
};

class AITask_PedFlee
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void AITask_PedFlee::vfunc_01()
{
    ((Object*)(int)this + -76)->sub_0050D6B0();
}

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_02 (0x00511A50, 214 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns a position offset from the current object's location.
// ============================================================================
// bin: pc
// va: 0x00511A50
// what: Returns a position offset from the current object's location.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00511A50.cpp --va 0x00511A50 --bin pc --match sub_00511A50@Self
extern "C" void _ReadWriteBarrier();
struct Vec{float x,y,z;};
struct Unk_00511A50{
    volatile float unk00;     /* off 0x0 */
    volatile float unk04;     /* off 0x4 */
    volatile float unk08;     /* off 0x8 */
};
struct Obj{char pad[0x54];Vec dir;int pad60;Vec pos;};
struct Ray{char data[24];void sub_004014A0(Obj*);};
struct Pos{int id;Vec pos;int cb;void sub_004015D0();
Pos(int i):id(i),cb(0){sub_004015D0();}
Pos(const Vec&v):id(0),pos(v),cb(0){}};
struct Base{Obj*sub_0050D6B0();};
extern "C" float* sub_0050F070(float*,float);
extern "C" bool sub_0050F3C0(const Ray*,float,float,int);
extern "C" float DAT_0074612C;
struct Global{char pad[16];int id;};
extern "C" Global*DAT_00825A78;
struct Self{Pos sub_00511A50();};
Pos Self::sub_00511A50(){
Obj*p=((Base*)((char*)this-0x4c))->sub_0050D6B0();
struct Frame{float angle;Vec v;union{Ray ray;struct{int pad[2];float z;}scratch;};} f;
f.ray.sub_004014A0(p);
if(sub_0050F3C0(&f.ray,20.0f,*sub_0050F070(&f.angle,1.0f),3)){
return Pos(DAT_00825A78->id);
}

Unk_00511A50*view=(Unk_00511A50*)&p->dir;
float x=view->unk00*DAT_0074612C;
float y=view->unk04*DAT_0074612C;
f.scratch.z=view->unk08*DAT_0074612C;
f.v.x=p->pos.x-x;f.v.y=p->pos.y-y;f.v.z=p->pos.z-f.scratch.z;
return Pos(f.v);
}

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_39 (0x00511F90, 99 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00511F90
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00511F90.cpp --va 0x00511F90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_39@AITask_PedFlee@@|vfunc_39@AITask_PedFlee@' --size 99

struct Object {
    void sub_004FA500(int);
    void sub_00570BC0();
    bool sub_00572C30();
    void sub_00577040(int, int);
};

struct Unk_00511F90_2 {
    char pad_00[0x1B0]; /* off 0x0 */
    Object unk1B0;      /* off 0x1B0 */
};

extern "C" int __cdecl sub_0050D6B0(void);
extern "C" void __cdecl sub_00511EE0(int);

class Class_00511F90 {
  public:
    void sub_00511F90();
    int sub_0050D6C0();
    void sub_0050EFB0(int);
    char m_pad00[0x4C];
    int m_Field4C; // +0x4C
    char m_pad50[0x6C];
    unsigned char m_FieldBC; // +0xBC
    char m_padBD[0x7];
    int m_FieldC4; // +0xC4
};

void Class_00511F90::sub_00511F90() {
    int value;

    value = sub_0050D6B0();
    ((Unk_00511F90_2 *)value)->unk1B0.sub_00570BC0();
    if (m_FieldC4 >= 8) {
        sub_00511EE0((int)(&m_Field4C));
    }
    sub_0050EFB0(0);
    if (!((Object *)value)->sub_00572C30()) {
        ((Object *)value)->sub_00577040(m_FieldBC, 0);
    }
    ((Object *)sub_0050D6C0())->sub_004FA500(0);
}

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_00 (0x00512100, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PedFlee::vfunc_00 (0x00512100, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008243F8[];

class AITask_PedFlee
{
public:
    virtual void* vfunc_00();
};

void* AITask_PedFlee::vfunc_00()
{
    return DAT_008243F8;
}

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_03 (0x00512110, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PedFlee::vfunc_03 (0x00512110, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00745EE4;

class AITask_PedFlee
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float vfunc_03();
};

float AITask_PedFlee::vfunc_03()
{
    return DAT_00745EE4;
}

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_01 (0x00512210, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PedFlee::vfunc_01 (0x00512210, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00512230(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_PedFlee
{
public:
    virtual void vfunc_00();
    virtual AITask_PedFlee* vfunc_01(int a1);
};

AITask_PedFlee* AITask_PedFlee::vfunc_01(int a1)
{
    sub_00512230();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AITask_PedFlee::vfunc_41 (0x00512380, 172 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00512380
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00512380.cpp --va 0x00512380 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_41@AITask_PedFlee@@|vfunc_41@AITask_PedFlee@' --size 172

// Same machine code as AITask_PedFlee::vfunc_41 (0x00109850), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PedFlee::vfunc_41 (0x00512380, 172 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field50 {
    int sub_005292E0(int);
};

struct Object {
    void sub_00501300();
    int sub_0051F3F0();
    int sub_005708F0(int);
    void sub_00570BC0();
};

class AITask_PedFlee {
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
    int sub_0050D6B0();
    int sub_0050D6C0();
    void sub_00511B30();
    void sub_00512000(int);
    void sub_00512120();
    char m_pad04[0x4C];
    Field50 m_Field50; // +0x50
    char m_pad51[0x57];
    int m_FieldA8; // +0xA8
    char m_padAC[0x18];
    int m_FieldC4; // +0xC4
};

struct Unk_00512380_2 {
    char pad_00[0x154]; /* off 0x0 */
    void *unk154;       /* off 0x154 */
};

struct Unk_00512380_3 {
    char pad_00[0x1B0]; /* off 0x0 */
    Object unk1B0;      /* off 0x1B0 */
};

void AITask_PedFlee::vfunc_41() {
    Unk_00512380_2 *ptr;
    Unk_00512380_3 *subobj;
    int result, value;

    result = m_Field50.sub_005292E0(5000);
    if ((unsigned char)result) {
        sub_00512120();
        m_FieldA8 = 1;
    }
    if (m_FieldC4 == 8) {
        ptr = (Unk_00512380_2 *)sub_0050D6C0();
        result = ((Object *)ptr->unk154)->sub_0051F3F0();
        if ((unsigned char)result) {
            sub_00512000(9);
        }
    }
    result = sub_0050D6C0();
    ((Object *)result)->sub_00501300();
    subobj = (Unk_00512380_3 *)sub_0050D6B0();
    subobj->unk1B0.sub_00570BC0();
    result = m_FieldC4;
    if (result == 9) {
        sub_00511B30();
        return;
    }
    value = 2;
    if (result == 7) {
        value = 1;
    }
    subobj = (Unk_00512380_3 *)sub_0050D6B0();
    subobj->unk1B0.sub_005708F0(value);
    sub_0050D6C0();
}

