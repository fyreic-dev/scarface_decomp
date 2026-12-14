// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CubeVan.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CubeVan::vfunc_00 (0x0063B390, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CubeVan::vfunc_00 (0x0063B390, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082EA10[];

class CubeVan
{
public:
    virtual void* vfunc_00();
};

void* CubeVan::vfunc_00()
{
    return DAT_0082EA10;
}

// ============================================================================
// [VERIFIED] CubeVan::vfunc_01 (0x0063B5C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CubeVan::vfunc_01 (0x0063B5C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0063B380(void);
extern "C" void __cdecl sub_0043CE70(int);

class CubeVan
{
public:
    virtual void vfunc_00();
    virtual CubeVan* vfunc_01(int a1);
};

CubeVan* CubeVan::vfunc_01(int a1)
{
    sub_0063B380();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CubeVan::vfunc_67 (0x0063B5E0, 81 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0063B5E0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0063B5E0.cpp --va 0x0063B5E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_67@CubeVan@@|vfunc_67@CubeVan@' --size 81

// unit: same source as xb 0x0021C390 (CubeVan::vfunc_67): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// CubeVan::vfunc_67 (0x0021C390, 82 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field104 {
    void sub_004BF5B0(int);
};

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007B8CBC[];
extern "C" void __stdcall sub_00637CA0(int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class CubeVan {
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
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67(int a1, int a2);
    char m_pad04[0x100];
    Field104 m_Field104; // +0x104
    char m_pad105[0x7];
    bool m_Field10C; // +0x10C
};

void CubeVan::vfunc_67(int a1, int a2) {
    sub_00637CA0(a1, a2);
    if (!m_Field10C) {
        if ((unsigned char)a2) {
            m_Field104.sub_004BF5B0(sub_007027CC(a1, 0, (int)DAT_007B8C70, (int)DAT_007B8CBC, 0));
            m_Field10C = true;
        }
    }
}

// ============================================================================
// [VERIFIED] CubeVan::vfunc_70 (0x0063B640, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CubeVan::vfunc_70 (0x0021C3F0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x0063B640
// what: Runs the base handler for the given object and sets a flag when that object is the one the van keeps a handle to.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_00443A00(...);
struct C_00637d90 { int sub_00637D90(unsigned int); };

extern "C" void __fastcall sub_0063B640(char* value, int unused, int value2)
{
    int value3 = (int)((C_00637d90*)(int)value)->sub_00637D90((unsigned int)value2);
    if (value2 != 0) {
        value3 = (int)sub_00443A00((unsigned int)*(int*)((char*)(int)value + 0x104));
        if (value2 == value3) {
            *(unsigned char*)((char*)(int)value + 0x10d) = 1;
        }
    }
    return;
}

