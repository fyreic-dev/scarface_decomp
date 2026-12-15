// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/UpperBodyAnimStateCondition.cpp (15 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 15 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_00 (0x0040F390, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Adds 1 to the 4-byte member at +0x4.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0040F390.cpp --va 0x0040F390 --bin pc --match sub_0040F390
// bin: pc
// va: 0x0040F390
// what: Adds 1 to the 4-byte member at +0x4.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0040F390
{
public:
    char m_Pad00[0x4];
    int m_Field04;
    void sub_0040F390();
};

void Class_0040F390::sub_0040F390()
{
    m_Field04 += 1;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_01 (0x0040F3A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Releases one reference to a loaded object; at the last one it marks it and deletes it.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0040F3A0.cpp --va 0x0040F3A0 --bin pc --match 'vfunc_01@Collidable@@|vfunc_01@Collidable@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0040F3A0
// what: Releases one reference to a loaded object; at the last one it marks it and deletes it.
// how: twin
// unit: same source as xb 0x00011930 (Collidable::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (examiner listing A5 and J10.6 R1; decomp.me preset 266 score 0) (the xb match), carried over by port_twins.py

class LoadObject_0040F3A0
{
public:
    virtual void vfunc_00();
    virtual void sub_0040F3A0();
    virtual unsigned int vfunc_02();
    virtual ~LoadObject_0040F3A0();

    unsigned int m_Count; // +0x04
};

void LoadObject_0040F3A0::sub_0040F3A0()
{
    if (m_Count < 2)
    {
        m_Count = 0x08000000;
        delete this;
    }
    else
    {
        m_Count--;
    }
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_08 (0x0040F420, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040F420
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040F420.cpp --va 0x0040F420 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@UpperBodyAnimStateCondition@@|vfunc_08@UpperBodyAnimStateCondition@' --size 25

// Same machine code as UpperBodyAnimStateCondition::vfunc_08 (0x000DD100), which was matched first;
// its addresses and names were swapped for this function's.
// UpperBodyAnimStateCondition::vfunc_08 (0x0040F420, 25 bytes)

extern "C" int DAT_007B908C[];

class UpperBodyAnimStateCondition {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1);
};

int UpperBodyAnimStateCondition::vfunc_08(int arg0) {
    int result = 0;

    if (arg0 >= 0 && (unsigned int)arg0 < 1) {
        result = DAT_007B908C[arg0];
    }
    return result;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_15 (0x0040F440, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Upper-body animation condition: asks the target's object at +0x0C about this condition's data, and says no when there is no target.
// ============================================================================
// bin: pc
// va: 0x0040F440
// what: Upper-body animation condition: asks the target's object at +0x0C about this condition's data, and says no when there is no target.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040F440.cpp --va 0x0040F440 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@UpperBodyAnimStateCondition@@|vfunc_15@UpperBodyAnimStateCondition@' --size 31

// Same machine code as sub_000E55B0 (0x000E55B0), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0040F440 (0x0040F440, 31 bytes)

struct Object {
    bool sub_00401F90(int);
};

struct Unk_0040F440 {
    char pad_00[0xC]; /* off 0x00 */
    Object *unk0C;    /* off 0x0C */
};

class Class_0040F440 {
  public:
    bool sub_0040F440(int arg0, int arg1);
    char m_pad00[0x10]; /* off 0x00 */
    int m_Field10;      /* off 0x10 */
};

bool Class_0040F440::sub_0040F440(int arg0, int arg1) {
    Unk_0040F440 *ptr = (Unk_0040F440 *)arg0;
    bool result = false;

    if (ptr && ptr->unk0C) {
        Object *obj = ptr->unk0C;
        result = obj->sub_00401F90((int)&m_Field10);
    }
    return result;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_06 (0x0040FEC0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_06 (0x00011A30), which was matched first;
// its addresses and names were swapped for this function's.
// UpperBodyAnimStateCondition::vfunc_06 (0x0040FEC0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_006683C0();
};

class UpperBodyAnimStateCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
};

void UpperBodyAnimStateCondition::vfunc_06()
{
    ((Object*)(int)this + 8)->sub_006683C0();
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_03 (0x0040FED0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// UpperBodyAnimStateCondition::vfunc_03 (0x0040FED0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040F3C0(void);
extern "C" void __cdecl sub_006E9810(int);

class UpperBodyAnimStateCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual UpperBodyAnimStateCondition* vfunc_03(int a1);
};

UpperBodyAnimStateCondition* UpperBodyAnimStateCondition::vfunc_03(int a1)
{
    sub_0040F3C0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_05 (0x0046D130, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_05 (0x000B7EB0), which was matched first;
// its addresses and names were swapped for this function's.
// UpperBodyAnimStateCondition::vfunc_05 (0x0046D130, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class UpperBodyAnimStateCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual UpperBodyAnimStateCondition* vfunc_05();
};

UpperBodyAnimStateCondition* UpperBodyAnimStateCondition::vfunc_05()
{
    return this;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_07 (0x004979A0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the condition's value stored at offset 0x08.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004979A0.cpp --va 0x004979A0 --bin pc --match 'vfunc_07@Condition@@|vfunc_07@Condition@'
// bin: pc
// va: 0x004979A0
// what: Returns the condition's value stored at offset 0x08.
// how: twin
// unit: byte twin of xb 0x000CE970 (Condition::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// Condition::vfunc_07 (0x000CE970, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Condition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int Condition::vfunc_07()
{
    return m_Field08;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_09 (0x00643410, 51 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Condition::vfunc_09 (Proto 0x001F7770), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00643410
// what: Passes the condition and a value to each of its child objects in turn; always returns true.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct il2c_gm0 { int m(unsigned int); };
typedef int (il2c_gm0::*il2c_gp0)(unsigned int);
struct il2c_vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2(int, int);
};
struct il2c_vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual int s8(int);
};


extern "C" bool __fastcall sub_00643410(char* self, int edx_unused, int a4)
{
    int t1003;
    int t1004;
    int t1005;
    int t1006;
    int t1010;
    int t1012;
    int t1017;
    bool t1022;
    t1003 = (int)((int)(self));
    t1004 = (int)(*(int*)((char*)(t1003)));
    t1005 = (int)((int)0);
    t1006 = (int)(((il2c_gm0*)((int)(self)))->*(*(il2c_gp0*)&(*(int*)((char*)(t1004) + 32))))((unsigned int)(t1005));
    if (t1006 != (int)0) {
        t1010 = (int)((int)(a4));
        do {
            t1012 = (int)(t1006);
            ((il2c_vc1*)(t1012))->s2((int)(t1003), (int)(t1010));
            t1005 = (int)(t1005 + (int)1);
            t1017 = (int)(t1003);
            t1006 = (int)((il2c_vc2*)(t1017))->s8((int)(t1005));
        } while (t1006 != (int)0);
    }
    t1022 = true;
    return (bool)(t1022);
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_10 (0x00643450, 65 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00643450
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00643450.cpp --va 0x00643450 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@UpperBodyAnimStateCondition@@|vfunc_10@UpperBodyAnimStateCondition@' --size 65

// Same machine code as Condition::vfunc_10 (Proto 0x001F77B0), which was matched first;
// its addresses and names were swapped for this function's.
// UpperBodyAnimStateCondition::vfunc_10 (Proto 0x00643450, 65 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int, int);
};

class UpperBodyAnimStateCondition {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int);
    virtual void vfunc_09();
    virtual bool vfunc_10(int a1);
};

bool UpperBodyAnimStateCondition::vfunc_10(int arg0) {
    int index;

    index = 0;
    while (vfunc_08(index)) {
        index += 1;
    }
    for (index -= 1; index >= 0; index -= 1) {
        ((Object *)vfunc_08(index))->vfunc_03((int)this, arg0);
    }
    return true;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_12 (0x00643550, 79 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Condition::vfunc_12 (Proto 0x001F78B0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00643550
// what: Runs a setup call, passes the value to each child condition and runs a finishing call, bracketed by two calls on the given object.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct il2c_gm0 { void m(unsigned int); };
typedef void (il2c_gm0::*il2c_gp0)(unsigned int);
struct il2c_vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual int s8(int);
};
struct il2c_vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(int, int);
};
struct il2c_vc3 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual int s8(int);
};
struct il2c_vc4 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14(int);
};

struct C_00646620 { int sub_00646620(); };

extern "C" void __fastcall sub_00643550(char* self, int edx_unused, int a4)
{
    int t1001;
    int t1005;
    int t1006;
    int t1010;
    int t1015;
    int t1016;
    int t1017;
    int t1021;
    int t1026;
    int t1030;
    int t1034;
    t1001 = (int)((int)(a4));
    t1005 = (int)((int)(self));
    t1006 = (int)(*(int*)((char*)(t1005)));
    (((il2c_gm0*)((int)(self)))->*(*(il2c_gp0*)&(*(int*)((char*)(t1006) + 52))))((unsigned int)(t1001));
    t1010 = (int)(t1001);
    ((C_00646620*)(t1010))->sub_00646620();
    t1015 = (int)((int)0);
    t1016 = (int)(t1005);
    t1017 = (int)((il2c_vc1*)(t1016))->s8((int)(t1015));
    if (t1017 != (int)0) {
        do {
            t1021 = (int)(t1017);
            ((il2c_vc2*)(t1021))->s4((int)(t1005), (int)(t1001));
            t1015 = (int)(t1015 + (int)1);
            t1026 = (int)(t1005);
            t1017 = (int)((il2c_vc3*)(t1026))->s8((int)(t1015));
        } while (t1017 != (int)0);
    }
    t1030 = (int)(t1005);
    ((il2c_vc4*)(t1030))->s14((int)(t1001));
    t1034 = (int)(t1001);
    ((C_00646620*)(t1034))->sub_00646620();
    return;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_11 (0x006435E0, 117 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Validates a record ID, opens the appropriate section and reads its contents.
// ============================================================================
// bin: pc
// va: 0x006435E0
// what: Validates a record ID, opens the appropriate section and reads its contents.
// how: read
// tool: claude-haiku
extern "C" char DAT_0072fc64[];

namespace choreo {
class ScriptReader {
public:
  virtual void v00() = 0;
  virtual void v01() = 0;
  virtual void v02() = 0;
  virtual void v03() = 0;
  virtual bool v04() = 0;
  virtual int v05() = 0;
  virtual int v06() = 0;
  virtual void v07(const char*) = 0;
  virtual void v08() = 0;
  virtual void v09() = 0;
  virtual void v0a() = 0;
  virtual void v0b() = 0;
  virtual void v0c() = 0;
  virtual void v0d() = 0;
  virtual bool v0e() = 0;
  void sub_00646620();
};
}

class Self {
public:
  virtual void s00() = 0;
  virtual void s01() = 0;
  virtual void s02() = 0;
  virtual void s03() = 0;
  virtual void s04() = 0;
  virtual void s05() = 0;
  virtual void s06() = 0;
  virtual int s07() = 0;
  virtual void s08() = 0;
  virtual void s09() = 0;
  virtual void s0a() = 0;
  virtual void s0b() = 0;
  virtual void s0c(choreo::ScriptReader*) = 0;
  bool sub_006435E0(choreo::ScriptReader* r);
};

bool Self::sub_006435E0(choreo::ScriptReader* r) {
  if (!r->v04()) return false;
  int a = r->v06();
  if (a != this->s07()) return false;
  if (r->v0e()) {
    r->v07(DAT_0072fc64);
  } else {
    r->v07((const char*)r->v05());
  }
  this->s0c(r);
  r->v08();
  r->sub_00646620();
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_04 (0x00652590, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_04 (0x00022720), which was matched first;
// its addresses and names were swapped for this function's.
// UpperBodyAnimStateCondition::vfunc_04 (0x00652590, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class UpperBodyAnimStateCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04();
};

bool UpperBodyAnimStateCondition::vfunc_04()
{
    return 0;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_02 (0x00673C00, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00673C00.cpp --va 0x00673C00 --bin pc --match 'vfunc_02@Collidable@@|vfunc_02@Collidable@'
// bin: pc
// va: 0x00673C00
// unit: byte twin of xb 0x000CE360 (Collidable::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// Collidable::vfunc_02 (0x000CE360, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Collidable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    int m_Field04; // +0x04
};

int Collidable::vfunc_02()
{
    return m_Field04;
}

// ============================================================================
// [VERIFIED] UpperBodyAnimStateCondition::vfunc_13 (0x006DF720, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_20 (Proto 0x0001C290), which was matched first;
// its addresses and names were swapped for this function's.
// UpperBodyAnimStateCondition::vfunc_13 (Proto 0x006DF720, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class UpperBodyAnimStateCondition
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
    virtual bool vfunc_13(int a1);
};

bool UpperBodyAnimStateCondition::vfunc_13(int a1)
{
    return true;
}

