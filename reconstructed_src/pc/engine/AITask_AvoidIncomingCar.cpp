// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_AvoidIncomingCar.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 10 of 11 functions matched (90.91%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_49 (0x0052ECA0, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052ECA0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052ECA0.cpp --va 0x0052ECA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_49@AITask_AvoidIncomingCar@@|vfunc_49@AITask_AvoidIncomingCar@' --size 41

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0052ECA0 (PC 0x0052ECA0, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_004FA500(int);
};

extern "C" void __cdecl sub_00511EC0(int);

class Class_0052ECA0 {
  public:
    void sub_0052ECA0();
    int sub_0050D6C0();
    char m_pad00[0x6C];
    int m_Field6C; // +0x6C
};

void Class_0052ECA0::sub_0052ECA0() {
    int value;

    if (this) {
        value = (int)(&m_Field6C);
    } else {
        value = 0;
    }
    sub_00511EC0(value);
    ((Object *)sub_0050D6C0())->sub_004FA500(10);
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_50 (0x0052ECD0, 25 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes the address of an internal field to a routine.
// ============================================================================
// bin: pc
// va: 0x0052ECD0
// what: Passes the address of an internal field to a routine.
// tool: claude-haiku
extern "C" void __cdecl sub_00511EE0(int);

class Class_0052ECD0
{
public:
    void sub_0052ECD0();
    char m_pad00[0x6C];
    int m_Field6C; // +0x6C
};

void Class_0052ECD0::sub_0052ECD0()
{
    int p = this ? (int)&m_Field6C : 0;
    sub_00511EE0(p);
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_47 (0x0052ECF0, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_AvoidVehicle" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0052ECF0.cpp --va 0x0052ECF0 --bin pc --size 101 --match 'vfunc_47@AITask_AvoidIncomingCar@@|vfunc_47@AITask_AvoidIncomingCar@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0052ECF0
// what: Returns the id 0x4920B0 gives for "gAITW_AvoidVehicle" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00122730 (AITask_AvoidIncomingCar::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_AvoidIncomingCar::vfunc_47 (0x00122730, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_AvoidIncomingCar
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

int AITask_AvoidIncomingCar::vfunc_47()
{
    static int id = sub_004920B0("gAITW_AvoidVehicle", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_01 (0x0052ED60, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_AvoidIncomingCar::vfunc_01 (0x00122770), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_AvoidIncomingCar::vfunc_01 (0x0052ED60, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0050D6B0();
};

class AITask_AvoidIncomingCar
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void AITask_AvoidIncomingCar::vfunc_01()
{
    ((Object*)(int)this + -108)->sub_0050D6B0();
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_00 (0x0052EE40, 151 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves and type-checks a target before issuing a request with a position and a fixed limit.
// ============================================================================
// bin: pc
// va: 0x0052EE40
// what: Resolves and type-checks a target before issuing a request with a position and a fixed limit.
// how: read
// tool: claude-haiku
extern "C" int __cdecl sub_00443A30(int a, int b);
extern "C" int __cdecl sub_007027CC(int a, int b, int c, int d, int e);
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007B8CBC[];

struct Vec3_0052EE40 {
    int x;
    int y;
    int z;
};

struct Arg_0052EE40 {
    int tag;
    int x;
    int y;
    int z;
    int w;
};

struct Inner_0052EE40 {
    char* sub_0050D6B0();
    void* sub_0050D6C0(int a, int b, int c, int d, int e, int f, int g);
    void sub_00507770();
};

struct Class_0052EE40 {
    void sub_0052EE40(int a1);
};

void Class_0052EE40::sub_0052EE40(int a1)
{
    char* self = (char*)this;
    int r = sub_00443A30(*(int*)(self - 8), 0);
    int edi = sub_007027CC(r, 0, (int)DAT_007B8C70, (int)DAT_007B8CBC, 0);
    *(int*)(self + 0x20) = *(int*)(self + 0x20) + 1;
    if (*(int*)(self + 0x20) == 2) {
        char* p;
        if (edi == 0) {
            p = ((Inner_0052EE40*)(self - 0x68))->sub_0050D6B0() + 0x64;
        } else {
            p = (char*)edi + 0x64;
        }
        Vec3_0052EE40* q = (Vec3_0052EE40*)p;
        Arg_0052EE40 v;
        v.tag = 0;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        v.w = 0;
        void* o = ((Inner_0052EE40*)(self - 0x68))->sub_0050D6C0(0x20, (int)&v, 0x42c80000, edi, 0, 0, 0);
        ((Inner_0052EE40*)o)->sub_00507770();
    }
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_02 (0x0052EEE0, 78 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052EEE0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0052EEE0 (PC 0x0052EEE0, 78 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct FieldM6C
{
    int sub_0050D6B0();
};

struct Object
{
    void sub_004015D0();
};

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007B8CBC[];
extern "C" int __cdecl sub_00443A30(int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class Class_0052EEE0
{
public:
    int sub_0052EEE0(int a1);
};

int Class_0052EEE0::sub_0052EEE0(int a1)
{
    int r_eax;

    r_eax = *(int*)((char*)this - 0xC);
    r_eax = sub_00443A30(r_eax, 0);
    r_eax = sub_007027CC(r_eax, 0, (int)DAT_007B8C70, (int)DAT_007B8CBC, 0);
    if (!r_eax) {
        r_eax = ((FieldM6C*)(int)(((char*)this - 0x6C)))->sub_0050D6B0();
    }
    r_eax = *(int*)(r_eax + 16);
    *(int*)a1 = r_eax;
    *(int*)(a1 + 16) = 0;
    ((Object*)a1)->sub_004015D0();
    r_eax = a1;
    return r_eax;
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_00 (0x0052F460, 205 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: The AvoidIncomingCar task's slot-0 query on its +0x64 part: 0 asks the task itself (0x52EF30), 1 whether +0x20 is
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0052F460.cpp --va 0x0052F460 --bin pc --match 'vfunc_00@Class_0052F460'
// bin: pc
// va: 0x0052F460
// what: The AvoidIncomingCar task's slot-0 query on its +0x64 part: 0 asks the task itself (0x52EF30), 1 whether +0x20 is
// what: below a console float (parsed once into a static), 2 returns the +0x1C flag; anything else false.
// tool: Claude Opus 5.5 (swarm2 T3)
// how: `bool result = false; switch` (the `xor al,al` before the `sub ecx,0` chain); case 1 `result = a < s; return result;`
// how: gives `mov al,1`/`xor al,al` exits (`return a < s;` gives `mov eax,1`); the owner reached as `this - 0x64`.

// AITask_AvoidIncomingCar::vfunc_00 (PC 0x0052F460, 205 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

extern "C" char DAT_00742D38[];
const char* __cdecl sub_00491F50(const char* name);        // the console's "get variable"
float __cdecl sub_004C0880(const char* text);

class AITask_AvoidIncomingCar;

// The task's part at +0x64 (its own table, slot 0 here).
class Class_0052F460
{
public:
    virtual bool vfunc_00(int a1);
    AITask_AvoidIncomingCar* Outer() { return (AITask_AvoidIncomingCar*)((char*)this - 0x64); }
    char m_pad04[0x18];
    bool m_Field1C; // +0x1C
    char m_pad1D[0x3];
    float m_Field20; // +0x20
};

class AITask_AvoidIncomingCar
{
public:
    bool sub_0052EF30();
};

bool Class_0052F460::vfunc_00(int a1)
{
    bool result = false;
    switch (a1) {
    case 0:
        result = Outer()->sub_0052EF30();
        break;
    case 1: {
        static float s_008249BC = sub_004C0880(sub_00491F50(DAT_00742D38));
        result = m_Field20 < s_008249BC;
        return result;
    }
    case 2:
        return m_Field1C;
    }
    return result;
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_45 (0x0052F8A0, 192 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether the avoid-incoming-car task should start: its timer is running with under 1000 left and the car check passes (the alerted ETA setting is read once,
// ============================================================================
// bin: pc
// va: 0x0052F8A0
// what: Says whether the avoid-incoming-car task should start: its timer is running with under 1000 left and the car check passes (the alerted ETA setting is read once, in milliseconds).
// tool: Claude Opus 5.5 (matching swarm)
// verify: --match ?vfunc_45@AITask_AvoidIncomingCar@@ --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

int __cdecl sub_00491F50(const char* name);
float __cdecl sub_004C0880(int value);

struct Class_00401240
{
    int sub_00401240();
    bool sub_00401260();
};

class AITask_AvoidIncomingCar
{
public:
    virtual bool vfunc_45();
    bool sub_0052EF30();
    char m_Pad04[0x54];
    Class_00401240 m_Field58;
};

bool AITask_AvoidIncomingCar::vfunc_45()
{
    static int s_008249D0 = (int)(sub_004C0880(sub_00491F50("gAvoidVehicle_AlertedETA")) * 1000.0f);
    if (m_Field58.sub_00401260() && m_Field58.sub_00401240() < 1000 && sub_0052EF30())
        return true;
    return false;
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_00 (0x0052FAF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_AvoidIncomingCar::vfunc_00 (0x0052FAF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823E78[];

class AITask_AvoidIncomingCar
{
public:
    virtual void* vfunc_00();
};

void* AITask_AvoidIncomingCar::vfunc_00()
{
    return DAT_00823E78;
}

// ============================================================================
// [VERIFIED] AITask_AvoidIncomingCar::vfunc_01 (0x0052FB00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_AvoidIncomingCar::vfunc_01 (0x0052FB00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052FB20(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_AvoidIncomingCar
{
public:
    virtual void vfunc_00();
    virtual AITask_AvoidIncomingCar* vfunc_01(int a1);
};

AITask_AvoidIncomingCar* AITask_AvoidIncomingCar::vfunc_01(int a1)
{
    sub_0052FB20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

