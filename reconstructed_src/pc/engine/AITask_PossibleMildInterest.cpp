// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_PossibleMildInterest.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_PossibleMildInterest::vfunc_47 (0x00534C70, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_PossibleMildInterest" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00534C70.cpp --va 0x00534C70 --bin pc --size 101 --match 'vfunc_47@AITask_PossibleMildInterest@@|vfunc_47@AITask_PossibleMildInterest@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00534C70
// what: Returns the id 0x4920B0 gives for "gAITW_PossibleMildInterest" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00127A40 (AITask_PossibleMildInterest::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PossibleMildInterest::vfunc_47 (0x00127A40, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_PossibleMildInterest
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

int AITask_PossibleMildInterest::vfunc_47()
{
    static int id = sub_004920B0("gAITW_PossibleMildInterest", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_PossibleMildInterest::vfunc_48 (0x00534CE0, 156 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up a cached setting with a default of 0.5, then passes the processed result and controller values to the context.
// ============================================================================
// bin: pc
// va: 0x00534CE0
// what: Passes a controller value, a float and a newly allocated object derived from a configured value to the context.
// tool: floor-recovery
// how: read

extern "C" char DAT_00743F3C[];
extern "C" int __cdecl sub_004920B0(const char*,int) throw(...);
extern "C" int __cdecl sub_00511610(int,float);
extern "C" float __cdecl sub_005709D0();
class Context{public:int sub_00529BE0(int);void sub_00529F10(int,float,int);};
class Value{public:int sub_0050C210();};
class Class_00534CE0{public:char pad[0x5c];Value val;void sub_00534CE0(Context*);};
void Class_00534CE0::sub_00534CE0(Context* c){
static int id=sub_004920B0(DAT_00743F3C,0);
c->sub_00529F10(val.sub_0050C210(),sub_005709D0(),c->sub_00529BE0(sub_00511610(id,0.5f)));
}

// ============================================================================
// [VERIFIED] AITask_PossibleMildInterest::vfunc_45 (0x00535490, 225 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks a condition and resets a stored position before marking the operation complete.
// ============================================================================
// bin: pc
// va: 0x00535490
// what: Checks a condition and resets a stored position before marking the operation complete.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00535490.cpp --va 0x00535490 --bin pc --match 'sub_00535490' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x00127B00 (sub_00127B00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// sub_00535490 (0x00127B00, 224 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field54 {
    bool sub_005292E0(int);
};

struct Field5C {
    int sub_0051EBA0();
};

struct FieldC0 {
    void sub_00401490();
    int sub_00401240();
};

struct Object {
    int sub_005733B0(int);
    bool sub_005733D0();
};

extern "C" float DAT_0072FA30;
extern "C" float __cdecl sub_004C0880(int);
extern "C" float __cdecl sub_004C10F0(void);
extern "C" int __cdecl sub_00534D80(void);
extern "C" float __cdecl sub_00534DF0(void);

class Class_00535490 {
  public:
    int sub_0050D6B0();
    char m_pad00[0x54]; /* off 0x0 */
    bool sub_00535490();
    char m_Field54;     // +0x54
    char m_pad55[0x7];  /* off 0x55 */
    char m_Field5C;     // +0x5C
    char m_pad5D[0x4F]; /* off 0x5D */
    int m_FieldAC;      // +0xAC
    char m_padB0[0x10]; /* off 0xB0 */
    char m_FieldC0;     // +0xC0
};

bool Class_00535490::sub_00535490() {
    int value, value2, value3, value4;
    bool result;
    float f, f2, f3;

    result = false;
    if (((Field54 *)&m_Field54)->sub_005292E0(3000)) {
        bool blocked = false;
        if (((Object *)sub_0050D6B0())->sub_005733D0()) {
            if (((Object *)sub_0050D6B0())->sub_005733B0(65535) == 2)
                blocked = true;
        }
        if (!blocked) {
            value = ((Field5C *)&m_Field5C)->sub_0051EBA0();
            value2 = value + 36;
            f2 = sub_00534DF0();
            if (*(unsigned char *)value2) {
                f2 = sub_004C0880(value2) * DAT_0072FA30;
            }
            f3 = sub_004C10F0();
            value3 = sub_00534D80();
            value4 = value3;
            value = ((FieldC0 *)&m_FieldC0)->sub_00401240();
            if (value >= value3) {
                value = value3;
            }
            if (((float)value / (float)value4) * f2 >= f3) {
                result = true;
            } else {
                result = false;
            }
            ((FieldC0 *)&m_FieldC0)->sub_00401490();
            m_FieldAC = 1;
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] AITask_PossibleMildInterest::vfunc_00 (0x005357B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PossibleMildInterest::vfunc_00 (0x005357B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824710[];

class AITask_PossibleMildInterest
{
public:
    virtual void* vfunc_00();
};

void* AITask_PossibleMildInterest::vfunc_00()
{
    return DAT_00824710;
}

// ============================================================================
// [VERIFIED] AITask_PossibleMildInterest::vfunc_01 (0x005359C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_PossibleMildInterest::vfunc_01 (0x005359C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005359E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_PossibleMildInterest
{
public:
    virtual void vfunc_00();
    virtual AITask_PossibleMildInterest* vfunc_01(int a1);
};

AITask_PossibleMildInterest* AITask_PossibleMildInterest::vfunc_01(int a1)
{
    sub_005359E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

