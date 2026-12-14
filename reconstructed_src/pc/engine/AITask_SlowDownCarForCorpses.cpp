// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_SlowDownCarForCorpses.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 11 of 12 functions matched (91.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_44 (0x00515C50, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_SlowDownCarForCorpses::vfunc_41 (Proto 0x000F5E90), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00515C50
// what: 
// tool: the portal's starter code (no AI)

// AITask_SlowDownCarForCorpses::vfunc_44 (Proto 0x00515C50, 28 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_0050D6C0(void);
extern "C" int __cdecl sub_00530D60(int);

class AITask_SlowDownCarForCorpses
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
    char m_pad04[0x58];
    bool m_Field5C; // +0x5C
};

void AITask_SlowDownCarForCorpses::vfunc_44()
{
    m_Field5C = sub_00530D60(sub_0050D6C0()) == 2;
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_47 (0x00515C70, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_SlowDownCarForCorpses" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00515C70.cpp --va 0x00515C70 --bin pc --size 101 --match 'vfunc_47@AITask_SlowDownCarForCorpses@@|vfunc_47@AITask_SlowDownCarForCorpses@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00515C70
// what: Returns the id 0x4920B0 gives for "gAITW_SlowDownCarForCorpses" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x0010CE40 (AITask_SlowDownCarForCorpses::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_SlowDownCarForCorpses::vfunc_47 (0x0010CE40, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_SlowDownCarForCorpses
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

int AITask_SlowDownCarForCorpses::vfunc_47()
{
    static int id = sub_004920B0("gAITW_SlowDownCarForCorpses", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_45 (0x00515FE0, 73 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_SlowDownCarForCorpses::vfunc_45 (0x0010D160), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00515FE0
// what: Slow-down-for-corpses task: finds the vehicle the character is in and, when there is one, stores it and flags the character; returns whether found.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_00443A00(...);
struct C_0050d6c0 { int sub_0050D6C0(); };
struct C_00531380 { int sub_00531380(); };
extern "C" int __stdcall sub_00531DC0(unsigned int);
struct C_005755d0 { int sub_005755D0(); };

extern "C" bool __fastcall sub_00515FE0(char* value, int unused)
{
    int value2 = *(int*)((char*)(int)value + 0x20);
    bool result = false;
    int ptr = (int)((C_005755d0*)(int)sub_00443A00((unsigned int)value2))->sub_005755D0();
    if (ptr != 0) {
        ptr = (int)((C_00531380*)(int)sub_00531DC0(ptr))->sub_00531380();
        result = ptr != 0;
        *(int*)((char*)(int)value + 0x58) = ptr;
        if (result != 0) {
            ptr = (int)((C_0050d6c0*)(int)value)->sub_0050D6C0();
            *(unsigned char*)((char*)ptr + 0x572) = 1;
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_48 (0x00516030, 167 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably builds a sequence of linked operations using two constant inputs.
// ============================================================================
// bin: pc
// va: 0x00516030
// what: Probably builds a sequence of linked operations using two constant inputs.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00516030.cpp --va 0x00516030 --bin pc --match sub_00516030@Class_00516030
struct Temp {
 int value;
 Temp();
 Temp(const Temp&);
 ~Temp() {}
};
extern "C" Temp __cdecl sub_0052E630(void*,int);
struct Object {
 int sub_0052A180(int);
 int sub_00529590(int,int);
 int sub_00529710(int);
 int sub_0052A120();
 int sub_005296A0(int,int,int);
 int sub_0052A6F0(int,Temp);
 int sub_0052A840(Temp);
};
class Class_00516030 {
 char padding[84];
public:
 void sub_00516030(Object* o);
};
void Class_00516030::sub_00516030(Object* o) {
 int a=o->sub_0052A180(0x41A00000);
 int b=o->sub_0052A180(0);
 b=o->sub_00529710(o->sub_0052A6F0(b,sub_0052E630(this ? (char*)this+84 : 0,0)));
 int c=o->sub_0052A840(sub_0052E630(this ? (char*)this+84 : 0,1));
 int d=o->sub_0052A120();
 int e=o->sub_00529590(c,d);
 e=o->sub_005296A0(e,b,2);
 o->sub_005296A0(e,a,2);
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_00 (0x005162A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_SlowDownCarForCorpses::vfunc_00 (0x005162A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008244A8[];

class AITask_SlowDownCarForCorpses
{
public:
    virtual void* vfunc_00();
};

void* AITask_SlowDownCarForCorpses::vfunc_00()
{
    return DAT_008244A8;
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_42 (0x00536C90, 21 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_SlowDownCarForCorpses::vfunc_42 (0x001295B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_SlowDownCarForCorpses::vfunc_42 (0x00536C90, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_SlowDownCarForCorpses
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
    virtual int vfunc_47();
    void sub_00447FF0(int);
};

void AITask_SlowDownCarForCorpses::vfunc_42()
{
    sub_00447FF0(vfunc_47());
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_38 (0x00536CB0, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_SlowDownCarForCorpses::vfunc_38 (0x001295D0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_SlowDownCarForCorpses::vfunc_38 (0x00536CB0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_SlowDownCarForCorpses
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
    char m_pad04[0x48];
    int m_Field4C; // +0x4C
};

void AITask_SlowDownCarForCorpses::vfunc_38()
{
    m_Field4C = 0;
    vfunc_44();
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_41 (0x00536CC0, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_SlowDownCarForCorpses::vfunc_38 (Proto 0x0010DA70), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00536CC0
// what: 
// tool: the portal's starter code (no AI)

// AITask_SlowDownCarForCorpses::vfunc_41 (Proto 0x00536CC0, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field4C
{
    int sub_00529520();
};

class AITask_SlowDownCarForCorpses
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
    char m_pad04[0x48];
    Field4C* m_Field4C; // +0x4C
    char m_pad50[0x1];
    bool m_Field51; // +0x51
};

void AITask_SlowDownCarForCorpses::vfunc_41()
{
    m_Field51 = m_Field4C->sub_00529520() != 1;
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_37 (0x00536D50, 39 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Starts the AI task that slows the car down near corpses by running its setup steps and marking it active.
// ============================================================================
// bin: pc
// va: 0x00536D50
// what: Starts the AI task that slows the car down near corpses by running its setup steps and marking it active.
// tool: gemini-4 (high effort)
class Obj4C {
public:
    virtual void vt0();
    virtual void vt1();
};

class AITask_SlowDownCarForCorpses {
public:
    char pad_04[0x48];
    Obj4C* m_4c;
    unsigned char m_50;

    void sub_00536CE0();
    void sub_0050EE20();

    virtual void vt0();
    virtual void vt1();
    virtual void vt2();
    virtual void vt3();
    virtual void vt4();
    virtual void vt5();
    virtual void vt6();
    virtual void vt7();
    virtual void vt8();
    virtual void vt9();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void vt48();
    virtual void vt49();

    void sub_00536D50();
};

void AITask_SlowDownCarForCorpses::sub_00536D50() {
    sub_00536CE0();
    m_4c->vt1();
    sub_0050EE20();
    vt49();
    m_50 = 1;
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_39 (0x00536DD0, 51 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00536DD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00536DD0.cpp --va 0x00536DD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_39@AITask_SlowDownCarForCorpses@@|vfunc_39@AITask_SlowDownCarForCorpses@' --size 51

// Same machine code as AITask_SlowDownCarForCorpses::vfunc_39 (0x001296D0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_SlowDownCarForCorpses::vfunc_39 (0x00536DD0, 51 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field4C
{
    void sub_00529510();
};

struct Object
{
    virtual void vfunc_00(int);
};

class AITask_SlowDownCarForCorpses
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
    char m_pad04[0x48];
    Field4C* m_Field4C; // +0x4C
    bool m_Field50; // +0x50
    bool m_Field51; // +0x51
};

void AITask_SlowDownCarForCorpses::vfunc_39()
{
    Field4C* value;

    m_Field4C->sub_00529510();
    value = m_Field4C;
    if (m_Field4C) {
        ((Object*)(int)value)->vfunc_00(1);
    }
    m_Field4C = 0;
    m_Field50 = false;
    vfunc_50();
    m_Field51 = false;
}

// ============================================================================
// [VERIFIED] AITask_SlowDownCarForCorpses::vfunc_40 (0x00536E10, 97 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a virtual result when the selected mode's readiness checks pass, otherwise returns null.
// ============================================================================
// bin: pc
// va: 0x00536E10
// what: Returns a virtual result when the selected mode's readiness checks pass, otherwise returns null.
// tool: gpt-6.1-sol
// how: read

class Sub_4c {
public:
    virtual void d0();
    virtual int vt1();
};

class Ctx_W {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d5();
    virtual void d4();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d32();
    virtual void d31();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual bool v45();
    virtual bool v46();
    virtual void* v47();
    char pad_4[0x48];
    Sub_4c* p_4c;
    bool b_50;
    bool b_51;
    bool sub_00536D80();
    void* sub_00536E10();
};

void* Ctx_W::sub_00536E10()
{
    void* r=0;
    if (b_50) {
        if (!b_51 && v46() && p_4c->vt1()==1) r=v47();
    } else {
        if (v45() && sub_00536D80()) r=v47();
    }
    return r;
}

