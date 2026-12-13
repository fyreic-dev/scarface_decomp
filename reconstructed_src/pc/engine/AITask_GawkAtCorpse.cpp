// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_GawkAtCorpse.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_GawkAtCorpse::vfunc_47 (0x00530AD0, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_GawkAtCorpse" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00530AD0.cpp --va 0x00530AD0 --bin pc --size 101 --match 'vfunc_47@AITask_GawkAtCorpse@@|vfunc_47@AITask_GawkAtCorpse@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00530AD0
// what: Returns the id 0x4920B0 gives for "gAITW_GawkAtCorpse" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00124040 (AITask_GawkAtCorpse::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_GawkAtCorpse::vfunc_47 (0x00124040, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_GawkAtCorpse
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

int AITask_GawkAtCorpse::vfunc_47()
{
    static int id = sub_004920B0("gAITW_GawkAtCorpse", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_GawkAtCorpse::vfunc_49 (0x00530B40, 52 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls a handler with this object's field address and copies a value from a linked object into a field.
// ============================================================================
// bin: pc
// va: 0x00530B40
// what: Calls a handler with this object's field address and copies a value from a linked object into a field.
// how: read
// tool: claude-haiku
// sub_00530B40 (0x00530B40, 52 bytes)

extern "C" void __cdecl sub_00511EC0(int);

class Class_00530B40
{
public:
    void sub_00530B40();
    char m_pad00[0x54];
    int m_Field54; // +0x54
    int m_Field58; // +0x58
    int m_Field5C; // +0x5C
};

void Class_00530B40::sub_00530B40()
{
    int arg;
    if (this) {
        arg = (int)(&m_Field54);
    } else {
        arg = 0;
    }
    sub_00511EC0(arg);
    m_Field5C = *(int*)(m_Field58 + 0x4C);
}

// ============================================================================
// [VERIFIED] AITask_GawkAtCorpse::vfunc_48 (0x00530B80, 79 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Combines a value between 5000 and 15000 with a request derived from a stored field.
// ============================================================================
// bin: pc
// va: 0x00530B80
// what: Combines a value between 5000 and 15000 with a request derived from a stored field.
// how: read
// tool: gpt-6.1-sol
// Same machine code as sub_00121230 (0x00121230), which was matched first;
// its addresses and names were swapped for this function's.
// verify: python portal/verify.py reports/to_submit/xb_00530B80.cpp --va 0x00530B80 --bin xb --match 'sub_00530B80@Class_00530B80'
// origin-what: Looks up the name it is given (0x112A40) and hands it, with a number taken from the object at +0x58, to that object's 0x117A90.
// unit: twin of 0x00011400 (same code shape; examiner WO12 list)
// origin-tool: Claude Fable 5.2 (from the bytes, by its verified twin)

extern "C" float __cdecl sub_005709E0();

class Class_005296A0 {
  public:
    int sub_005298C0(int a1, float a2);
    int sub_00529BE0(int a1);
    void sub_005296A0(int a1, int a2, int a3);
};

extern "C" int __cdecl sub_005104B0(int a1, int a2);

class Class_00530B80 {
  public:
    void sub_00530B80(int a1);
    char m_pad00[0x58];
    int m_Field58; // +0x58
};

void Class_00530B80::sub_00530B80(int a1) {
    int value1 = sub_005104B0(0x1388, 0x3A98);
    int value2 = m_Field58 + 4;

    Class_005296A0 *o = (Class_005296A0 *)a1;
    int value3 = o->sub_005298C0(value2, sub_005709E0());
    int value4 = o->sub_00529BE0(value1);
    o->sub_005296A0(value4, value3, 2);
}

// ============================================================================
// [VERIFIED] AITask_GawkAtCorpse::vfunc_50 (0x00530BD0, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_GawkAtCorpse::vfunc_47 (Proto 0x001088E0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00530BD0
// what: Runs a cleanup and sets the next gawk time to a random 20 to 40 seconds from now.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int DAT_0080AC04;
extern "C" int __cdecl sub_005104B0(...);
extern "C" void __cdecl sub_00511EE0(...);

extern "C" int __fastcall sub_00530BD0(char* value, int unused)
{
    int value2;
    if ((int)value != 0) {
        value2 = (int)value + 84;
    } else {
        value2 = 0;
    }
    sub_00511EE0((unsigned int)value2);
    int value3 = *(int*)((char*)DAT_0080AC04 + 0x2c);
    int result = (int)sub_005104B0((unsigned int)20000, (unsigned int)40000) + value3;
    *(int*)((char*)(int)value + 0x60) = result;
    return result;
}

// ============================================================================
// [VERIFIED] AITask_GawkAtCorpse::vfunc_46 (0x00530E90, 13 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_GawkAtCorpse::vfunc_43 (Proto 0x00108B70), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_GawkAtCorpse::vfunc_46 (Proto 0x00530E90, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field58
{
    void sub_00530D10(int);
};

class AITask_GawkAtCorpse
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
    char m_pad04[0x54];
    Field58* m_Field58; // +0x58
    int m_Field5C; // +0x5C
};

void AITask_GawkAtCorpse::vfunc_46()
{
    m_Field58->sub_00530D10(m_Field5C);
}

// ============================================================================
// [VERIFIED] AITask_GawkAtCorpse::vfunc_00 (0x00531AE0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_GawkAtCorpse::vfunc_00 (0x00531AE0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823F28[];

class AITask_GawkAtCorpse
{
public:
    virtual void* vfunc_00();
};

void* AITask_GawkAtCorpse::vfunc_00()
{
    return DAT_00823F28;
}

// ============================================================================
// [VERIFIED] AITask_GawkAtCorpse::vfunc_03 (0x00531AF0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_GawkAtCorpse::vfunc_03 (0x00531AF0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00746620;

class AITask_GawkAtCorpse
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float vfunc_03();
};

float AITask_GawkAtCorpse::vfunc_03()
{
    return DAT_00746620;
}

// ============================================================================
// [VERIFIED] AITask_GawkAtCorpse::vfunc_45 (0x00531E20, 83 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Waits until a deadline before requesting and caching a nonzero result.
// ============================================================================
// bin: pc
// va: 0x00531E20
// what: Waits until a deadline before requesting and caching a nonzero result.
// how: read
// tool: claude-haiku
extern "C" char DAT_0074332C[];
extern "C" int DAT_0080AC04;
extern "C" int __cdecl sub_00531DC0(void);

struct Tmp_00531E20 {
    int b;
    int a;
};

struct Obj_00531E20 {
    int sub_005318F0(int a, int b, int c);
};

struct Ent_00531E20 {
    char pad0[0x10];
    int f10;
    char pad1[0x64 - 0x14];
};

class Class_00531E20 {
public:
    bool sub_00531E20();
    Ent_00531E20* sub_0050D6B0();
    char pad0[0x58];
    int m58;
    char pad1[4];
    int m60;
};

bool Class_00531E20::sub_00531E20()
{
    bool r = false;
    if (*(int*)(DAT_0080AC04 + 0x2c) >= m60) {
        Ent_00531E20* e = sub_0050D6B0();
        Obj_00531E20* o = (Obj_00531E20*)sub_00531DC0();
        int f10 = e->f10;
        Tmp_00531E20 t;
        t.a = (int)e;
        t.b = (int)DAT_0074332C;
        int x = o->sub_005318F0((int)(e + 1), (int)&t, f10);
        m58 = x;
        r = x != 0;
    }
    return r;
}

