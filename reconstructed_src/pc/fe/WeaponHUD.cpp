// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/WeaponHUD.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 8 functions matched (75.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_00 (0x005D5580, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponHUD::vfunc_00 (0x005D5580, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829E20[];

class WeaponHUD
{
public:
    virtual void* vfunc_00();
};

void* WeaponHUD::vfunc_00()
{
    return DAT_00829E20;
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_29 (0x005D5590, 166 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably looks up named resources and stores the results in seven fields and a three-entry array of slots.
// ============================================================================
// bin: pc
// va: 0x005D5590
// what: Probably looks up named resources and stores the results in seven fields and a three-entry array of slots.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" int __cdecl sub_00438F20(int);
extern "C" int __cdecl sub_004C0D70(int, int);
extern "C" char DAT_007562F8[];
extern "C" char DAT_00756308[];
extern "C" char DAT_00756318[];
extern "C" char DAT_00756328[];
extern "C" char DAT_00756338[];
extern "C" char DAT_00756348[];
extern "C" char DAT_00756358[];
extern "C" char DAT_00756360[];

class Class_005D5590
{
public:
    void sub_005D5590();
    void sub_005A3870();
    char m_pad00[0x68];
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
    int m_Field78; // +0x78
    int m_Field7C; // +0x7C
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
};

void Class_005D5590::sub_005D5590()
{
    sub_005A3870();
    m_Field68 = sub_00438F20((int)DAT_00756360);
    m_Field6C = sub_00438F20((int)DAT_00756358);
    m_Field70 = sub_00438F20((int)DAT_00756348);
    m_Field80 = sub_00438F20((int)DAT_00756338);
    m_Field88 = sub_00438F20((int)DAT_00756328);
    m_Field84 = sub_00438F20((int)DAT_00756318);
    m_Field8C = sub_00438F20((int)DAT_00756308);
    int i = 0;
    int* p = &m_Field74;
    do {
        *p = sub_00438F20(sub_004C0D70((int)DAT_007562F8, i + 1));
        i = i + 1;
        p++;
    } while (i < 3);
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_04 (0x005D5640, 54 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as WeaponHUD::vfunc_04 (0x001C2AD0), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponHUD::vfunc_04 (0x005D5640, 54 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field84
{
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
    virtual void vfunc_17(int);
};

struct Field8C
{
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
    virtual void vfunc_17(int);
};

extern "C" void __stdcall sub_005A38A0(int);

class WeaponHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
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
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x23];
    Field84* m_Field84; // +0x84
    char m_pad88[0x4];
    Field8C* m_Field8C; // +0x8C
};

void WeaponHUD::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    vfunc_29();
    m_Field8C->vfunc_17(0);
    m_Field84->vfunc_17(0);
    m_Field60 |= 1;
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_45 (0x005D5680, 188 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Tries to deactivate a HUD element; if that fails, sends an inner field pointer for six message ids and returns false.
// ============================================================================
// bin: pc
// va: 0x005D5680
// what: Tries to deactivate a HUD element; if that fails, sends an inner field pointer for six message ids and returns false.
// how: read
// tool: claude-haiku
struct HUDElement2
{
    bool DeactivateElement(int);
};

struct Obj
{
    void sub_004309D0(int, int);
};

extern "C" void* __cdecl sub_00430570(void);

class Class_005D5680
{
public:
    char m_pad00[0x64];
    bool sub_005D5680(int a1);
};

bool Class_005D5680::sub_005D5680(int a1)
{
    if (((HUDElement2*)this)->DeactivateElement(a1)) {
        return true;
    }
    Obj* o = (Obj*)sub_00430570();
    o->sub_004309D0(0x7c, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0x7d, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0x7e, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0x7f, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0x80, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0xd9, this ? (int)(m_pad00 + 0x64) : 0);
    return false;
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_01 (0x005D5960, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponHUD::vfunc_01 (0x005D5960, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D5560(void);
extern "C" void __cdecl sub_0043CE70(int);

class WeaponHUD
{
public:
    virtual void vfunc_00();
    virtual WeaponHUD* vfunc_01(int a1);
};

WeaponHUD* WeaponHUD::vfunc_01(int a1)
{
    sub_005D5560();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_44 (0x005D5CD0, 300 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D5CD0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005D5CD0 (PC 0x005D5CD0, 300 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00430580(int, int);
    void sub_00430920(int, int, int);
};

extern "C" int __cdecl sub_00430570(void);
extern "C" int __stdcall sub_005A3D20(int);

class Class_005D5CD0
{
public:
    bool sub_005D5CD0(int a1);
};

bool Class_005D5CD0::sub_005D5CD0(int a1)
{
    int r_eax, r_edi, r_esi;
    unsigned char r_ebx;

    r_eax = a1;
    r_edi = (int)this;
    r_eax = sub_005A3D20(a1);
    if ((unsigned char)r_eax) {
        return true;
    }
    r_eax = sub_00430570();
    r_esi = r_eax;
    r_eax = ((Object*)r_esi)->sub_00430580(124, 0);
    r_ebx = 1;
    if (r_eax != *(int*)(r_edi + 152)) {
        *(unsigned char*)(r_edi + 96) |= 1;
        *(int*)(r_edi + 152) = r_eax;
        *(int*)(r_edi + 144) = 0x447A0000;
    }
    r_eax = ((Object*)r_esi)->sub_00430580(125, 0);
    if ((unsigned int)r_eax > (unsigned int)999) {
        r_eax = 999;
    }
    if (r_eax != *(int*)(r_edi + 156)) {
        *(unsigned char*)(r_edi + 96) |= (unsigned char)r_ebx;
        *(int*)(r_edi + 156) = r_eax;
    }
    r_eax = ((Object*)r_esi)->sub_00430580(126, 0);
    if ((unsigned int)r_eax > (unsigned int)999) {
        r_eax = 999;
    }
    if (r_eax != *(int*)(r_edi + 160)) {
        *(unsigned char*)(r_edi + 96) |= (unsigned char)r_ebx;
        *(int*)(r_edi + 160) = r_eax;
    }
    r_eax = ((Object*)r_esi)->sub_00430580(127, 0);
    if (r_eax != *(int*)(r_edi + 164)) {
        *(unsigned char*)(r_edi + 96) |= (unsigned char)r_ebx;
        *(int*)(r_edi + 164) = r_eax;
    }
    r_eax = ((Object*)r_esi)->sub_00430580(128, 0);
    if (r_eax != *(int*)(r_edi + 168)) {
        *(unsigned char*)(r_edi + 96) |= (unsigned char)r_ebx;
        *(int*)(r_edi + 168) = r_eax;
    }
    r_edi += 100;
    ((Object*)r_esi)->sub_00430920(124, r_edi, 0);
    ((Object*)r_esi)->sub_00430920(125, r_edi, 0);
    ((Object*)r_esi)->sub_00430920(126, r_edi, 0);
    ((Object*)r_esi)->sub_00430920(127, r_edi, 0);
    ((Object*)r_esi)->sub_00430920(128, r_edi, 0);
    ((Object*)r_esi)->sub_00430920(217, r_edi, 0);
    return false;
}

