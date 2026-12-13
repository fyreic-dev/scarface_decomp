// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/MissionCompleteHUD.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 7 functions matched (71.43%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_00 (0x005C9090, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// MissionCompleteHUD::vfunc_00 (0x005C9090, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008293A4[];

class MissionCompleteHUD
{
public:
    virtual void* vfunc_00();
};

void* MissionCompleteHUD::vfunc_00()
{
    return DAT_008293A4;
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_41 (0x005C90A0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// MissionCompleteHUD::vfunc_41 (0x005C90A0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0072F9B4;

class MissionCompleteHUD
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
    virtual float vfunc_41();
};

float MissionCompleteHUD::vfunc_41()
{
    return DAT_0072F9B4;
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_45 (0x005C90D0, 281 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C90D0
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005C90D0 (PC 0x005C90D0, 281 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00(int);
    void sub_004366C0(int, int);
    void sub_004F0D90(int);
    void sub_004F1C40(int);
    void sub_0055C110();
    void sub_0055F490(int, int, int);
};

extern "C" char DAT_007396A8[];
extern "C" char DAT_0074D9D4[];
extern "C" char DAT_00754690[];
extern "C" int DAT_0080AC04;
extern "C" int DAT_00822C18;
extern "C" int DAT_008251A8;
extern "C" int DAT_008251AC;
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_0049B6A0(int, int, int, int);
extern "C" int __cdecl sub_0049BE20(int);
extern "C" int __cdecl sub_004F1010(void);
extern "C" bool __stdcall sub_005A44F0(int);

class Class_005C90D0
{
public:
    bool sub_005C90D0(int a1);
    char m_pad00[0x64];
    int m_Field64; // +0x64
    char m_pad68[0x30];
    int m_Field98; // +0x98
    char m_pad9C[0x48];
    int m_FieldE4; // +0xE4
};

bool Class_005C90D0::sub_005C90D0(int a1)
{
    int r_ebx, r_edi, r_esi, t4, t7, t11, t15;

    if (sub_005A44F0(a1)) {
        return true;
    }
    if (DAT_008251AC) {
        ((Object*)DAT_008251A8)->sub_0055F490(0, 0, 0);
    }
    ((Object*)DAT_0080AC04)->sub_004366C0(0, (int)DAT_00754690);
    r_esi = (int)(&m_Field98);
    r_ebx = 6;
    do {
        t4 = *(int*)r_esi;
        if (*(int*)r_esi) {
            r_edi = *(int*)(t4 + 4);
            if (r_edi) {
                ((Object*)r_edi)->sub_0055C110();
                sub_0043CE70(r_edi);
            }
            t7 = *(int*)r_esi;
            if (*(int*)r_esi) {
                ((Object*)t7)->vfunc_00(1);
            }
            *(int*)r_esi = 0;
        }
        r_esi += 4;
        r_ebx -= 1;
    } while (r_ebx);
    r_esi = (int)(&m_Field64);
    r_edi = 6;
    do {
        t11 = *(int*)r_esi;
        if (*(int*)r_esi) {
            ((Object*)t11)->vfunc_00(1);
        }
        *(int*)r_esi = 0;
        r_esi += 4;
        r_edi -= 1;
    } while (r_edi);
    t15 = m_FieldE4;
    if (m_FieldE4) {
        ((Object*)t15)->vfunc_00(1);
        m_FieldE4 = 0;
    }
    ((Object*)DAT_00822C18)->sub_004F1C40(0);
    sub_0049B6A0(sub_0049BE20((int)DAT_0074D9D4), 500, 0, 0);
    sub_004922D0((int)DAT_007396A8, 0, 0, 0, -1);
    ((Object*)sub_004F1010())->sub_004F0D90(1);
    return false;
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_29 (0x005C9560, 158 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Fills an eight-entry table and a six-slot array from named lookups, notifying each non-null object in the array.
// ============================================================================
// bin: pc
// va: 0x005C9560
// what: Fills an eight-entry table and a six-slot array from named lookups, notifying each non-null object in the array.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_00754764[];
extern "C" char DAT_00754758[];
extern "C" char DAT_00754748[];
extern "C" char DAT_00754738[];
extern "C" char DAT_0074FD60[];
extern "C" int __cdecl sub_004C0D70(char*, int);
extern "C" int __cdecl sub_00438F20(int);

class VObj_005C9560 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(int, int, int);
};

class Class_005C9560 {
public:
    void sub_005C9560();
    void sub_005A3870();
    char m_pad00[0x7c];
    int m_Field7C[6];
    int m_Field94;
    char m_pad98[0x28];
    int m_FieldC0[8];
    int m_FieldE0;
};

void Class_005C9560::sub_005C9560() {
    sub_005A3870();
    int i = 0;
    int* p = m_FieldC0;
    do {
        int r = sub_004C0D70(DAT_00754764, i + 1);
        *p = sub_00438F20(r);
        p++;
        i++;
    } while (i < 8);
    m_FieldE0 = sub_00438F20((int)DAT_00754758);
    m_Field94 = sub_00438F20((int)DAT_00754748);
    i = 0;
    p = m_Field7C;
    do {
        int r = sub_004C0D70(DAT_00754738, i + 1);
        int q = sub_00438F20(r);
        *p = q;
        if (q) {
            ((VObj_005C9560*)q)->v39((int)DAT_0074FD60, 0, 1);
        }
        p++;
        i++;
    } while (i < 6);
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_01 (0x005CA840, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MissionCompleteHUD::vfunc_01 (0x005CA840, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C9410(void);
extern "C" void __cdecl sub_0043CE70(int);

class MissionCompleteHUD
{
public:
    virtual void vfunc_00();
    virtual MissionCompleteHUD* vfunc_01(int a1);
};

MissionCompleteHUD* MissionCompleteHUD::vfunc_01(int a1)
{
    sub_005C9410();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

