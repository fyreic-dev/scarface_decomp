// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_WatchDangerSource.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_46 (0x00534910, 37 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00534910
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00534910.cpp --va 0x00534910 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_46@AITask_WatchDangerSource@@|vfunc_46@AITask_WatchDangerSource@' --size 37

// Same machine code as AITask_WatchDangerSource::vfunc_46 (0x00127760), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WatchDangerSource::vfunc_46 (0x00534910, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field64 {
    int sub_0050C1F0();
    bool sub_0050C2A0();
};

class AITask_WatchDangerSource {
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
    virtual int vfunc_46();
    char m_pad04[0x60];
    Field64 m_Field64; // +0x64
};

int AITask_WatchDangerSource::vfunc_46() {
    if (m_Field64.sub_0050C1F0()) {
        if (!m_Field64.sub_0050C2A0()) {
            return 0;
        }
    }
    return 1;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_47 (0x00534940, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_WatchDangerSource" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00534940.cpp --va 0x00534940 --bin pc --size 101 --match 'vfunc_47@AITask_WatchDangerSource@@|vfunc_47@AITask_WatchDangerSource@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00534940
// what: Returns the id 0x4920B0 gives for "gAITW_WatchDangerSource" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00127790 (AITask_WatchDangerSource::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WatchDangerSource::vfunc_47 (0x00127790, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_WatchDangerSource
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

int AITask_WatchDangerSource::vfunc_47()
{
    static int id = sub_004920B0("gAITW_WatchDangerSource", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_48 (0x005349B0, 77 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_WatchDangerSource::vfunc_48 (0x001277D0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005349B0
// what: Watch-danger-source task: builds the AI actions that make the character watch the danger and adds them to the given list.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_00511610(...);
struct C_005296a0 { int sub_005296A0(unsigned int, unsigned int, unsigned int); };
struct C_00529710 { int sub_00529710(unsigned int); };
struct C_00529be0 { int sub_00529BE0(unsigned int); };
struct C_00529dd0 { int sub_00529DD0(unsigned int, unsigned int); };

extern "C" void __fastcall sub_005349B0(char* value, int unused, int obj)
{
    int value2 = *(int*)((char*)(int)value + 0xe8);
    int value3 = (int)((C_00529be0*)obj)->sub_00529BE0((unsigned int)(int)sub_00511610((unsigned int)value2, (unsigned int)1056964608));
    int value4 = (int)value + 88;
    int value5 = value3;
    int value6 = (int)((C_00529dd0*)obj)->sub_00529DD0((unsigned int)value4, (unsigned int)0);
    int value7 = (int)((C_00529710*)obj)->sub_00529710((unsigned int)value6);
    ((C_005296a0*)obj)->sub_005296A0((unsigned int)value5, (unsigned int)value7, (unsigned int)2);
    return;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_00 (0x00534A00, 23 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_WatchDangerSource::vfunc_00 (Proto 0x0010BE70), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WatchDangerSource::vfunc_00 (Proto 0x00534A00, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080AC04;

class AITask_WatchDangerSource
{
public:
    virtual bool vfunc_00();
    char m_pad04[0x70];
    int m_Field74; // +0x74
};

bool AITask_WatchDangerSource::vfunc_00()
{
    return (*(int*)(DAT_0080AC04 + 44) - m_Field74) >= 750;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_50 (0x00534A20, 39 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00534A20
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00534A20.cpp --va 0x00534A20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_50@AITask_WatchDangerSource@@|vfunc_50@AITask_WatchDangerSource@' --size 39

// Same machine code as AITask_WatchDangerSource::vfunc_50 (0x00127820), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WatchDangerSource::vfunc_50 (0x00534A20, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00534A20 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

extern "C" Unk_00534A20 *DAT_0080AC04;
extern "C" void __cdecl sub_00511EE0(int);

class AITask_WatchDangerSource {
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
    virtual int vfunc_50();
    char m_pad04[0x50];
    int m_Field54; // +0x54
    char m_pad58[0x74];
    int m_FieldCC; // +0xCC
};

int AITask_WatchDangerSource::vfunc_50() {
    Unk_00534A20 *ptr;

    sub_00511EE0(this ? (int)&m_Field54 : 0);
    ptr = DAT_0080AC04;
    m_FieldCC = ptr->unk2C;
    return (int)ptr;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_45 (0x00534FD0, 118 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: AITask_WatchDangerSource: once the timer at +0x5C passes 3000 ms and the source is usable and 0x0050F040 says no, reads the delay from the source's text (5000 w
// ============================================================================
// bin: pc
// va: 0x00534FD0
// what: AITask_WatchDangerSource: once the timer at +0x5C passes 3000 ms and the source is usable and 0x0050F040 says no, reads the delay from the source's text (5000 when empty) into +0xE8 and returns true.
// tool: Claude Opus 5.5 (compiler study cs3: the kept bool)

#define _DLL
#include <stdlib.h>

struct Class_00534FD0_Info
{
    char m_Pad00[0x24];
    char m_Text[0x20];
};

struct Class_00534FD0_Source
{
    int sub_0050C1F0();
    bool sub_0050C2A0();
    Class_00534FD0_Info* sub_0051EBA0();
};

struct Class_00534FD0_Timer
{
    bool sub_005292E0(int ms);
};

class AITask_WatchDangerSource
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
    virtual bool vfunc_45();
    bool sub_0050F040();
    char m_Pad04[0x58];
    Class_00534FD0_Timer m_Field5C;
    char m_Pad5D[7];
    Class_00534FD0_Source m_Field64;
    char m_Pad65[0xE8 - 0x65];
    int m_FieldE8;
};

bool AITask_WatchDangerSource::vfunc_45()
{
    bool result = m_Field5C.sub_005292E0(3000)
        && (!m_Field64.sub_0050C1F0() || m_Field64.sub_0050C2A0())
        && !sub_0050F040();
    if (result) {
        const char* text = m_Field64.sub_0051EBA0()->m_Text;
        if (*text)
            m_FieldE8 = atoi(text);
        else
            m_FieldE8 = 5000;
    }
    return result;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_49 (0x00535110, 129 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00535110
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00535110.cpp --va 0x00535110 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_49@AITask_WatchDangerSource@@|vfunc_49@AITask_WatchDangerSource@' --size 129

// Same machine code as AITask_WatchDangerSource::vfunc_49 (0x00127DC0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Watch-danger-source task: starts the task, records the danger source, the current time and details of the danger.
// origin-how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct Unk_00535110_4 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2c */
};

struct Unk_00535110_3 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
    int unk0C; /* off 0xc */
    int unk10; /* off 0x10 */
};

struct C_0050C1F0 {
    int sub_0050C1F0();
};
struct C_0050c430 {
    int sub_0050C430(unsigned int);
};

struct Unk_00535110 {
    char pad_00[0x54]; /* off 0x0 */
    char unk54[0x10];  /* off 0x54 */
    int unk64;         /* off 0x64 */
    char pad_68[0x60]; /* off 0x68 */
    int unkC8;         /* off 0xc8 */
    char pad_CC[4];    /* off 0xcc */
    int unkD0;         /* off 0xd0 */
    int unkD4;         /* off 0xd4 */
    int unkD8;         /* off 0xd8 */
    int unkDC;         /* off 0xdc */
    int unkE0;         /* off 0xe0 */
    int unkE4;         /* off 0xe4 */
    char pad_E8[4];    /* off 0xe8 */
    int unkEC;         /* off 0xec */
};

extern "C" Unk_00535110_4 *DAT_0080AC04;
extern "C" void __cdecl sub_00511EC0(...);

extern "C" int __fastcall sub_00535110(char *arg0, int unused) {
    Unk_00535110 *self = (Unk_00535110 *)arg0;
    int tmp[5];
    char *ptr = self ? self->unk54 : 0;

    sub_00511EC0(ptr);
    C_0050C1F0 *subObj = (C_0050C1F0 *)&self->unk64;
    self->unkEC = subObj->sub_0050C1F0();
    self->unkC8 = DAT_0080AC04->unk2C;
    self->unkE4 = 0;

    Unk_00535110_3 *src = (Unk_00535110_3 *)((C_0050c430 *)subObj)->sub_0050C430((unsigned int)tmp);
    self->unkD0 = src->unk00;
    self->unkD4 = src->unk04;
    self->unkD8 = src->unk08;
    self->unkDC = src->unk0C;
    int result = src->unk10;
    self->unkE0 = result;
    return result;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_00 (0x005352F0, 89 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Refreshes related state and forwards one of two queried scalar values, selected by the local mode, with the stored context.
// ============================================================================
// bin: pc
// va: 0x005352F0
// what: Refreshes related state and forwards one of two queried scalar values, selected by the local mode, with the stored context.
// tool: gpt-6.1-sol
// how: read

struct Field58 {
    void sub_00535050();
    int sub_0050D6B0();
};
struct Field78 {
    void sub_00401790(int);
};
extern "C" int __cdecl sub_0052D9A0(int, int, int);
extern "C" float __cdecl sub_005709D0(void);
extern "C" float __cdecl sub_005709E0(void);
class Class_005352F0 {
  public:
    void sub_005352F0(int a1);
    char pad_00[0x78]; /* off 0x0 */
    Field78 unk78;     /* off 0x78 */
    char pad_79[0x13]; /* off 0x79 */
    int unk8C;         /* off 0x8C */
};
void Class_005352F0::sub_005352F0(int a1) {
    int local[3];
    Field78 *obj78 = &unk78;
    ((Field58 *)((char *)this - 0x58))->sub_00535050();
    obj78->sub_00401790((int)local);
    float value;
    if (unk8C != 2)
        value = sub_005709E0();
    else
        value = sub_005709D0();
    int bits = *(int *)&value;
    sub_0052D9A0(((Field58 *)((char *)this - 0x58))->sub_0050D6B0(), (int)&unk78, bits);
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_02 (0x00535350, 48 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00535350
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00535350.cpp --va 0x00535350 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@AITask_WatchDangerSource@@|vfunc_02@AITask_WatchDangerSource@' --size 48

// Same machine code as AITask_WatchDangerSource::vfunc_02 (0x00127FA0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WatchDangerSource::vfunc_02 (0x00535350, 48 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00535350 {
    int unk00; /* off 0x00 */
    int unk04; /* off 0x04 */
    int unk08; /* off 0x08 */
    int unk0C; /* off 0x0C */
    int unk10; /* off 0x10 */
};

class AITask_WatchDangerSource {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02(int a1);
    char m_pad04[0x78];
    int m_Field7C; // +0x7C
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
};

int AITask_WatchDangerSource::vfunc_02(int arg0) {
    Unk_00535350 *ptr = (Unk_00535350 *)arg0;
    ptr->unk00 = m_Field7C;
    ptr->unk04 = m_Field80;
    ptr->unk08 = m_Field84;
    ptr->unk0C = m_Field88;
    ptr->unk10 = m_Field8C;
    return arg0;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_00 (0x00535650, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WatchDangerSource::vfunc_00 (0x00535650, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082426C[];

class AITask_WatchDangerSource
{
public:
    virtual void* vfunc_00();
};

void* AITask_WatchDangerSource::vfunc_00()
{
    return DAT_0082426C;
}

// ============================================================================
// [VERIFIED] AITask_WatchDangerSource::vfunc_01 (0x005359A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_WatchDangerSource::vfunc_01 (0x005359A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00535920(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_WatchDangerSource
{
public:
    virtual void vfunc_00();
    virtual AITask_WatchDangerSource* vfunc_01(int a1);
};

AITask_WatchDangerSource* AITask_WatchDangerSource::vfunc_01(int a1)
{
    sub_00535920();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

