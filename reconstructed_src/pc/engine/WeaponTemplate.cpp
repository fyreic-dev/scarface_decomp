// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WeaponTemplate.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WeaponTemplate::vfunc_00 (0x0061AD10, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponTemplate::vfunc_00 (0x0061AD10, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D21C[];

class WeaponTemplate
{
public:
    virtual void* vfunc_00();
};

void* WeaponTemplate::vfunc_00()
{
    return DAT_0082D21C;
}

// ============================================================================
// [VERIFIED] WeaponTemplate::vfunc_04 (0x0061AD20, 189 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0061AD20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0061AD20.cpp --va 0x0061AD20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@WeaponTemplate@@|vfunc_04@WeaponTemplate@' --size 189

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0061AD20 (PC 0x0061AD20, 189 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0072F994;
extern "C" int DAT_0082D2B0[];
extern "C" void __stdcall sub_004444D0(int);
extern "C" int __cdecl sub_00444540(int, int);

struct Unk_0061AD20_obj1 {
    char pad_00[0x19C]; /* off 0x0 */
    int unk19C;         /* off 0x19C */
};

struct Unk_0061AD20_obj2 {
    char pad_00[0x30]; /* off 0x0 */
    int unk30;         /* off 0x30 */
};

class Class_0061AD20 {
  public:
    int sub_0061AD20(int arg0);
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
    char pad_28[0x6C]; /* off 0x28 */
    int unk94;         /* off 0x94 */
    float unk98;       /* off 0x98 */
    int unk9C;         /* off 0x9C */
    int unkA0;         /* off 0xA0 */
    float unkA4;       /* off 0xA4 */
    float unkA8;       /* off 0xA8 */
    char pad_AC[0x4C]; /* off 0xAC */
    int unkF8;         /* off 0xF8 */
    char pad_FC[0x4];  /* off 0xFC */
    int unk100;        /* off 0x100 */
};

int Class_0061AD20::sub_0061AD20(int arg0) {
    int result;

    sub_004444D0(arg0);
    DAT_0082D2B0[unk24] = (int)this;
    if (unk98 < DAT_0072F994) {
        *(int *)&unk98 = unk94;
    }
    if (unkA4 < DAT_0072F994) {
        *(int *)&unkA4 = unk9C;
    }
    if (unkA8 < DAT_0072F994) {
        *(int *)&unkA8 = unkA0;
    }
    result = unk24;
    if (result == 14 || (result > 19 && result <= 23)) {
        result = sub_00444540(unkF8, 0);
        if (result) {
            result = ((Unk_0061AD20_obj1 *)result)->unk19C;
            result = sub_00444540(result, 0);
            if (result) {
                unk100 = ((Unk_0061AD20_obj2 *)result)->unk30;
            }
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] WeaponTemplate::vfunc_29 (0x0061ADE0, 506 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Allocates and initializes an object selected by the type field, passes the result to two handlers, and returns it.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0061ADE0.cpp --va 0x0061ADE0 --bin pc --match sub_0061ADE0@Class_0061ADE0
// bin: pc
// what: Allocates and initializes an object selected by the type field, passes the result to two handlers, and returns it.
// va: 0x0061ADE0
// tool: floor-recovery
// how: read

class Class_0043C730
{
public:
    void sub_0043C710(int);
    void sub_0043C730();
    Class_0043C730(int v) {sub_0043C710(v);}
    ~Class_0043C730() {sub_0043C730();}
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
    virtual void vfunc_29(int);
    int sub_00606A80(int, int);
    int sub_0060E810(int, int);
    int sub_00607AE0(int, int);
    int sub_00607A70(int, int);
    int sub_00607870(int, int);
    int sub_00607700(int, int);
    int sub_0060F410(int, int);
};

extern "C" char DAT_0072FC64[];
extern "C" char DAT_00743A70[];
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007BBE3C[];
extern "C" Object* __cdecl sub_0043CE20(int, int);
extern "C" int __cdecl sub_00444540(int, int);
extern "C" Object* __cdecl sub_007027CC(int, int, int, int, int);

class Class_0061ADE0
{
public:
    int sub_0061ADE0();
    char m_pad00[0x24];
    int m_Field24;
    void sub_0061AAF0(int);
};

int Class_0061ADE0::sub_0061ADE0()
{
    Class_0043C730 g(9);
    int r = 0;
    switch ((unsigned int)(m_Field24-1)) {
    case 5: case 6: case 7: case 10: case 12: case 14: case 15: case 16: case 17: case 18: case 25: {Object* t=sub_0043CE20(352,9); r=t?t->sub_0060E810((int)DAT_0072FC64,9):0; break;}
    case 11: {Object* t=sub_0043CE20(364,9); r=t?t->sub_00607AE0((int)DAT_0072FC64,9):0; break;}
    case 8: case 9: {Object* t=sub_0043CE20(364,9); r=t?t->sub_00607A70((int)DAT_0072FC64,9):0; break;}
    case 0: case 1: case 2: case 3: case 4: {Object* t=sub_0043CE20(352,9); r=t?t->sub_00606A80((int)DAT_0072FC64,9):0; break;}
    case 13: {Object* t=sub_0043CE20(360,9); r=t?t->sub_00607870((int)DAT_0072FC64,9):0; break;}
    case 19: case 20: case 21: case 22: {Object* t=sub_0043CE20(360,9); r=t?t->sub_00607700((int)DAT_0072FC64,9):0; break;}
    case 23: case 24: {Object* t=sub_0043CE20(392,9); r=t?t->sub_0060F410((int)DAT_0072FC64,9):0; break;}
    }
done:
    this->sub_0061AAF0(r);
    {
        int p = sub_00444540((int)DAT_00743A70, 0);
        Object* o = sub_007027CC(p, 0, (int)DAT_007B8C70, (int)DAT_007BBE3C, 0);
        o->vfunc_29(r);
    }
    return r;
}

