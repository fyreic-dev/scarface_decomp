// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WheeledVehicleObject.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WheeledVehicleObject::vfunc_00 (0x00632990, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledVehicleObject::vfunc_00 (0x00632990, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082E378[];

class WheeledVehicleObject
{
public:
    virtual void* vfunc_00();
};

void* WheeledVehicleObject::vfunc_00()
{
    return DAT_0082E378;
}

// ============================================================================
// [VERIFIED] WheeledVehicleObject::vfunc_01 (0x006331F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledVehicleObject::vfunc_01 (0x006331F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006329A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class WheeledVehicleObject
{
public:
    virtual void vfunc_00();
    virtual WheeledVehicleObject* vfunc_01(int a1);
};

WheeledVehicleObject* WheeledVehicleObject::vfunc_01(int a1)
{
    sub_006329A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WheeledVehicleObject::vfunc_65 (0x00633210, 179 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: WheeledVehicleObject virtual 65: stops and releases its AI task, deletes its game group and the object at +0xCC, unregisters itself from a global list entry and
// ============================================================================
// bin: pc
// va: 0x00633210
// what: WheeledVehicleObject virtual 65: stops and releases its AI task, deletes its game group and the object at +0xCC, unregisters itself from a global list entry and runs 0x6378B0.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_00633210.cpp --va 0x00633210 --bin pc --match '?vfunc_65@WheeledVehicleObject'

class ScriptObject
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
    virtual void vfunc_29(int);
    virtual void vfunc_30();
    virtual void vfunc_31();
    void Delete();
};

class VehicleAITask : public ScriptObject
{
};

class GameGroup : public ScriptObject
{
};

struct Registry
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
    virtual void vfunc_30(void*);
};

struct Table
{
    Registry* sub_004BF5D0(int);
    int m_Field00;
    int m_Field04;
};

extern "C" Table DAT_0082E2D0;
extern "C" ScriptObject* __cdecl sub_00443A30(int handle, int a2);

template <class T>
inline T* FindAs(int handle)
{
    ScriptObject* found = sub_00443A30(handle, 0);
    return dynamic_cast<T*>(found);
}

class WheeledVehicleObject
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
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    void sub_006378B0();
    char m_pad04[0xC8];
    ScriptObject* m_FieldCC; // +0xCC
    char m_padD0[0x4];
    int m_FieldD4; // +0xD4
    int m_FieldD8; // +0xD8
};

void WheeledVehicleObject::vfunc_65()
{
    VehicleAITask* task = FindAs<VehicleAITask>(m_FieldD8);
    if (task) {
        task->vfunc_31();
        task->vfunc_29(0);
        m_FieldD8 = 0;
    }
    GameGroup* group = FindAs<GameGroup>(m_FieldD4);
    if (group) {
        group->Delete();
    }
    if (m_FieldCC) {
        m_FieldCC->Delete();
        m_FieldCC = 0;
    }
    DAT_0082E2D0.sub_004BF5D0(DAT_0082E2D0.m_Field04)->vfunc_30(this);
    sub_006378B0();
}

// ============================================================================
// [VERIFIED] WheeledVehicleObject::vfunc_74 (0x006332D0, 103 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006332D0
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// sub_006332D0 (PC 0x006332D0, 103 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

class Class_00632A70
{
public:
    Class_00632A70(int, int);
    char m_pad00[0x7C0];
};

class Class_006332D0
{
public:
    void* sub_006332D0();
    char m_pad00[0xAC];
    int m_FieldAC; // +0xAC
};

void* Class_006332D0::sub_006332D0()
{
    return new Class_00632A70((int)this, m_FieldAC);
}

// ============================================================================
// [VERIFIED] WheeledVehicleObject::vfunc_72 (0x00633340, 120 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Rates the wheeled vehicle's physics state as 0, 1 or 2 from a reading, a count against the given limit and a speed check.
// ============================================================================
// bin: pc
// va: 0x00633340
// what: Rates the wheeled vehicle's physics state as 0, 1 or 2 from a reading, a count against the given limit and a speed check.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00633340.cpp --va 0x00633340 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_72@WheeledVehicleObject@@|vfunc_72@WheeledVehicleObject@' --size 120

