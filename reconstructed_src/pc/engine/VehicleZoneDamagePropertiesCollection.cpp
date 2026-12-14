// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleZoneDamagePropertiesCollection.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleZoneDamagePropertiesCollection::vfunc_00 (0x0062B6C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneDamagePropertiesCollection::vfunc_00 (0x0062B6C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DB0C[];

class VehicleZoneDamagePropertiesCollection
{
public:
    virtual void* vfunc_00();
};

void* VehicleZoneDamagePropertiesCollection::vfunc_00()
{
    return DAT_0082DB0C;
}

// ============================================================================
// [VERIFIED] VehicleZoneDamagePropertiesCollection::vfunc_01 (0x0062C170, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneDamagePropertiesCollection::vfunc_01 (0x0062C170, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062B6B0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleZoneDamagePropertiesCollection
{
public:
    virtual void vfunc_00();
    virtual VehicleZoneDamagePropertiesCollection* vfunc_01(int a1);
};

VehicleZoneDamagePropertiesCollection* VehicleZoneDamagePropertiesCollection::vfunc_01(int a1)
{
    sub_0062B6B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleZoneDamagePropertiesCollection::vfunc_04 (0x0062C190, 79 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Walks 30 slots and, for each filled slot, sends a computed value from its lookup to the paired object.
// ============================================================================
// bin: pc
// va: 0x0062C190
// what: Walks 30 slots and, for each filled slot, sends a computed value from its lookup to the paired object.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0062C190.cpp --va 0x0062C190 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@VehicleZoneDamagePropertiesCollection@@|vfunc_04@VehicleZoneDamagePropertiesCollection@' --size 79

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007E917C[];
extern "C" void __stdcall sub_004444D0(int);
extern "C" int __cdecl sub_004447B0(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct Unk_0062C190_2 {
    void sub_004BF5B0(int);
};

struct Unk_0062C190 {
    int unk00;            // +0x00
    Unk_0062C190_2 unk04; // +0x04
};

class Class_0062C190 {
  public:
    void sub_0062C190(int arg0);
    char m_pad00[0x20];         // +0x00
    Unk_0062C190 m_Field20[30]; // +0x20
};

void Class_0062C190::sub_0062C190(int arg0) {
    Unk_0062C190 *ptr;
    int count;
    int value;

    sub_004444D0(arg0);
    ptr = m_Field20;
    count = 30;
    do {
        if (ptr->unk00) {
            Unk_0062C190_2 *item = &ptr->unk04;
            value = sub_004447B0(ptr->unk00);
            item->sub_004BF5B0(sub_007027CC(value, 0, (int)DAT_007B8C70, (int)DAT_007E917C, 0));
        }
        ptr++;
        count--;
    } while (count);
}

