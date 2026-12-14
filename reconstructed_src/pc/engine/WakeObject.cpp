// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WakeObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WakeObject::vfunc_00 (0x0063CD40, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WakeObject::vfunc_00 (0x0063CD40, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082EC84[];

class WakeObject
{
public:
    virtual void* vfunc_00();
};

void* WakeObject::vfunc_00()
{
    return DAT_0082EC84;
}

// ============================================================================
// [VERIFIED] WakeObject::vfunc_01 (0x0063CD60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WakeObject::vfunc_01 (0x0063CD60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0063CD50(void);
extern "C" void __cdecl sub_0043CE70(int);

class WakeObject
{
public:
    virtual void vfunc_00();
    virtual WakeObject* vfunc_01(int a1);
};

WakeObject* WakeObject::vfunc_01(int a1)
{
    sub_0063CD50();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WakeObject::vfunc_29 (0x0063CD80, 40 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0063CD80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0063CD80.cpp --va 0x0063CD80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@WakeObject@@|vfunc_29@WakeObject@' --size 40

// Same machine code as WakeObject::vfunc_29 (0x0021D7C0), which was matched first;
// its addresses and names were swapped for this function's.
// WakeObject::vfunc_29 (0x0063CD80, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_00443580(int);
extern "C" int __cdecl sub_00462370(int, int);

class WakeObject {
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
    virtual int vfunc_29(int a1);
    char m_pad04[0xA4];
    int m_FieldA8; // +0xA8
};

int WakeObject::vfunc_29(int a1) {
    int result;

    sub_00443580(a1);
    result = m_FieldA8;
    if (result) {
        result = sub_00462370(result, (int)this + 52);
    }
    return result;
}

// ============================================================================
// [VERIFIED] WakeObject::vfunc_04 (0x0063CDB0, 173 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes a cached named resource from an object looked up by id, releasing the old one first.
// ============================================================================
// bin: pc
// va: 0x0063CDB0
// what: Refreshes a cached named resource from an object looked up by id, releasing the old one first.
// how: read
// tool: claude-haiku
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007DFC6C[];
extern "C" int __cdecl sub_00444540(int, int);
extern "C" void __cdecl sub_00462340(void** slot);
extern "C" void* __cdecl sub_00466B10(int, int, int);
extern "C" int __cdecl sub_0047E700(unsigned short id);

struct PhysicsObject {
    char pad00[0x20];
    unsigned short f20;
    unsigned char f22;
    char* f24;
};

extern "C" PhysicsObject* __cdecl sub_007027CC(int, int, int, int, int);

struct Cls {
    char pad00[0xa5];
    unsigned char fA5;
    char padA6[2];
    void* fA8;
    char padAC[4];
    int fB0;
    void sub_004430D0(int);
    void sub_0063CDB0(int a1);
};

void Cls::sub_0063CDB0(int a1) {
    sub_004430D0(a1);
    if (fB0 == 0) {
        return;
    }
    PhysicsObject* obj = sub_007027CC(sub_00444540(fB0, 0), 0, (int)DAT_007B8C70, (int)DAT_007DFC6C, 0);
    if (!obj || !obj->f22) {
        return;
    }
    char* name = obj->f24;
    unsigned short id = obj->f20;
    int value = sub_0047E700(id);
    if (fA8 && (fA5 & 1)) {
        sub_00462340(&fA8);
        fA8 = 0;
    }
    if (name && *name && value && !fA8) {
        void* r = sub_00466B10((int)name, value, 0);
        fA5 |= 2;
        fA8 = r;
    }
}