// origin-what: Rates the wheeled vehicle's physics state as 0, 1 or 2 from a reading, a count against the given limit and a speed check.
// origin-how: twin
// unit: same source as xb 0x00213ED0 (WheeledVehicleObject::vfunc_72): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

extern "C" unsigned char DAT_0072F994[];
extern "C" unsigned char DAT_007E9D8C[];
struct Unk_00633340_3 {
    int sub_004C36D0();
};

struct Unk_00633340_2 {
    char pad_00[0x2A8];        /* off 0x0 */
    Unk_00633340_3 *field_2A8; /* off 0x2A8 */
    char pad_2AC[0x2CC];       /* off 0x2AC */
    int field_578;             /* off 0x578 */
    double sub_004D0AB0();
};

struct Unk_00633340 {
    char pad_00[0x48];       /* off 0x0 */
    Unk_00633340_2 field_48; /* off 0x48 */
    char pad_5C4[0xEC];      /* off 0x5C4 */
    float field_6B0;         /* off 0x6B0 */
};
extern "C" int __cdecl sub_00636650(...);

extern "C" int __stdcall sub_00633340(int arg0) {
    Unk_00633340 *ptr = (Unk_00633340 *)sub_00636650();
    if (ptr != 0) {
        Unk_00633340_2 *ptr2 = &ptr->field_48;
        if (ptr2 != 0) {
            int value = ptr2->field_578;
            double value2 = ptr2->sub_004D0AB0();
            if (*(float *)DAT_0072F994 == (float)value2) {
                return 2;
            }
            if (value >= arg0 || ptr->field_6B0 > *(float *)DAT_007E9D8C) {
                return 1;
            }
            Unk_00633340_3 *ptr3 = ptr2->field_2A8;
            if (ptr3->sub_004C36D0() >= 2) {
                return 1;
            }
        }
    }
    return 0;
}

// ============================================================================
// [VERIFIED] WheeledVehicleObject::vfunc_64 (0x00633970, 173 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes a shared object and registers it and the current instance with managers.
// ============================================================================
// bin: pc
// va: 0x00633970
// what: Initializes a shared object and registers it and the current instance with managers.
// how: read
// tool: claude-haiku
// verify: python portal/verify.py x --match "?sub_00633970@This_00633970@@QAEXXZ"

extern "C" char DAT_00824EA8[];
extern "C" char DAT_0082E2C8[];
extern "C" int DAT_0082E2CC;
extern "C" char DAT_0080EFC0[];
extern "C" char DAT_0082E2D0[];
extern "C" int DAT_0082E2D4;
extern "C" char DAT_0073676C[];
extern "C" char DAT_00748070[];

class X1_00633970 {
public:
    virtual void v0();
    virtual void *v1();
};

class X4_00633970 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29(void *p);
    void sub_00559130(void *p);
    void sub_004453D0(const char *a, int b, const char *c);
};

class Y_004BF5D0 {
public:
    X4_00633970 *sub_004BF5D0(int p);
};

class This_00633970 {
public:
    void sub_00633970();
    void sub_00637880();
    void sub_00638260(void *p);
    char pad00[0x10];
    void *m10;
    char pad14[0xd4 - 0x14];
    void *m_d4;
};

void This_00633970::sub_00633970()
{
    sub_00637880();
    X1_00633970 *a = (X1_00633970 *)DAT_00824EA8;
    X4_00633970 *edi = (X4_00633970 *)a->v1();
    edi->v7();
    sub_00638260(edi);
    edi->sub_00559130(this);
    Y_004BF5D0 *b = (Y_004BF5D0 *)DAT_0082E2C8;
    b->sub_004BF5D0(DAT_0082E2CC)->v29(edi);
    X1_00633970 *c = (X1_00633970 *)DAT_0080EFC0;
    edi = (X4_00633970 *)c->v1();
    edi->sub_004453D0(DAT_0073676C, 0, DAT_00748070);
    edi->v7();
    m_d4 = *(void **)((char *)edi + 0x10);
    Y_004BF5D0 *d = (Y_004BF5D0 *)DAT_0082E2C8;
    d->sub_004BF5D0(DAT_0082E2CC)->v29(edi);
    Y_004BF5D0 *e = (Y_004BF5D0 *)DAT_0082E2D0;
    e->sub_004BF5D0(DAT_0082E2D4)->v29(this);
}

