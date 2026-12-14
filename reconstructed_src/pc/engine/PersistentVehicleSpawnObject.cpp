// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PersistentVehicleSpawnObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PersistentVehicleSpawnObject::vfunc_00 (0x005FC970, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PersistentVehicleSpawnObject::vfunc_00 (0x005FC970, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BE94[];

class PersistentVehicleSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* PersistentVehicleSpawnObject::vfunc_00()
{
    return DAT_0082BE94;
}

// ============================================================================
// [VERIFIED] PersistentVehicleSpawnObject::vfunc_57 (0x005FC990, 63 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FC990
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FC990.cpp --va 0x005FC990 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_57@PersistentVehicleSpawnObject@@|vfunc_57@PersistentVehicleSpawnObject@' --size 63

// unit: same source as xb 0x001E3620 (PersistentVehicleSpawnObject::vfunc_57): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// PersistentVehicleSpawnObject::vfunc_57 (0x001E3620, 64 bytes)

struct Field208 {
    void sub_004DF730(int);
};

struct Object {
    int sub_00636740();
};

class PersistentVehicleSpawnObject {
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
    virtual bool vfunc_43();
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
    virtual void vfunc_57(int a1);
    char m_pad04[0x204];
    Field208 m_Field208; // +0x208
    char m_pad209[0x7B];
    bool m_Field284; // +0x284
};

void PersistentVehicleSpawnObject::vfunc_57(int arg0) {
    int value;

    if (arg0) {
        value = ((Object *)arg0)->sub_00636740();
        if (value && vfunc_43() && m_Field284) {
            m_Field208.sub_004DF730(value);
        }
    }
}

// ============================================================================
// [VERIFIED] PersistentVehicleSpawnObject::vfunc_53 (0x005FC9D0, 74 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FC9D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FC9D0.cpp --va 0x005FC9D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_53@PersistentVehicleSpawnObject@@|vfunc_53@PersistentVehicleSpawnObject@' --size 74

// Same machine code as PersistentVehicleSpawnObject::vfunc_53 (0x001E3660), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// PersistentVehicleSpawnObject::vfunc_53 (0x005FC9D0, 74 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field208 {
    void sub_004DD9D0(int);
};

struct Object {
    int sub_00636740();
};

class PersistentVehicleSpawnObject {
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
    virtual bool vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53(int a1, int a2);
    char m_pad04[0x204];
    Field208 m_Field208; // +0x208
    char m_pad209[0x7B];
    bool m_Field284; // +0x284
};

void PersistentVehicleSpawnObject::vfunc_53(int a1, int a2) {
    int value;

    if (!a2 || a2 >= 5 || !a1) {
        return;
    }
    value = ((Object *)a1)->sub_00636740();
    if (value) {
        if (vfunc_43()) {
            m_Field208.sub_004DD9D0(value);
            m_Field284 = true;
        }
    }
}

// ============================================================================
// [VERIFIED] PersistentVehicleSpawnObject::vfunc_01 (0x005FCBB0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PersistentVehicleSpawnObject::vfunc_01 (0x005FCBB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005FC980(void);
extern "C" void __cdecl sub_0043CE70(int);

class PersistentVehicleSpawnObject
{
public:
    virtual void vfunc_00();
    virtual PersistentVehicleSpawnObject* vfunc_01(int a1);
};

PersistentVehicleSpawnObject* PersistentVehicleSpawnObject::vfunc_01(int a1)
{
    sub_005FC980();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

