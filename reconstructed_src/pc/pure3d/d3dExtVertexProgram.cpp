// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtVertexProgram.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 8 functions matched (87.50%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtVertexProgram::vfunc_03 (0x0064DCD0, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls virtual method 134 of the object the member at +0x4 points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0064DCD0.cpp --va 0x0064DCD0 --bin pc --match sub_0064DCD0
// bin: pc
// va: 0x0064DCD0
// what: Calls virtual method 134 of the object the member at +0x4 points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0064DCD0_Target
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
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
    virtual void vfunc_133();
    virtual void vfunc_134();
};

class Class_0064DCD0
{
public:
    char m_Pad00[0x4];
    Class_0064DCD0_Target* m_Field04;
    void sub_0064DCD0();
};

void Class_0064DCD0::sub_0064DCD0()
{
    m_Field04->vfunc_134();
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtVertexProgram::vfunc_04 (0x0064DD30, 38 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls a virtual update routine on an object, with a busy flag held true around the call when requested.
// ============================================================================
// bin: pc
// va: 0x0064DD30
// what: Calls a virtual update routine on an object, with a busy flag held true around the call when requested.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00260060 (Proto 0x00260060), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0064DD30 (Proto 0x0064DD30, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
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
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
};

void __stdcall sub_0064DD30(int a1, bool a2)
{
    if (a2) {
        *(bool*)(a1 + 125) = true;
    }
    ((Object*)a1)->vfunc_23();
    if (a2) {
        *(bool*)(a1 + 125) = false;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtVertexProgram::vfunc_05 (0x0064DD60, 14 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtVertexProgram::vfunc_05 (Proto 0x00237220), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtVertexProgram::vfunc_05 (Proto 0x0064DD60, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dExtVertexProgram
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05(int a1, int a2);
};

int d3dExtVertexProgram::vfunc_05(int a1, int a2)
{
    *(int*)(a1 + 60) = a2;
    return a2;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtVertexProgram::vfunc_06 (0x0064DD70, 22 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably sets a value on a nested linked object and returns this object's link pointer.
// ============================================================================
// bin: pc
// va: 0x0064DD70
// what: Probably sets a value on a nested linked object and returns this object's link pointer.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0064DD70.cpp --va 0x0064DD70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@d3dExtVertexProgram@pure3d@@|vfunc_06@d3dExtVertexProgram@pure3d@' --size 22

// Same machine code as sub_0023D210 (0x0023D210), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0064DD70 (0x0064DD70, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0064DD70_2 {
    char pad_00[0x154]; /* off 0x0 */
    int unk154;         /* off 0x154 */
};

struct Unk_0064DD70 {
    char pad_00[0x2D0]; /* off 0x0 */
    void *unk2D0;       /* off 0x2D0 */
};

class Class_0064DD70 {
  public:
    int sub_0064DD70(int a1);
    char m_pad00[0x4];
    int m_Field04; // +0x04
};

int Class_0064DD70::sub_0064DD70(int a1) {
    int value;

    value = m_Field04;
    ((Unk_0064DD70_2 *)((Unk_0064DD70 *)m_Field04)->unk2D0)->unk154 = a1;
    return value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtVertexProgram::vfunc_07 (0x0064DD90, 39 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably forwards three arguments to a virtual method on a nested graphics object and returns its result.
// ============================================================================
// bin: pc
// va: 0x0064DD90
// what: Probably forwards three arguments to a virtual method on a nested graphics object and returns its result.
// tool: gemini-4 (high effort)
typedef int (__stdcall* FN4)(void*, int, int, int);

namespace pure3d {
class d3dExtVertexProgram {
public:
    char* m_Field04;
    virtual int vfunc_07(int a, int b, int c);
};
}

int pure3d::d3dExtVertexProgram::vfunc_07(int a, int b, int c) {
    char* obj1 = *(char**)(m_Field04 + 0x21c);
    void* p = *(void**)(obj1 + 0x10);
    return ((FN4)((void**)*(void***)p)[0x178 / 4])(p, a, b, c);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtVertexProgram::vfunc_08 (0x0064DDC0, 17 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards the given argument to a virtual method on the first object.
// ============================================================================
// bin: pc
// va: 0x0064DDC0
// what: Forwards the given argument to a virtual method on the first object.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00235440 (0x00235440), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0064DDC0 (0x0064DDC0, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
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
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22(int);
};

void __stdcall sub_0064DDC0(int a1, int a2)
{
    ((Object*)a1)->vfunc_22(a2);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtVertexProgram::vfunc_01 (0x0064DDE0, 14 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably hands a nested sub-object's stored pointer to a cleanup or release routine.
// ============================================================================
// bin: pc
// va: 0x0064DDE0
// what: Probably hands a nested sub-object's stored pointer to a cleanup or release routine.
// tool: claude-haiku
extern "C" void __fastcall sub_00657180(void* p);

struct Inner_0064DDE0
{
    char pad_000[0x2d4];
    void* m_2d4;
};

class Class_0064DDE0
{
public:
    void sub_0064DDE0();
    int pad_00;
    Inner_0064DDE0* m_04;
};

void Class_0064DDE0::sub_0064DDE0()
{
    sub_00657180(m_04->m_2d4);
}

