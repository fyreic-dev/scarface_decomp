// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_RunToAssistCorpse.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_RunToAssistCorpse::vfunc_47 (0x00530C10, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_RunToAssistCorpse" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00530C10.cpp --va 0x00530C10 --bin pc --size 101 --match 'vfunc_47@AITask_RunToAssistCorpse@@|vfunc_47@AITask_RunToAssistCorpse@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00530C10
// what: Returns the id 0x4920B0 gives for "gAITW_RunToAssistCorpse" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00124150 (AITask_RunToAssistCorpse::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_RunToAssistCorpse::vfunc_47 (0x00124150, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_RunToAssistCorpse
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

int AITask_RunToAssistCorpse::vfunc_47()
{
    static int id = sub_004920B0("gAITW_RunToAssistCorpse", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_RunToAssistCorpse::vfunc_44 (0x00530EA0, 27 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00530EA0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00530EA0.cpp --va 0x00530EA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@AITask_RunToAssistCorpse@@|vfunc_44@AITask_RunToAssistCorpse@' --size 27

// Same machine code as AITask_RunToAssistCorpse::vfunc_41 (Proto 0x00108B80), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_RunToAssistCorpse::vfunc_44 (Proto 0x00530EA0, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_0050D6C0(void);
extern "C" int __cdecl sub_00530D60(int);

class AITask_RunToAssistCorpse {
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
    virtual bool vfunc_44();
    char m_pad04[0x5C];
    bool m_Field60; // +0x60
};

bool AITask_RunToAssistCorpse::vfunc_44() {
    int value;

    value = sub_00530D60(sub_0050D6C0());
    m_Field60 = value;
    return value;
}

// ============================================================================
// [VERIFIED] AITask_RunToAssistCorpse::vfunc_02 (0x00531410, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00531410
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00531410.cpp --va 0x00531410 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@AITask_RunToAssistCorpse@@|vfunc_02@AITask_RunToAssistCorpse@' --size 42

// Same machine code as AITask_RunToAssistCorpse::vfunc_02 (Proto 0x00108F80), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Copies the task's 20-byte target record into the given object and returns it.
// origin-how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct Unk_00531410_rec {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
    int unk0C; /* off 0xC */
    int unk10; /* off 0x10 */
};

struct Unk_00531410_holder {
    char pad_00[0x4];       /* off 0x0 */
    Unk_00531410_rec unk04; /* off 0x4 */
};

struct Unk_00531410 {
    char pad_00[0x4];           /* off 0x0 */
    Unk_00531410_holder *unk04; /* off 0x4 */
};

struct Unk_00531410_dst {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
    int unk0C; /* off 0xC */
    int unk10; /* off 0x10 */
};

extern "C" int __fastcall sub_00531410(char *value, int unused, int obj) {
    Unk_00531410 *outer = (Unk_00531410 *)value;
    Unk_00531410_rec *src = &outer->unk04->unk04;
    Unk_00531410_dst *dst = (Unk_00531410_dst *)obj;

    dst->unk00 = src->unk00;
    dst->unk04 = src->unk04;
    dst->unk08 = src->unk08;
    dst->unk0C = src->unk0C;
    dst->unk10 = src->unk10;
    return obj;
}

// ============================================================================
// [VERIFIED] AITask_RunToAssistCorpse::vfunc_49 (0x00531440, 103 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00531440
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00531440.cpp --va 0x00531440 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_49@AITask_RunToAssistCorpse@@|vfunc_49@AITask_RunToAssistCorpse@' --size 103

// unit: same source as xb 0x00124600 (AITask_RunToAssistCorpse::vfunc_49): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

// Same machine code as AITask_RunToAssistCorpse::vfunc_46 (Proto 0x00108FB0), which was matched first;
// its addresses and names were swapped for this function's.

struct Unk_00531440 {
    char pad_00[0x54]; /* off 0x0 */
    int unk54;         /* off 0x54 */
    void *unk58;       /* off 0x58 */
    int unk5c;         /* off 0x5c */
};

struct Unk_00531440_2 {
    char pad_00[0x24];   /* off 0x0 */
    int unk24;           /* off 0x24 */
    unsigned char unk28; /* off 0x28 */
    char pad_29[0x7];    /* off 0x29 */
    int unk30;           /* off 0x30 */
    int unk34;           /* off 0x34 */
    char pad_38[0x14];   /* off 0x38 */
    int unk4c;           /* off 0x4c */
};

struct Unk_00531440_3 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

struct Unk_00531440_4 {
    char pad_00[0x28]; /* off 0x0 */
    int unk28;         /* off 0x28 */
};

extern "C" int DAT_0080AC04;
struct C_00104fc0 {
    int sub_0050D6B0();
};
struct C_00104fd0 {
    void sub_0050D6C0();
};
extern "C" void __cdecl sub_00511EC0(...);

extern "C" int __fastcall sub_00531440(char *value, int unused) {
    Unk_00531440 *self = (Unk_00531440 *)value;
    int value2;
    if ((int)value != 0) {
        value2 = (int)&self->unk54;
    } else {
        value2 = 0;
    }
    sub_00511EC0((unsigned int)value2);
    ((C_00104fd0 *)(int)value)->sub_0050D6C0();
    int ptr = (int)((C_00104fc0 *)(int)value)->sub_0050D6B0();
    Unk_00531440_2 *ptr2 = (Unk_00531440_2 *)self->unk58;
    int value3 = ((Unk_00531440_3 *)ptr)->unk10;
    int ptr3 = ptr2->unk30;
    if ((unsigned int)ptr3 < (unsigned int)ptr2->unk34) {
        ptr2->unk30 = ptr3 + 4;
        if (ptr3 != 0) {
            *(int *)ptr3 = value3;
        }
    }
    if (ptr2->unk28 == 0) {
        ptr2->unk28 = 1;
        ptr2->unk24 = ((Unk_00531440_4 *)DAT_0080AC04)->unk28 + 30000;
    }
    int result = (int)self->unk58;
    self->unk5c = ((Unk_00531440_2 *)result)->unk4c;
    return result;
}

// ============================================================================
// [VERIFIED] AITask_RunToAssistCorpse::vfunc_48 (0x005314B0, 355 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds a composite AI action using a stored point, a list-size-dependent choice, a strengthened condition, and a game-time wait.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005314B0.cpp --va 0x005314B0 --bin pc --match sub_005314B0@Self
// bin: pc
// what: Builds a composite AI action using a stored point, a list-size-dependent choice, a strengthened condition, and a game-time wait.
// va: 0x005314B0
// tool: floor-recovery
// how: read

struct Obj{virtual void add();virtual void release();};
struct Handle;struct Class_004F8050;
struct Class_004F8050{Obj*p;Class_004F8050(const Class_004F8050&r):p(0){Obj*q=r.p;if(q){q->add();if(p)p->release();}p=q;}~Class_004F8050(){if(p)p->release();}};
struct Handle{int id;float xyz[3];int callback;void sub_004015D0();Handle(int i):id(i),callback(0){sub_004015D0();}};
extern "C" Class_004F8050 sub_0052E960(Handle*,void*,float);
struct Pair{int a;float b;Pair(const Pair&p):a(p.a),b(p.b){}};
extern "C" Pair sub_005709A0(int,float);
extern "C" float sub_005709E0();
extern "C" char DAT_00743330[];
struct List{int*begin;int*end;unsigned short count;unsigned size(){return end-begin;}};struct Data{int a;char p[40];List list;};
struct Owner{char p[16];int id;};
struct Engine{
int sub_00529840(void*,float,const Pair&);int sub_0052AF50(int,int);
int sub_0052ABA0(const char*,int);int sub_0052A2E0();
int sub_00529F10(void*,float,int);int sub_0052A6F0(int,Class_004F8050);
int sub_005297D0(int,int);int sub_0052A250();int sub_0052AF70(int,int,int);
int sub_005296A0(int,int,int);
};
struct Self{char p[88];Data*d;Owner*sub_0050D6B0();int sub_005314B0(Engine*);};
int Self::sub_005314B0(Engine*e){
void*initial=(char*)d+4;
int first=e->sub_0052AF50(e->sub_00529840(initial,2.0f,sub_005709A0(2,0.8f)),1);
Class_004F8050 r=sub_0052E960(&Handle(sub_0050D6B0()->id),(char*)d+4,2.0f);
int choice;
if(d->list.size()<2)choice=e->sub_0052ABA0(DAT_00743330,0);else choice=e->sub_0052A2E0();
void*point=(char*)d+4;int mid=e->sub_00529F10(point,sub_005709E0(),choice);
int second=e->sub_005297D0(first,e->sub_0052A6F0(mid,r));
int third=e->sub_0052AF70(0,2000,e->sub_0052A250());
return e->sub_005296A0(second,third,2);
}

// ============================================================================
// [VERIFIED] AITask_RunToAssistCorpse::vfunc_50 (0x00531620, 76 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Unregisters the embedded task and removes its actor identifier from a linked list by replacing it with the final entry.
// ============================================================================
// bin: pc
// va: 0x00531620
// what: Unregisters the embedded task and removes its actor identifier from a linked list by replacing it with the final entry.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00531620.cpp --va 0x00531620 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_00531620

// unit: same source as xb 0x001238C0 (sub_001238C0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

extern "C" void __cdecl sub_00511EE0(int);
extern "C" void _ReadWriteBarrier();

struct Unk_00531620_2 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
    int unk30;         /* off 0x30 */
};
struct Unk_00531620_3 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};
struct Unk_00531620_4 {
    int unk00; /* off 0x0 */
};

