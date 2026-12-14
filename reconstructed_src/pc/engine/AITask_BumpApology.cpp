// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_BumpApology.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_BumpApology::vfunc_47 (0x00536040, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_BumpApology" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00536040.cpp --va 0x00536040 --bin pc --size 101 --match 'vfunc_47@AITask_BumpApology@@|vfunc_47@AITask_BumpApology@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00536040
// what: Returns the id 0x4920B0 gives for "gAITW_BumpApology" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x00128AE0 (AITask_BumpApology::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_BumpApology::vfunc_47 (0x00128AE0, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_BumpApology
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

int AITask_BumpApology::vfunc_47()
{
    static int id = sub_004920B0("gAITW_BumpApology", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_BumpApology::vfunc_53 (0x005360B0, 12 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_BumpApology::vfunc_50 (Proto 0x0010CF20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_BumpApology::vfunc_53 (Proto 0x005360B0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00576E10();
};

extern "C" int __cdecl sub_0050D6B0(void);

class AITask_BumpApology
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
};

void AITask_BumpApology::vfunc_53()
{
    ((Object*)sub_0050D6B0())->sub_00576E10();
}

// ============================================================================
// [VERIFIED] AITask_BumpApology::vfunc_58 (0x00536250, 62 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Checks whether the object's identifier matches the global identifier and a nested query returns at least two.
// ============================================================================
// bin: pc
// va: 0x00536250
// what: Checks whether the object's identifier matches the global identifier and a nested query returns at least two.
// tool: x86-msvc71-q27-auto-r002
// how: read

extern "C" int DAT_00825A78;

struct Obj_00536250
{
    int sub_0050C1F0();
};

struct Sub_00536250
{
    int sub_00517A10();
};

struct Self_00536250
{
    char* sub_0050D6C0();
};

struct Unk_00536250
{
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

extern "C" bool __fastcall sub_00536250(void* self, int unused, Obj_00536250* a1)
{
    Unk_00536250* obj = (Unk_00536250*)DAT_00825A78;
    int value = obj->unk10;
    if (a1->sub_0050C1F0() == value) {
        char* s = ((Self_00536250*)self)->sub_0050D6C0();
        if (((Sub_00536250*)(s + 0x51c))->sub_00517A10() >= 2) {
            return true;
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] AITask_BumpApology::vfunc_00 (0x00536B00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_BumpApology::vfunc_00 (0x00536B00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823ED0[];

class AITask_BumpApology
{
public:
    virtual void* vfunc_00();
};

void* AITask_BumpApology::vfunc_00()
{
    return DAT_00823ED0;
}

// ============================================================================
// [VERIFIED] AITask_BumpApology::vfunc_01 (0x00536C20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_BumpApology::vfunc_01 (0x00536C20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00536C40(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_BumpApology
{
public:
    virtual void vfunc_00();
    virtual AITask_BumpApology* vfunc_01(int a1);
};

AITask_BumpApology* AITask_BumpApology::vfunc_01(int a1)
{
    sub_00536C40();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

