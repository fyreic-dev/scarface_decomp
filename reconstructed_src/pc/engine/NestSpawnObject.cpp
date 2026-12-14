// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NestSpawnObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NestSpawnObject::vfunc_00 (0x005FC730, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// NestSpawnObject::vfunc_00 (0x005FC730, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BC58[];

class NestSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* NestSpawnObject::vfunc_00()
{
    return DAT_0082BC58;
}

// ============================================================================
// [VERIFIED] NestSpawnObject::vfunc_04 (0x005FC7A0, 31 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as NestSpawnObject::vfunc_05 (Proto 0x001AA030), which was matched first;
// its addresses and names were swapped for this function's.
// NestSpawnObject::vfunc_04 (Proto 0x005FC7A0, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004E93A0(int);
};

extern "C" int DAT_00822AF8;

class NestSpawnObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_004422E0(int);
};

void NestSpawnObject::vfunc_04(int a1)
{
    ((Object*)DAT_00822AF8)->sub_004E93A0((int)this);
    sub_004422E0(a1);
}

// ============================================================================
// [VERIFIED] NestSpawnObject::vfunc_35 (0x005FC7E0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FC7E0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FC7E0.cpp --va 0x005FC7E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_35@NestSpawnObject@@|vfunc_35@NestSpawnObject@' --size 45

// unit: same source as xb 0x001E3480 (NestSpawnObject::vfunc_35): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Unk_005FC7E0 {
    bool sub_004E8870();
};

extern "C" Unk_005FC7E0 *DAT_00822AF8;
extern "C" bool __cdecl sub_0063F460(void);

class NestSpawnObject {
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
    virtual int vfunc_35();
    char m_pad04[0x44];
    bool m_Field48; // +0x48
    bool m_Field49; // +0x49
};

int NestSpawnObject::vfunc_35() {
    if (m_Field48 && m_Field49 && DAT_00822AF8->sub_004E8870() && sub_0063F460()) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] NestSpawnObject::vfunc_01 (0x005FC820, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NestSpawnObject::vfunc_01 (0x005FC820, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005FC740(void);
extern "C" void __cdecl sub_0043CE70(int);

class NestSpawnObject
{
public:
    virtual void vfunc_00();
    virtual NestSpawnObject* vfunc_01(int a1);
};

NestSpawnObject* NestSpawnObject::vfunc_01(int a1)
{
    sub_005FC740();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