class Class_00531620 {
  public:
    void sub_00531620();
    int sub_0050D6B0();
    char pad_00[0x54]; /* off 0x0 */
    int unk54;         /* off 0x54 */
    int unk58;         /* off 0x58 */
};

void Class_00531620::sub_00531620() {
    Unk_00531620_4 *cursor;
    Unk_00531620_4 *end;
    int value;
    Unk_00531620_2 *list;
    Unk_00531620_3 *node;

    sub_00511EE0(this ? (int)&unk54 : 0);
    node = (Unk_00531620_3 *)sub_0050D6B0();
    list = (Unk_00531620_2 *)unk58;
    value = node->unk10;
    cursor = (Unk_00531620_4 *)list->unk2C;
    end = (Unk_00531620_4 *)list->unk30;
    if (cursor != end) {
        do {
            if (cursor->unk00 == value)
                break;
            cursor++;
        } while (cursor != end);
    }
    _ReadWriteBarrier();
    list->unk30 += -4;
    _ReadWriteBarrier();
    if ((unsigned int)cursor < (unsigned int)list->unk30) {
        Unk_00531620_4 *last = (Unk_00531620_4 *)list->unk30;
        cursor->unk00 = last->unk00;
    }
}

// ============================================================================
// [VERIFIED] AITask_RunToAssistCorpse::vfunc_00 (0x00531A80, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_RunToAssistCorpse::vfunc_00 (0x00531A80, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823F54[];

class AITask_RunToAssistCorpse
{
public:
    virtual void* vfunc_00();
};

void* AITask_RunToAssistCorpse::vfunc_00()
{
    return DAT_00823F54;
}

// ============================================================================
// [VERIFIED] AITask_RunToAssistCorpse::vfunc_01 (0x00531B00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_RunToAssistCorpse::vfunc_01 (0x00531B00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00531B20(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_RunToAssistCorpse
{
public:
    virtual void vfunc_00();
    virtual AITask_RunToAssistCorpse* vfunc_01(int a1);
};

AITask_RunToAssistCorpse* AITask_RunToAssistCorpse::vfunc_01(int a1)
{
    sub_00531B20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

