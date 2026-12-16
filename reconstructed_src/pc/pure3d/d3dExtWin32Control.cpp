// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtWin32Control.cpp (42 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 42 of 43 functions matched (97.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_01 (0x0065DDB0, 12 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtTODFactor::vfunc_04 (Proto 0x00232B20), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_01 (Proto 0x0065DDB0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007EC4B4;

namespace pure3d {

class d3dExtWin32Control
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
};

int d3dExtWin32Control::vfunc_01(int a1)
{
    DAT_007EC4B4 = a1;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_08 (0x0065DDC0, 72 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stops the current audio and starts one of two sound routes based on the flag, marking which is active.
// ============================================================================
// bin: pc
// va: 0x0065DDC0
// what: Stops the current audio and starts one of two sound routes based on the flag, marking which is active.
// how: read
// tool: claude-haiku
extern "C" char DAT_00830A34[];
extern "C" char DAT_00830A35[];

class Snd
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(int, int, int, int);
};

class Cls : public Snd
{
public:
    void sub_0065DDC0(int flag);
    char m_pad04[0xC];
    Snd* m_10;
};

void Cls::sub_0065DDC0(int flag)
{
    v10();
    if (flag == 0) {
        m_10->v64(1, 1, 1, 0);
        DAT_00830A34[0] = 1;
    } else {
        m_10->v64(0, 0, 0, 1);
        DAT_00830A35[0] = 1;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_09 (0x0065DE10, 69 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stops the current audio, clears the matching active flag, and on the first route also runs the extra helper.
// ============================================================================
// bin: pc
// va: 0x0065DE10
// what: Stops the current audio, clears the matching active flag, and on the first route also runs the extra helper.
// how: read
// tool: claude-haiku
extern "C" unsigned char DAT_00830A34;
extern "C" unsigned char DAT_00830A35;
extern "C" void __cdecl sub_00652BC0(void);

struct VT_0065DE10
{
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15();
    virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23();
    virtual void vfunc_24(); virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27(); virtual void vfunc_28(); virtual void vfunc_29(); virtual void vfunc_30(); virtual void vfunc_31();
    virtual void vfunc_32(); virtual void vfunc_33(); virtual void vfunc_34(); virtual void vfunc_35(); virtual void vfunc_36(); virtual void vfunc_37(); virtual void vfunc_38(); virtual void vfunc_39();
    virtual void vfunc_40(); virtual void vfunc_41(); virtual void vfunc_42(); virtual void vfunc_43(); virtual void vfunc_44(); virtual void vfunc_45(); virtual void vfunc_46(); virtual void vfunc_47();
    virtual void vfunc_48(); virtual void vfunc_49(); virtual void vfunc_50(); virtual void vfunc_51(); virtual void vfunc_52(); virtual void vfunc_53(); virtual void vfunc_54(); virtual void vfunc_55();
    virtual void vfunc_56(); virtual void vfunc_57(); virtual void vfunc_58(); virtual void vfunc_59(); virtual void vfunc_60(); virtual void vfunc_61(); virtual void vfunc_62(); virtual void vfunc_63();
    virtual void vfunc_64(int a, int b, int c, int d);
};

class Class_0065DE10 : public VT_0065DE10
{
public:
    void sub_0065DE10(int a1);
    char m_pad04[0x0C];
    VT_0065DE10* m_Field10;
};

void Class_0065DE10::sub_0065DE10(int a1)
{
    vfunc_11();
    if (a1 == 0) {
        m_Field10->vfunc_64(1, 1, 1, 1);
        DAT_00830A34 = 0;
        sub_00652BC0();
    } else {
        m_Field10->vfunc_64(1, 1, 1, 1);
        DAT_00830A35 = 0;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_05 (0x0065DE60, 23 B)
// By: lemiur | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_07 (0x002A08A0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x0065DE60
// what: Turns off four global on/off switches of the Xbox render control.
// tool: Claude Opus 5.5 (symcov hint: MemCard_SaveInit())
// pure3d::d3dExtWin32Control::vfunc_05 (0x0065DE60)
// Class shape from reports/classes/xb/pure3d__d3dExtXboxControl.h.
extern "C" bool DAT_00830A25;
extern "C" bool DAT_00830A26;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A29;
namespace pure3d {
class d3dExtWin32Control
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
};
}

namespace pure3d {

// Clears the four switches.
void d3dExtWin32Control::vfunc_05()
{
    DAT_00830A25 = false;
    DAT_00830A27 = false;
    DAT_00830A26 = false;
    DAT_00830A29 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_06 (0x0065DE80, 71 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065DE80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065DE80.cpp --va 0x0065DE80 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@d3dExtWin32Control@pure3d@@|vfunc_06@d3dExtWin32Control@pure3d@' --size 71

// origin-what:
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::d3dExtWin32Control::vfunc_06 (PC 0x0065DE80, 71 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void __stdcall vfunc_57(int, int);
};

extern "C" bool DAT_00830A37;

struct Unk_0065DE80_2 {
    char pad_00[0x218]; /* off 0x0 */
    void *unk218;       /* off 0x218 */
};

struct Unk_0065DE80_3 {
    char pad_00[0x4];     /* off 0x0 */
    void *unk04;          /* off 0x4 */
    char pad_08[0x105];   /* off 0x8 */
    unsigned char unk10d; /* off 0x10d */
    unsigned char unk10e; /* off 0x10e */
};

namespace pure3d {

class d3dExtWin32Control {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06();
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

int d3dExtWin32Control::vfunc_06() {
    int ptr = (int)((Unk_0065DE80_2 *)m_Field10)->unk218;
    if (((Unk_0065DE80_3 *)((Unk_0065DE80_2 *)m_Field10)->unk218)->unk10d != 1) {
        ((Unk_0065DE80_3 *)ptr)->unk10d = true;
        ((Object *)((Unk_0065DE80_3 *)ptr)->unk04)->vfunc_57(22, 1);
    }
    DAT_00830A37 = true;
    int result = (int)((Unk_0065DE80_2 *)m_Field10)->unk218;
    ((Unk_0065DE80_3 *)((Unk_0065DE80_2 *)m_Field10)->unk218)->unk10e = true;
    return result;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_07 (0x0065DED0, 60 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears a global flag, then resets pending flags on a linked object and runs its handler if one was set.
// ============================================================================
// bin: pc
// va: 0x0065DED0
// what: Clears a global flag, then resets pending flags on a linked object and runs its handler if one was set.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065DED0.cpp --va 0x0065DED0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@d3dExtWin32Control@pure3d@@|vfunc_07@d3dExtWin32Control@pure3d@' --size 60

extern "C" bool DAT_00830A37;

class Unk_0065DED0_3 {
  public:
    void sub_0064B880();
};

struct Unk_0065DED0_2 {
    Unk_0065DED0_3 *unk00; /* off 0x00 */
    char pad_04[0x109];    /* off 0x04 */
    bool unk10D;           /* off 0x10D */
    bool unk10E;           /* off 0x10E */
};

struct Unk_0065DED0 {
    char pad_00[0x218];     /* off 0x00 */
    Unk_0065DED0_2 *unk218; /* off 0x218 */
};

class Class_0065DED0 {
  public:
    void sub_0065DED0();
    char pad_00[0x10];   /* off 0x00 */
    Unk_0065DED0 *unk10; /* off 0x10 */
};

void Class_0065DED0::sub_0065DED0() {
    DAT_00830A37 = false;
    Unk_0065DED0_2 *ptr = unk10->unk218;
    if (ptr->unk10D) {
        ptr->unk10D = false;
        Unk_0065DED0_3 *inner = ptr->unk00;
        inner->sub_0064B880();
    }
    unk10->unk218->unk10E = false;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_13 (0x0065DF10, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_10 (Proto 0x00264590), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x0065DF10
// what: 
// tool: the portal's starter code (no AI)

// pure3d::d3dExtWin32Control::vfunc_13 (Proto 0x0065DF10, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_00830A25;
extern "C" bool DAT_00830A29;

namespace pure3d {

class d3dExtWin32Control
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
    virtual bool vfunc_13();
};

bool d3dExtWin32Control::vfunc_13()
{
    DAT_00830A25 = false;
    DAT_00830A29 = false;
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_14 (0x0065DF20, 111 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls several virtual methods on the object at +0x10 and on another object, with fixed arguments including 1.0f.
// ============================================================================
// bin: pc
// va: 0x0065DF20
// what: Calls several virtual methods on the object at +0x10 and on another object, with fixed arguments including 1.0f.
// tool: GPT-6 Astra for fyreic

// pure3d::d3dExtWin32Control::vfunc_14 (PC 0x0065DF20, 111 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Outer;

struct Field10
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
    virtual void vfunc_72(int);
    virtual void vfunc_73();
    virtual void vfunc_74(int);
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78(int);
    virtual void vfunc_79();
    virtual void vfunc_80(int);
    virtual void vfunc_81();
    virtual void vfunc_82(int, int, int);
    char m_pad04[0x218];
    Outer* m_21C;
};

struct Outer
{
    char m_pad00[0x10];
    struct Object* m_Field10;
};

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
    virtual void __stdcall vfunc_43(int, int, int, int, int, int);
};

namespace pure3d {

class d3dExtWin32Control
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
    Field10* GetField10() { return m_Field10; }
    char m_pad04[0xC];
    Field10* m_Field10; // +0x10
};

void d3dExtWin32Control::vfunc_14()
{
    Field10* f = GetField10();
    Object* o = f->m_21C->m_Field10;

    m_Field10->vfunc_72(1);
    m_Field10->vfunc_74(1);
    m_Field10->vfunc_80(-1);
    m_Field10->vfunc_78(-1);
    m_Field10->vfunc_82(0, 0, 1);
    o->vfunc_43(0, 0, 4, -1, 0x3F800000, 4);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_15 (0x0065DF90, 14 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls a virtual method on an inner object with a zero argument.
// ============================================================================
// bin: pc
// va: 0x0065DF90
// what: Calls a virtual method on an inner object with a zero argument.
// tool: claude-haiku
struct Ob
{
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {}
    virtual void v04() {} virtual void v05() {} virtual void v06() {} virtual void v07() {}
    virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {} virtual void v41() {} virtual void v42() {} virtual void v43() {}
    virtual void v44() {} virtual void v45() {} virtual void v46() {} virtual void v47() {}
    virtual void v48() {} virtual void v49() {} virtual void v50() {} virtual void v51() {}
    virtual void v52() {} virtual void v53() {} virtual void v54() {} virtual void v55() {}
    virtual void v56() {} virtual void v57() {} virtual void v58() {} virtual void v59() {}
    virtual void v60() {} virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void v64() {} virtual void v65() {} virtual void v66() {} virtual void v67() {}
    virtual void v68() {} virtual void v69() {} virtual void v70() {} virtual void v71() {}
    virtual void v72(int a) {}
};

struct Outer
{
    char pad[0x10];
    Ob* inner;
};

extern "C" void __fastcall sub_0065DF90(Outer* self)
{
    self->inner->v72(0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_16 (0x0065DFA0, 12 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtTODFactor::vfunc_09 (Proto 0x00232BB0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_16 (Proto 0x0065DFA0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_00830A38;

namespace pure3d {

class d3dExtWin32Control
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
    virtual bool vfunc_16(bool a1);
};

bool d3dExtWin32Control::vfunc_16(bool a1)
{
    DAT_00830A38 = a1;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_18 (0x0065DFB0, 23 B)
// By: lemiur | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_07 (0x002A08A0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x0065DFB0
// what: Turns off four global on/off switches of the Xbox render control.
// tool: Claude Opus 5.5 (symcov hint: MemCard_SaveInit())
// pure3d::d3dExtWin32Control::vfunc_18 (0x0065DFB0)
// Class shape from reports/classes/xb/pure3d__d3dExtXboxControl.h.
extern "C" bool DAT_00830A28;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A25;
extern "C" bool DAT_00830A26;
namespace pure3d {
class d3dExtWin32Control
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
};
}

namespace pure3d {

// Clears the four switches.
void d3dExtWin32Control::vfunc_18()
{
    DAT_00830A28 = false;
    DAT_00830A25 = false;
    DAT_00830A27 = false;
    DAT_00830A26 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_19 (0x0065DFD0, 107 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065DFD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065DFD0.cpp --va 0x0065DFD0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_19@d3dExtWin32Control@pure3d@@|vfunc_19@d3dExtWin32Control@pure3d@' --size 107

// origin-what:
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::d3dExtWin32Control::vfunc_19 (PC 0x0065DFD0, 107 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void __stdcall vfunc_87(int);
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual int __stdcall vfunc_91(int, int);
    virtual void __stdcall vfunc_92(int);
};

extern "C" void __cdecl sub_005E1BB0(int);

namespace pure3d {

class d3dExtWin32Control {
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
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

struct Unk_0065DFD0 {
    char pad_00[0x14];   /* off 0x0 */
    int unk14;           /* off 0x14 */
    void *unk18;         /* off 0x18 */
    char pad_1C[0x4];    /* off 0x1C */
    int unk20;           /* off 0x20 */
    int unk24;           /* off 0x24 */
    unsigned char unk28; /* off 0x28 */
};

struct Unk_0065DFD0_2 {
    char pad_00[0x21C]; /* off 0x0 */
    void *unk21C;       /* off 0x21C */
};

struct Unk_0065DFD0_3 {
    char pad_00[0x10]; /* off 0x0 */
    void *unk10;       /* off 0x10 */
};

void d3dExtWin32Control::vfunc_19() {
    int ptr;
    int ptr2;
    Unk_0065DFD0 *rec;

    vfunc_17();
    ptr = (int)((Unk_0065DFD0_3 *)((Unk_0065DFD0_2 *)m_Field10)->unk21C)->unk10;
    ((Object *)ptr)->vfunc_87(((Unk_0065DFD0 *)m_Field0C)->unk20);
    rec = (Unk_0065DFD0 *)m_Field0C;
    ptr2 = (int)&rec->unk14;
    if (!rec->unk14 && !rec->unk28) {
        sub_005E1BB0(((Object *)(int)((Unk_0065DFD0_3 *)((Unk_0065DFD0_2 *)rec->unk18)->unk21C)->unk10)
                         ->vfunc_91(rec->unk24, ptr2));
    }
    ((Object *)ptr)->vfunc_92(rec->unk14);
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_20 (0x0065E040, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls its own virtual method in slot 18 and returns what that returns.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065E040.cpp --va 0x0065E040 --bin pc --match sub_0065E040
// bin: pc
// va: 0x0065E040
// what: Calls its own virtual method in slot 18 and returns what that returns.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0065E040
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
    void sub_0065E040();
};

void Class_0065E040::sub_0065E040()
{
    vfunc_18();
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_22 (0x0065E050, 42 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears four global flags and calls the device context with (1, 1, 1, 1).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065E050.cpp --va 0x0065E050 --bin pc --match 'vfunc_22@d3dExtWin32Control'
// bin: pc
// va: 0x0065E050
// what: Clears four global flags and calls the device context with (1, 1, 1, 1).
// unit: same class as its Xbox twin xb 0x002A0920; the same text under both PC rows
// how: the verified source of its Xbox twin with the addresses renamed to the PC ones and the member offsets / virtual slots moved to the PC layout
// tool: claude-opus-5-5

// pure3d::d3dExtXboxControl::vfunc_21 (0x002A0920, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field0C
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
    virtual void vfunc_64(int, int, int, int);
};

extern "C" bool DAT_00830A25;
extern "C" bool DAT_00830A26;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A29;

namespace pure3d {

class d3dExtWin32Control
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
    char m_pad04[0xC];
    Field0C* m_Field10; // +0x10
};

void d3dExtWin32Control::vfunc_22()
{
    DAT_00830A25 = false;
    DAT_00830A27 = false;
    DAT_00830A26 = false;
    DAT_00830A29 = false;
    m_Field10->vfunc_64(1, 1, 1, 1);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_26 (0x0065E850, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_25 (0x002A0E60), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_26 (0x0065E850, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_007EC4B8;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A29;

namespace pure3d {

class d3dExtWin32Control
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
};

void d3dExtWin32Control::vfunc_26()
{
    DAT_007EC4B8 = false;
    DAT_00830A29 = false;
    DAT_00830A27 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_28 (0x0065E870, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_27 (0x002A0E80), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_28 (0x0065E870, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_007EC4B8;
extern "C" bool DAT_00830A29;

namespace pure3d {

class d3dExtWin32Control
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
    virtual void vfunc_28(int a1);
};

void d3dExtWin32Control::vfunc_28(int a1)
{
    DAT_007EC4B8 = true;
    DAT_00830A29 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_32 (0x0065E890, 66 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065E890
// what: Sets 0x007EC4B8 and clears 0x00830A29; with a zero argument also clears 0x00830A31, otherwise calls
// what: the object at +0x10 through +0x118 with 1. Then calls it through +0x100 with four 1s.
// tool: Claude Fable 5.2

// pure3d::d3dExtWin32Control::vfunc_32 (PC 0x0065E890, 66 bytes)
extern "C" bool DAT_007EC4B8;
extern "C" bool DAT_00830A29;
extern "C" bool DAT_00830A31;

namespace pure3d {

struct Class_0065E890_Context
{
    virtual void pad_00();
    virtual void pad_01();
    virtual void pad_02();
    virtual void pad_03();
    virtual void pad_04();
    virtual void pad_05();
    virtual void pad_06();
    virtual void pad_07();
    virtual void pad_08();
    virtual void pad_09();
    virtual void pad_10();
    virtual void pad_11();
    virtual void pad_12();
    virtual void pad_13();
    virtual void pad_14();
    virtual void pad_15();
    virtual void pad_16();
    virtual void pad_17();
    virtual void pad_18();
    virtual void pad_19();
    virtual void pad_20();
    virtual void pad_21();
    virtual void pad_22();
    virtual void pad_23();
    virtual void pad_24();
    virtual void pad_25();
    virtual void pad_26();
    virtual void pad_27();
    virtual void pad_28();
    virtual void pad_29();
    virtual void pad_30();
    virtual void pad_31();
    virtual void pad_32();
    virtual void pad_33();
    virtual void pad_34();
    virtual void pad_35();
    virtual void pad_36();
    virtual void pad_37();
    virtual void pad_38();
    virtual void pad_39();
    virtual void pad_40();
    virtual void pad_41();
    virtual void pad_42();
    virtual void pad_43();
    virtual void pad_44();
    virtual void pad_45();
    virtual void pad_46();
    virtual void pad_47();
    virtual void pad_48();
    virtual void pad_49();
    virtual void pad_50();
    virtual void pad_51();
    virtual void pad_52();
    virtual void pad_53();
    virtual void pad_54();
    virtual void pad_55();
    virtual void pad_56();
    virtual void pad_57();
    virtual void pad_58();
    virtual void pad_59();
    virtual void pad_60();
    virtual void pad_61();
    virtual void pad_62();
    virtual void pad_63();
    virtual void vfunc_64(int a1, int a2, int a3, int a4);   // +0x100
    virtual void pad_65(); virtual void pad_66(); virtual void pad_67(); virtual void pad_68(); virtual void pad_69();
    virtual void vfunc_70(int a1);                           // +0x118
};

class d3dExtWin32Control
{
public:
    void vfunc_32(int a1);
    char m_pad00[0x10];
    Class_0065E890_Context* m_Context;   // +0x10
};

void d3dExtWin32Control::vfunc_32(int a1)
{
    DAT_007EC4B8 = true;
    DAT_00830A29 = false;
    if (a1 == 0) {
        DAT_00830A31 = false;
        m_Context->vfunc_64(1, 1, 1, 1);
        return;
    }
    m_Context->vfunc_70(1);
    m_Context->vfunc_64(1, 1, 1, 1);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_30 (0x0065E8E0, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_29 (0x002A0F10), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_30 (0x0065E8E0, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_007EC4B8;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A29;

namespace pure3d {

class d3dExtWin32Control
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
};

void d3dExtWin32Control::vfunc_30()
{
    DAT_007EC4B8 = true;
    DAT_00830A29 = false;
    DAT_00830A27 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_39 (0x0065E900, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls its own virtual method in slot 10 and returns what that returns.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065E900.cpp --va 0x0065E900 --bin pc --match sub_0065E900
// bin: pc
// va: 0x0065E900
// what: Calls its own virtual method in slot 10 and returns what that returns.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0065E900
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
    void sub_0065E900();
};

void Class_0065E900::sub_0065E900()
{
    vfunc_10();
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_35 (0x0065E910, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Switches the audio route for the flag, updating the matching active flags.
// ============================================================================
// bin: pc
// va: 0x0065E910
// what: Switches the audio route for the flag, updating the matching active flags.
// how: read
// tool: glm
extern "C" char DAT_00830A32[];
extern "C" char DAT_00830A33[];

class Snd
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(int, int, int, int);
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70(int);
};

class Cls : public Snd
{
public:
    void sub_0065E910(int flag);
    char m_pad04[0xC];
    Snd* m_10;
};

void Cls::sub_0065E910(int flag)
{
    v4();
    if (flag == 0) {
        m_10->v64(1, 1, 1, 0);
        DAT_00830A32[0] = 1;
    } else {
        m_10->v64(0, 0, 0, 1);
        m_10->v70(0);
        DAT_00830A32[0] = 0;
        DAT_00830A33[0] = 1;
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_36 (0x0065E970, 105 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065E970
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065E970.cpp --va 0x0065E970 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_36@d3dExtWin32Control@pure3d@@|vfunc_36@d3dExtWin32Control@pure3d@' --size 105

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0065E970 (PC 0x0065E970, 105 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void vfunc_64(int, int, int, int);
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70(int);
};

struct Unk_0065E970_2 {
    char pad_00[0x10E]; /* off 0x0 */
    bool unk10E;        /* off 0x10E */
};

struct Unk_0065E970 {
    char pad_00[0x218]; /* off 0x0 */
    void *unk218;       /* off 0x218 */
};

extern "C" bool DAT_00830A32;
extern "C" bool DAT_00830A33;
extern "C" void __cdecl sub_00652BC0(void);

class Class_0065E970 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    void sub_0065E970(int a1);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

void Class_0065E970::sub_0065E970(int a1) {
    int value;

    vfunc_05();
    value = m_Field10;
    ((Unk_0065E970_2 *)((Unk_0065E970 *)value)->unk218)->unk10E = false;
    value = m_Field10;
    if (!a1) {
        ((Object *)value)->vfunc_64(1, 1, 1, 1);
        DAT_00830A32 = false;
        sub_00652BC0();
        return;
    }
    ((Object *)value)->vfunc_64(1, 1, 1, 1);
    value = m_Field10;
    ((Object *)value)->vfunc_70(1);
    DAT_00830A32 = false;
    DAT_00830A33 = false;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_47 (0x0065E9E0, 280 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Saves device state, applies shared resources and fixed rendering settings, enables the local state, and calls the next setup step.
// ============================================================================
// bin: pc
// va: 0x0065E9E0
// what: Saves device state, applies shared resources and fixed rendering settings, enables the local state, and calls the next setup step.
// tool: gpt-6.1-sol
// how: read

extern "C" void *memset(void *, int, unsigned);
extern "C" void __cdecl sub_005E1BB0(int);
extern "C" int DAT_00831620;
extern "C" int DAT_00831624;

struct PV {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual int s6(int a);
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual int s12(int a);
};

struct Unk_0065E9E0_5 {
    char pad_00[0x94];                          /* off 0x0 */
    int(__stdcall *field_94)(void *, int, int); /* off 0x94 */
    int(__stdcall *field_98)(void *, int, int); /* off 0x98 */
    int(__stdcall *field_9c)(void *, int);      /* off 0x9c */
    int(__stdcall *field_a0)(void *, int);      /* off 0xa0 */
    char pad_a4[0x40];                          /* off 0xa4 */
    int(__stdcall *field_e4)(void *, int, int); /* off 0xe4 */
    char pad_e8[0x88];                          /* off 0xe8 */
    int(__stdcall *field_170)(void *, int);     /* off 0x170 */
    char pad_174[0x38];                         /* off 0x174 */
    int(__stdcall *field_1ac)(void *, int);     /* off 0x1ac */
};

struct Unk_0065E9E0_4 {
    Unk_0065E9E0_5 *vtable; /* off 0x0 */
};

struct Unk_0065E9E0_3 {
    char pad_00[0x10];        /* off 0x0 */
    Unk_0065E9E0_4 *field_10; /* off 0x10 */
};

struct Unk_0065E9E0_2 {
    char pad_00[0x21c];        /* off 0x0 */
    Unk_0065E9E0_3 *field_21c; /* off 0x21c */
};

struct Unk_0065E9E0_6 {
    char pad_00[0x48];                          /* off 0x0 */
    int(__stdcall *field_48)(void *, int, int); /* off 0x48 */
};

struct Unk_0065E9E0_7 {
    Unk_0065E9E0_6 *vtable; /* off 0x0 */
};

struct Unk_0065E9E0_8 {
    Unk_0065E9E0_6 *vtable; /* off 0x0 */
};

struct Unk_0065E9E0 {
    char pad_00[0x4];         /* off 0x0 */
    Unk_0065E9E0_7 *field_04; /* off 0x4 */
    char pad_08[0x8];         /* off 0x8 */
    void *field_10;           /* off 0x10 */
    char pad_14[0x4];         /* off 0x14 */
    unsigned char field_18;   /* off 0x18 */
    char pad_19[0x17];        /* off 0x19 */
    int field_30;             /* off 0x30 */
    int field_34;             /* off 0x34 */
    Unk_0065E9E0_8 *field_38; /* off 0x38 */
};

class Class_0065E9E0 {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    void sub_0065E9E0();
};

void Class_0065E9E0::sub_0065E9E0() {
    Unk_0065E9E0 *self = (Unk_0065E9E0 *)this;
    int valueA;
    int valueB;

    Unk_0065E9E0_2 *mgr = (Unk_0065E9E0_2 *)self->field_10;
    Unk_0065E9E0_3 *x = mgr->field_21c;
    Unk_0065E9E0_4 *obj = x->field_10;

    obj->vtable->field_a0(obj, (int)&self->field_30);
    obj->vtable->field_98(obj, 0, (int)&self->field_34);
    self->field_38->vtable->field_48(self->field_38, 0, (int)&valueA);
    self->field_04->vtable->field_48(self->field_04, 0, (int)&valueB);
    obj->vtable->field_170(obj, DAT_00831620);
    obj->vtable->field_1ac(obj, DAT_00831624);
    sub_005E1BB0(obj->vtable->field_94(obj, 0, valueB));
    sub_005E1BB0(obj->vtable->field_9c(obj, self->field_30));
    int zero;
    memset(&zero, 0, 4);
    ((PV *)self->field_10)->s6(zero);
    ((PV *)self->field_10)->s12(1);
    obj->vtable->field_e4(obj, 0x1b, 1);
    obj->vtable->field_e4(obj, 0x14, 6);
    obj->vtable->field_e4(obj, 0x13, 5);
    obj->vtable->field_e4(obj, 7, 1);
    obj->vtable->field_e4(obj, 0xab, 1);
    obj->vtable->field_e4(obj, 0xf, 1);
    self->field_18 = 1;
    ((Class_0065E9E0 *)this)->v50();
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_48 (0x0065EB00, 87 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065EB00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065EB00.cpp --va 0x0065EB00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_48@d3dExtWin32Control@pure3d@@|vfunc_48@d3dExtWin32Control@pure3d@' --size 87

// origin-what:
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::d3dExtWin32Control::vfunc_48 (PC 0x0065EB00, 87 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field30
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void __stdcall vfunc_02();
};

struct Field34
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void __stdcall vfunc_02();
};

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
    virtual int __stdcall vfunc_37(int, int);
    virtual void vfunc_38();
    virtual int __stdcall vfunc_39(int);
};

// Object reached through m_Field10 (its +0x21C slot holds the next object).
struct Unk_0065EB00_A
{
    char pad_00[0x21C]; /* off 0x0 */
    void *unk21C;       /* off 0x21C */
};

// Object whose +0x10 slot holds the Object with the virtual calls.
struct Unk_0065EB00_B
{
    char pad_00[0x10]; /* off 0x0 */
    void *unk10;       /* off 0x10 */
};

extern "C" void __cdecl sub_005E1BB0(int);

namespace pure3d {

class d3dExtWin32Control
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
    char m_pad04[0xC];
    int m_Field10; // +0x10
    char m_pad14[0x4];
    bool m_Field18; // +0x18
    char m_pad19[0x17];
    Field30* m_Field30; // +0x30
    Field34* m_Field34; // +0x34
};

void d3dExtWin32Control::vfunc_48()
{
    Unk_0065EB00_A *outer = (Unk_0065EB00_A *)m_Field10;
    Unk_0065EB00_B *mid = (Unk_0065EB00_B *)outer->unk21C;
    Object *ptr = (Object *)mid->unk10;

    sub_005E1BB0(ptr->vfunc_37(0, (int)m_Field34));
    sub_005E1BB0(ptr->vfunc_39((int)m_Field30));
    m_Field34->vfunc_02();
    m_Field30->vfunc_02();
    m_Field18 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_23 (0x0065EB60, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_42 (0x002A0F50), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_23 (0x0065EB60, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_007EC4B8;

namespace pure3d {

class d3dExtWin32Control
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
};

void d3dExtWin32Control::vfunc_23()
{
    DAT_007EC4B8 = true;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_24 (0x0065EB70, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_43 (0x002A0F60), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_24 (0x0065EB70, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_007EC4B8;

namespace pure3d {

class d3dExtWin32Control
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
};

void d3dExtWin32Control::vfunc_24()
{
    DAT_007EC4B8 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_44 (0x0065EB80, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears three global flags and passes the four stored values at +0x20..+0x2C to the device context.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065EB80.cpp --va 0x0065EB80 --bin pc --match 'vfunc_44@d3dExtWin32Control'
// bin: pc
// va: 0x0065EB80
// what: Clears three global flags and passes the four stored values at +0x20..+0x2C to the device context.
// unit: same class as its Xbox twin xb 0x002A0FD0; the same text under both PC rows
// how: the verified source of its Xbox twin with the addresses renamed to the PC ones and the member offsets / virtual slots moved to the PC layout
// tool: claude-opus-5-5

// pure3d::d3dExtWin32Control::vfunc_44 (0x002A0FD0, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field0C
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
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30(int, int, int, int);
};

extern "C" bool DAT_00830A26;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A29;

namespace pure3d {

class d3dExtWin32Control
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
    virtual void vfunc_pad41_0();
    virtual void vfunc_pad41_1();
    virtual void vfunc_pad41_2();
    virtual void vfunc_44();
    char m_pad04[0x8];
    char m_pad0C[0x4];
    Field0C* m_Field10; // +0x10
    char m_pad14[0xC];
    int m_Field20; // +0x20
    int m_Field24; // +0x24
    int m_Field28; // +0x28
    int m_Field2C; // +0x2C
};

void d3dExtWin32Control::vfunc_44()
{
    DAT_00830A27 = false;
    DAT_00830A26 = false;
    DAT_00830A29 = false;
    m_Field10->vfunc_30(m_Field20, m_Field24, m_Field28, m_Field2C);
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_45 (0x0065EBC0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_42 (0x002A0F50), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_45 (0x0065EBC0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_00830A36;

namespace pure3d {

class d3dExtWin32Control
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
};

void d3dExtWin32Control::vfunc_45()
{
    DAT_00830A36 = true;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_46 (0x0065EBD0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dExtXboxControl::vfunc_43 (0x002A0F60), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtWin32Control::vfunc_46 (0x0065EBD0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_00830A36;

namespace pure3d {

class d3dExtWin32Control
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
};

void d3dExtWin32Control::vfunc_46()
{
    DAT_00830A36 = false;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_51 (0x0065EBE0, 33 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a flag in a global and, when it is set, computes and saves a related value.
// ============================================================================
// bin: pc
// va: 0x0065EBE0
// what: Stores a flag in a global and, when it is set, computes and saves a related value.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_0065EBE0.cpp --va 0x0065EBE0 --bin pc --match 'sub_0065EBE0'
// bin: pc
// va: 0x0065EBE0
// what: Stores its argument in the global at 0x007EC4D8 and, when the argument is not 0, stores sub_0004A760(0, 50) in the global at 0x00830A3C.
// how: twin
// unit: byte twin of xb 0x00285D70 (xb_00285D70): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" bool DAT_007EC4D8;
extern "C" int DAT_00830A3C;
extern "C" int __cdecl sub_00401330(int a1, int a2);

void __stdcall sub_0065EBE0(bool value)
{
    DAT_007EC4D8 = value;
    if (value) {
        DAT_00830A3C = sub_00401330(0, 50);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_52 (0x0065EC10, 35 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns a copy of the stored three-component vector.
// ============================================================================
// bin: pc
// va: 0x0065EC10
// what: Returns a copy of the stored three-component vector.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_0065EC10.cpp --va 0x0065EC10 --bin pc --match 'sub_0065EC10'
// origin-what: Returns a copy of a three-number vector kept in a global.
// origin-how: twin
// unit: byte twin of xb 0x00275830 (sub_00275830): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0065EC10 (0x00275830, 35 bytes)

struct Struct_0065EC10
{
    float m_Field00; // +0x00
    float m_Field04; // +0x04
    float m_Field08; // +0x08
};

extern "C" Struct_0065EC10 DAT_00830A44;

// Returns the global by value.
extern "C" Struct_0065EC10 __stdcall sub_0065EC10(void)
{
    return DAT_00830A44;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_53 (0x0065EC40, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065EC40.cpp --va 0x0065EC40 --bin pc --match 'vfunc_48@d3dExtXboxControl@pure3d@@|vfunc_48@d3dExtXboxControl@pure3d@'
// bin: pc
// va: 0x0065EC40
// unit: byte twin of xb 0x002A1070 (pure3d::d3dExtXboxControl::vfunc_48): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// pure3d::d3dExtXboxControl::vfunc_48 (0x002A1070, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_00830A40;

namespace pure3d {

class d3dExtXboxControl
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
    virtual void vfunc_48(int a1);
};

void d3dExtXboxControl::vfunc_48(int a1)
{
    DAT_00830A40 = true;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_25 (0x0065ED10, 68 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065ED10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065ED10.cpp --va 0x0065ED10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_25@d3dExtWin32Control@pure3d@@|vfunc_25@d3dExtWin32Control@pure3d@' --size 68

// sub_0065ED10 (PC 0x0065ED10, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
extern "C" bool DAT_007EC4B8;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A29;

struct Unk_0065ED10_2 {
    char pad_00[0x10]; /* off 0x0 */
    void *unk10;       /* off 0x10 */
};

struct Unk_0065ED10 {
    char pad_00[0x21C]; /* off 0x0 */
    void *unk21C;       /* off 0x21C */
};

class Mgr_X {
  public:
    void sub_0064B220(int);
    void sub_0065EC50(int);
    void sub_0065E450(int, int);
};

class Class_0065ED10 {
  public:
    void sub_0065ED10();
    char m_pad00[0x10];
    int m_Field10; // +0x10
};

void Class_0065ED10::sub_0065ED10() {
    int value;

    DAT_007EC4B8 = true;
    DAT_00830A29 = true;
    DAT_00830A27 = true;
    value = (int)((Unk_0065ED10 *)m_Field10)->unk21C;
    value = (int)((Unk_0065ED10_2 *)value)->unk10;
    ((Mgr_X *)this)->sub_0065EC50(value);
    ((Mgr_X *)(void *)m_Field10)->sub_0064B220(1);
    ((Mgr_X *)this)->sub_0065E450(value, 0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_27 (0x0065ED60, 40 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears one global flag, sets two others, and calls a helper with a value from a linked object.
// ============================================================================
// bin: pc
// va: 0x0065ED60
// what: Clears one global flag, sets two others, and calls a helper with a value from a linked object.
// tool: claude-haiku
extern "C" unsigned char DAT_007ec4b8;
extern "C" unsigned char DAT_00830a30;
extern "C" unsigned char DAT_00830a29;

struct Obj2_0065ED60
{
    char m_pad00[0x10];
    int m_10;
};

struct Obj1_0065ED60
{
    char m_pad00[0x21c];
    Obj2_0065ED60* m_21c;
};

class Class_0065ED60
{
public:
    void sub_0065ED60(int a1);
    void sub_0065EC50(int v);
    char m_pad00[0x10];
    Obj1_0065ED60* m_10;
};

void Class_0065ED60::sub_0065ED60(int a1)
{
    DAT_007ec4b8 = 0;
    DAT_00830a30 = 1;
    DAT_00830a29 = 1;
    sub_0065EC50(m_10->m_21c->m_10);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_31 (0x0065ED90, 104 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets global flags, sends one of two command sets depending on the argument, then runs a helper.
// ============================================================================
// bin: pc
// va: 0x0065ED90
// what: Sets global flags, sends one of two command sets depending on the argument, then runs a helper.
// tool: claude-haiku
#define VV(n) virtual void v##n() {}

extern "C" char DAT_007ec4b8[];
extern "C" char DAT_00830a30[];
extern "C" char DAT_00830a29[];
extern "C" char DAT_00830a31[];

struct Inner_0065ED90 {
    char pad0[0x10];
    int m10;
};

struct Obj_0065ED90 {
    VV(0) VV(1) VV(2) VV(3) VV(4) VV(5) VV(6) VV(7) VV(8) VV(9)
    VV(10) VV(11) VV(12) VV(13) VV(14) VV(15) VV(16) VV(17) VV(18) VV(19)
    VV(20) VV(21) VV(22) VV(23) VV(24) VV(25) VV(26) VV(27) VV(28) VV(29)
    VV(30) VV(31) VV(32) VV(33) VV(34) VV(35) VV(36) VV(37) VV(38) VV(39)
    VV(40) VV(41) VV(42) VV(43) VV(44) VV(45) VV(46) VV(47) VV(48) VV(49)
    VV(50) VV(51) VV(52) VV(53) VV(54) VV(55) VV(56) VV(57) VV(58) VV(59)
    VV(60) VV(61) VV(62) VV(63)
    virtual void v64(int a, int b, int c, int d) {}
    VV(65) VV(66) VV(67) VV(68) VV(69)
    virtual void v70(int a) {}
    char pad1[0x218];
    Inner_0065ED90* m21c;
};

class Self_0065ED90 {
public:
    void sub_0065ED90(int a);
    void sub_0065EC50(int a);
    char pad0[0x10];
    Obj_0065ED90* m10;
};

void Self_0065ED90::sub_0065ED90(int a) {
    DAT_007ec4b8[0] = 0;
    DAT_00830a30[0] = 1;
    DAT_00830a29[0] = 1;
    if (a == 0) {
        DAT_00830a31[0] = 1;
        m10->v64(0, 0, 0, 1);
    } else {
        m10->v70(0);
        m10->v64(1, 1, 1, 0);
    }
    sub_0065EC50(m10->m21c->m10);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_29 (0x0065EE00, 75 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably resets three state flags, then applies the stored value through two helper calls.
// ============================================================================
// bin: pc
// va: 0x0065EE00
// what: Probably resets three state flags, then applies the stored value through two helper calls.
// how: read
// tool: claude-haiku
extern "C" bool DAT_007EC4B8;
extern "C" bool DAT_00830A30;
extern "C" bool DAT_00830A29;
extern "C" bool DAT_00830A27;

struct Unk_0065EE00_2 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

class Unk_0065EE00 {
  public:
    void sub_0064B220(int);
    char pad_00[0x21C];     /* off 0x0 */
    Unk_0065EE00_2 *unk21C; /* off 0x21C */
};

class Class_0065EE00 {
  public:
    void sub_0065EE00();
    void sub_0065EC50(int);
    void sub_0065E450(int, int);
    char m_pad00[0x10];      /* off 0x0 */
    Unk_0065EE00 *m_Field10; /* off 0x10 */
};

void Class_0065EE00::sub_0065EE00() {
    DAT_007EC4B8 = false;
    DAT_00830A30 = false;
    DAT_00830A29 = true;
    DAT_00830A27 = true;
    int value = m_Field10->unk21C->unk10;
    sub_0065EC50(value);
    m_Field10->sub_0064B220(1);
    sub_0065E450(value, 0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_43 (0x0065EE50, 136 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065EE50
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065EE50.cpp --va 0x0065EE50 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_43@d3dExtWin32Control@pure3d@@|vfunc_43@d3dExtWin32Control@pure3d@' --size 136

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0065EE50 (PC 0x0065EE50, 136 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0065EE50 {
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
    virtual void vfunc_30(float, int, int, int);
    virtual void vfunc_31(int, int, int, int);
    void sub_0064B220(int);
    char pad_04[0x218]; /* off 0x4 */
    void *field_21C;    /* off 0x21C */
};

struct Unk_0065EE50_2 {
    char pad_00[0x10]; /* off 0x0 */
    int field_10;      /* off 0x10 */
};

extern "C" float DAT_007F0D50;
extern "C" bool DAT_00830A26;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A29;

class Class_0065EE50 {
  public:
    void sub_0065EE50();
    void sub_0065E450(int, int);
    void sub_0065EC50(int);
    char m_pad00[0x10];      /* off 0x0 */
    Unk_0065EE50 *m_Field10; /* off 0x10 */
    char m_pad14[0xC];       /* off 0x14 */
    int m_Field20;           /* off 0x20 */
    int m_Field24;           /* off 0x24 */
    int m_Field28;           /* off 0x28 */
    int m_Field2C;           /* off 0x2C */
};

void Class_0065EE50::sub_0065EE50() {
    int value;
    int *field20;

    DAT_00830A27 = true;
    DAT_00830A26 = true;
    DAT_00830A29 = true;
    m_Field10->sub_0064B220(1);
    value = ((Unk_0065EE50_2 *)m_Field10->field_21C)->field_10;
    sub_0065EC50(((Unk_0065EE50_2 *)m_Field10->field_21C)->field_10);
    sub_0065E450(value, 0);
    field20 = &m_Field20;
    m_Field10->vfunc_31((int)(&m_Field20), (int)(&m_Field24), (int)(&m_Field28), (int)(&m_Field2C));
    m_Field10->vfunc_30(DAT_007F0D50 + *(float *)field20, m_Field24, m_Field28, m_Field2C);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_04 (0x0065EF40, 83 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably clears one state flag, sets three others, then applies the stored value through helper calls.
// ============================================================================
// bin: pc
// va: 0x0065EF40
// what: Probably clears one state flag, sets three others, then applies the stored value through helper calls.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065EF40.cpp --va 0x0065EF40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@d3dExtWin32Control@pure3d@@|vfunc_04@d3dExtWin32Control@pure3d@' --size 83

extern "C" bool DAT_00830A25;
extern "C" bool DAT_00830A26;
extern "C" bool DAT_00830A27;
extern "C" bool DAT_00830A29;

struct Unk_0065EF40_2 {
    char pad_00[0x10]; /* off 0x0 */
    int m_Field10;     /* off 0x10 */
};

struct Unk_0065EF40 {
    void sub_0064B220(int);
    char pad_00[0x21C];         /* off 0x0 */
    Unk_0065EF40_2 *m_Field21C; /* off 0x21C */
};

class Class_0065EF40 {
  public:
    void sub_0065EF40();
    void sub_0065E080(int);
    void sub_0065EC50(int);
    void sub_0065E450(int, int);
    char m_pad00[0x10];      /* off 0x0 */
    Unk_0065EF40 *m_Field10; // +0x10
};

void Class_0065EF40::sub_0065EF40() {
    DAT_00830A25 = false;
    DAT_00830A27 = true;
    DAT_00830A26 = true;
    DAT_00830A29 = true;
    int value = m_Field10->m_Field21C->m_Field10;
    sub_0065E080(value);
    sub_0065EC50(value);
    m_Field10->sub_0064B220(1);
    sub_0065E450(value, 1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_10 (0x0065EFA0, 139 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes render flags, uploads a constant vector and configures the device.
// ============================================================================
// bin: pc
// va: 0x0065EFA0
// what: Initializes render flags, uploads a constant vector and configures the device.
// how: read
// tool: claude-haiku
extern "C" {
    extern unsigned char DAT_00830A25;
    extern unsigned char DAT_00830A26;
    extern unsigned char DAT_00830A27;
    extern unsigned char DAT_00830A29;
}

class ManagerClass {
public:
    void sub_0064B220(int arg);
};

class TargetClass {
public:
    char pad[0x10];
    ManagerClass* field_10;

    void sub_0065E080(void* obj);
    void sub_0065EC50(void* obj);
    void sub_0065E450(void* obj, int arg);
    void sub_0065EFA0();
};

typedef void (__stdcall *VFn)(void* self, int a, float* b, int c);

void TargetClass::sub_0065EFA0()
{
    DAT_00830A25 = 0;
    DAT_00830A27 = 1;
    DAT_00830A26 = 1;
    DAT_00830A29 = 1;

    void* p21c = *(void**)((char*)field_10 + 0x21c);
    void* edi = *(void**)((char*)p21c + 0x10);

    float buf[4] = { 0.0f, 0.5f, 1.0f, 0.003921568627f };
    ((VFn*)(*(void***)edi))[94](edi, 0, buf, 1);

    sub_0065E080(edi);
    sub_0065EC50(edi);
    field_10->sub_0064B220(1);
    sub_0065E450(edi, 1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_12 (0x0065F030, 105 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets two render flags and uploads zero, one half, one and one over 255 as a vector.
// ============================================================================
// bin: pc
// va: 0x0065F030
// what: Sets two render flags and uploads zero, one half, one and one over 255 as a vector.
// how: read
// tool: gpt-6.1-sol
// sub_0065F030 (PC 0x0065F030, 105 bytes)

extern "C" unsigned char DAT_00830A25;
extern "C" unsigned char DAT_00830A29;

class Iface_0065F030
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93();
    virtual void v94(void* a, int b, float* c, int d); // +0x178
};

class Obj1_0065F030 { public: char m_pad[0x10]; Iface_0065F030* m_Field10; };
class Obj2_0065F030 { public: char m_pad[0x21c]; Obj1_0065F030* m_Field21C; };
class Class_0065E080 { public: void sub_0065E080(void* a); };
class Class_0065EC50 { public: void sub_0065EC50(void* a); };

class Class_0065F030
{
public:
    void sub_0065F030();
    char m_pad00[0x10];
    Obj2_0065F030* m_Field10; // +0x10
};

void Class_0065F030::sub_0065F030()
{
    float arr[4];
    DAT_00830A25 = 0;
    DAT_00830A29 = 1;
    Obj1_0065F030* o1 = m_Field10->m_Field21C;
    Iface_0065F030* o2 = o1->m_Field10;
    arr[0] = 0.0f;
    arr[1] = 0.5f;
    arr[2] = 1.0f;
    arr[3] = 0.00392156886f;
    typedef void (__stdcall *F)(void*,int,float*,int);
    ((F)((*(void***)o2)[94]))(o2,0,arr,1);
    ((Class_0065E080*)this)->sub_0065E080(o2);
    ((Class_0065EC50*)this)->sub_0065EC50(o2);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_17 (0x0065F0A0, 235 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets rendering flags, selects or creates a shader, uploads a negated vector constant, and prepares the linked scene's render passes.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065F0A0.cpp --va 0x0065F0A0 --bin pc --match sub_0065F0A0@State
// bin: pc
// what: Sets rendering flags, selects or creates a shader, uploads a negated vector constant, and prepares the linked scene's render passes.
// va: 0x0065F0A0
// tool: gpt-6.1-sol
// how: read

extern "C" unsigned char DAT_00830A28,DAT_00830A25,DAT_00830A27,DAT_00830A26;
extern "C" float DAT_007EC4F0,DAT_007EC4F4,DAT_007EC4F8;
extern "C" int sub_005E1BB0(int);
struct V4 {float x,y,z,w;V4(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}};
struct Com {virtual void __stdcall v0();
virtual void __stdcall v1();
virtual void __stdcall v2();
virtual void __stdcall v3();
virtual void __stdcall v4();
virtual void __stdcall v5();
virtual void __stdcall v6();
virtual void __stdcall v7();
virtual void __stdcall v8();
virtual void __stdcall v9();
virtual void __stdcall v10();
virtual void __stdcall v11();
virtual void __stdcall v12();
virtual void __stdcall v13();
virtual void __stdcall v14();
virtual void __stdcall v15();
virtual void __stdcall v16();
virtual void __stdcall v17();
virtual void __stdcall v18();
virtual void __stdcall v19();
virtual void __stdcall v20();
virtual void __stdcall v21();
virtual void __stdcall v22();
virtual void __stdcall v23();
virtual void __stdcall v24();
virtual void __stdcall v25();
virtual void __stdcall v26();
virtual void __stdcall v27();
virtual void __stdcall v28();
virtual void __stdcall v29();
virtual void __stdcall v30();
virtual void __stdcall v31();
virtual void __stdcall v32();
virtual void __stdcall v33();
virtual void __stdcall v34();
virtual void __stdcall v35();
virtual void __stdcall v36();
virtual void __stdcall v37();
virtual void __stdcall v38();
virtual void __stdcall v39();
virtual void __stdcall v40();
virtual void __stdcall v41();
virtual void __stdcall v42();
virtual void __stdcall v43();
virtual void __stdcall v44();
virtual void __stdcall v45();
virtual void __stdcall v46();
virtual void __stdcall v47();
virtual void __stdcall v48();
virtual void __stdcall v49();
virtual void __stdcall v50();
virtual void __stdcall v51();
virtual void __stdcall v52();
virtual void __stdcall v53();
virtual void __stdcall v54();
virtual void __stdcall v55();
virtual void __stdcall v56();
virtual void __stdcall v57();
virtual void __stdcall v58();
virtual void __stdcall v59();
virtual void __stdcall v60();
virtual void __stdcall v61();
virtual void __stdcall v62();
virtual void __stdcall v63();
virtual void __stdcall v64();
virtual void __stdcall v65();
virtual void __stdcall v66();
virtual void __stdcall v67();
virtual void __stdcall v68();
virtual void __stdcall v69();
virtual void __stdcall v70();
virtual void __stdcall v71();
virtual void __stdcall v72();
virtual void __stdcall v73();
virtual void __stdcall v74();
virtual void __stdcall v75();
virtual void __stdcall v76();
virtual void __stdcall v77();
virtual void __stdcall v78();
virtual void __stdcall v79();
virtual void __stdcall v80();
virtual void __stdcall v81();
virtual void __stdcall v82();
virtual void __stdcall v83();
virtual void __stdcall v84();
virtual void __stdcall v85();
virtual void __stdcall v86();
virtual void __stdcall v87(int);
virtual void __stdcall v88();
virtual void __stdcall v89();
virtual void __stdcall v90();
virtual int __stdcall v91(int,int*);
virtual void __stdcall v92(int);
virtual void __stdcall v93();
virtual void __stdcall v94(int,const V4&,int);};
struct Holder {char pad[16];Com* p;};
struct Scene {char pad[0x21c];Holder* holder;void sub_0064B220(int);};
struct Params {char pad[20];int id;Scene*scene;char gap[4];int value;int param;unsigned char flag;};
struct State {
 char pad[8];Params*params;char gap[4];Scene*scene;
 void sub_0065F0A0();void sub_0065E080(Com*);void sub_0065EC50(Com*);void sub_0065E450(Com*,int);
};
void State::sub_0065F0A0() {
 DAT_00830A28=1;DAT_00830A25=0;DAT_00830A27=1;DAT_00830A26=1;
 Com* device=scene->holder->p;
 device->v87(params->value);
 Params*p=params;
 int*id=&p->id;
 if(!*id && !p->flag)sub_005E1BB0(p->scene->holder->p->v91(p->param,id));
 device->v92(*id);
 device->v94(0x47,V4(-DAT_007EC4F0,-DAT_007EC4F4,-DAT_007EC4F8,0),1);
 sub_0065E080(device);
 sub_0065EC50(device);
 scene->sub_0064B220(1);
 sub_0065E450(device,1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_21 (0x0065F190, 493 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Configures render flags and uploads five four-component parameters using global vectors, weighted color brightness, and a transformed origin.
// ============================================================================
// bin: pc
// va: 0x0065F190
// what: Configures render flags and uploads five four-component parameters using global vectors, weighted color brightness, and a transformed origin.
// tool: gpt-6.1-sol
// how: read

struct Unk_0065F190 {
 float unk00; /* off 0x0 */
 float unk04; /* off 0x4 */
 float unk08; /* off 0x8 */
 float unk0C; /* off 0xC */
};
struct Unk_0065F190_2 {
 float unk00; /* off 0x0 */
 volatile float unk04; /* off 0x4 */
 float unk08; /* off 0x8 */
 float unk0C; /* off 0xC */
};
typedef Unk_0065F190 Vec4;
namespace math { struct Matrix { void sub_00661150(const Vec4&,Vec4*); }; }
struct Obj;
struct VT { void* p[94]; void (__stdcall *set)(Obj*,int,const Vec4*,int); };
struct Obj { VT*vt; };
struct Entity { virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void v3()=0;virtual void v4()=0;virtual void v5()=0;virtual void v6()=0;virtual void v7()=0;virtual void v8()=0;virtual void v9()=0;virtual void v10()=0;virtual void v11()=0;virtual void v12()=0;virtual void v13()=0;virtual void v14()=0;virtual void v15()=0;virtual void v16()=0;virtual void v17()=0;virtual void v18()=0;virtual void v19()=0;virtual void v20()=0;virtual void v21()=0;virtual void v22()=0;virtual void v23()=0;virtual void v24()=0;virtual void v25()=0;virtual void v26()=0;virtual void v27()=0;virtual void v28()=0;virtual void v29()=0;virtual void v30()=0;virtual void v31()=0;virtual void v32()=0;virtual void v33()=0;virtual void v34()=0;virtual void v35()=0;virtual void v36()=0;virtual void v37()=0;virtual void v38()=0;virtual void v39()=0;virtual void v40()=0;virtual void v41()=0;virtual void v42()=0;virtual void v43()=0;virtual void v44()=0;virtual void v45()=0;virtual void v46()=0;virtual void v47()=0;virtual void v48()=0;virtual void v49()=0;virtual void v50()=0;virtual void v51()=0;virtual void v52()=0;virtual void v53()=0;virtual void v54()=0;virtual void v55()=0;virtual void v56()=0;virtual void v57()=0;virtual void v58()=0;virtual void v59()=0;virtual void v60()=0;virtual void v61()=0;virtual void v62()=0;virtual void v63()=0;virtual void finish(int,int,int,int)=0;virtual void v65()=0;virtual void v66()=0;virtual void v67()=0;virtual void v68()=0;virtual void v69()=0;virtual void v70()=0;virtual void v71()=0;virtual void v72()=0;virtual void v73()=0;virtual void v74()=0;virtual void v75()=0;virtual void v76()=0;virtual void v77()=0;virtual void v78()=0;virtual void v79()=0;virtual void v80()=0;virtual void v81()=0;virtual void v82()=0;virtual void v83()=0;virtual void v84()=0;virtual void v85()=0;virtual void v86()=0;virtual void v87()=0;virtual void v88()=0;virtual void v89()=0;virtual void v90()=0;virtual void v91()=0;virtual void v92()=0;virtual void v93()=0;virtual void v94()=0;virtual void v95()=0;virtual void v96()=0;virtual void v97()=0;virtual void v98()=0;virtual void v99()=0;virtual void v100()=0;virtual void v101()=0;virtual void v102()=0;virtual void v103()=0;virtual void v104()=0;virtual void v105()=0;virtual void v106()=0;virtual void v107()=0;virtual void v108()=0;virtual void v109()=0;virtual void v110()=0;virtual void v111()=0;virtual void v112()=0;virtual math::Matrix* get()=0; char pad[0x218]; struct Link {char pad[16];Obj*obj;}*link; void sub_0064B220(int); };
struct Self { char pad[16]; Entity*entity; void sub_0065E080(Obj*);void sub_0065EC50(Obj*);void sub_0065E450(Obj*,int);void sub_0065F190(); };
extern "C" { extern unsigned char DAT_00830A25,DAT_00830A27,DAT_00830A26,DAT_00830A29; extern float DAT_007F0D7C,DAT_007EC4F0,DAT_007EC4F4,DAT_007EC4F8,DAT_007359B0,DAT_007EC4A4,DAT_007EC4A8,DAT_007EC4AC; extern unsigned DAT_00830A50; extern unsigned char DAT_00830A52; }
void Self::sub_0065F190(){
 DAT_00830A25=0;
 DAT_00830A27=1;
 DAT_00830A26=1;
 DAT_00830A29=1;
 Obj*obj=entity->link->obj;
 sub_0065E080(obj);
 sub_0065EC50(obj);
 entity->sub_0064B220(1);
 sub_0065E450(obj,1);
 Unk_0065F190 a;
 a.unk00=0;
 a.unk04=1;
 a.unk08=0;
 a.unk0C=DAT_007F0D7C;
 obj->vt->set(obj,0x46,&a,1);
 Unk_0065F190_2 b;
 b.unk00=-DAT_007EC4F0;
 b.unk04=-DAT_007EC4F4;
 b.unk08=-DAT_007EC4F8;
 int k=((int)(DAT_00830A50&255)*29>>8)+((int)((DAT_00830A50>>8)&255)*149>>8)+((int)DAT_00830A52*76>>8);
 b.unk0C=(float)k*b.unk04*DAT_007359B0;
 obj->vt->set(obj,0x47,(Vec4*)&b,1);
 Unk_0065F190 c;
 c.unk00=DAT_007EC4A4;
 c.unk04=DAT_007EC4A8;
 c.unk08=DAT_007EC4AC;
 c.unk0C=1;
 obj->vt->set(obj,0x49,&c,1);
 Unk_0065F190 origin;
 origin.unk00=0;
 origin.unk04=0;
 origin.unk08=0;
 origin.unk0C=1;
 Unk_0065F190 out;
 entity->get()->sub_00661150(origin,&out);
 obj->vt->set(obj,0x48,&out,1);
 Unk_0065F190 d;
 d.unk00=3600.0f;
 d.unk04=0.00027777778f;
 d.unk08=0.3f;
 d.unk0C=0.0001f;
 obj->vt->set(obj,0x4a,&d,1);
 entity->finish(1,1,1,0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtWin32Control::vfunc_40 (0x00674F50, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls its own virtual method in slot 11 and returns what that returns.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00674F50.cpp --va 0x00674F50 --bin pc --match sub_00674F50
// bin: pc
// va: 0x00674F50
// what: Calls its own virtual method in slot 11 and returns what that returns.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00674F50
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
    void sub_00674F50();
};

void Class_00674F50::sub_00674F50()
{
    vfunc_11();
}

