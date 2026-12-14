// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ExecScriptFunctionAction.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ExecScriptFunctionAction::vfunc_04 (0x0041A280, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041A280.cpp --va 0x0041A280 --bin pc --match 'vfunc_04@ExecScriptFunctionAction@@|vfunc_04@ExecScriptFunctionAction@'
// bin: pc
// va: 0x0041A280
// unit: byte twin of xb 0x000C5240 (ExecScriptFunctionAction::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ExecScriptFunctionAction::vfunc_04 (0x000C5240, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class ExecScriptFunctionAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04();
    char m_pad04[0xC];
    bool m_Field10; // +0x10
};

bool ExecScriptFunctionAction::vfunc_04()
{
    return m_Field10;
}

// ============================================================================
// [VERIFIED] ExecScriptFunctionAction::vfunc_07 (0x0041A3B0, 97 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably returns false and logs a message when a check value equals zero, otherwise returns true.
// ============================================================================
// bin: pc
// va: 0x0041A3B0
// what: Probably returns false and logs a message when a check value equals zero, otherwise returns true.
// tool: claude-haiku
struct Obj2 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual float f16();
    char* sub_004E6DA0();
};

struct Obj3 {
    int sub_00402D20();
};

struct Glob {
    char pad00[0x2c];
    int m2c;
};

extern "C" Glob* DAT_0080ac04;
extern "C" float DAT_0072f994;
extern "C" char DAT_00731054[];
extern "C" void sub_00491A70(int, int, char*);

struct Self {
    char pad00[8];
    Obj2* m08;
    Obj3* m0c;
    char m10;
    int m14;
    bool sub_0041A3B0(int a1);
};

bool Self::sub_0041A3B0(int a1) {
    m14 = DAT_0080ac04->m2c;
    if (m08->f16() == DAT_0072f994) {
        int e = m0c->sub_00402D20();
        char* s = m08->sub_004E6DA0();
        if (s && *s) sub_00491A70((int)DAT_00731054, e, s);
        m10 = 1;
        return false;
    }
    return true;
}

// ============================================================================
// [VERIFIED] ExecScriptFunctionAction::vfunc_08 (0x0041A420, 80 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041A420
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041A420.cpp --va 0x0041A420 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@ExecScriptFunctionAction@@|vfunc_08@ExecScriptFunctionAction@' --size 80

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0041A420 (PC 0x0041A420, 80 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08 {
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
    virtual float vfunc_16();
    int sub_004E6DA0();
};

struct Field0C {
    int sub_00402D20();
};

extern "C" float DAT_0072F994;
extern "C" char DAT_00731054[];
extern "C" void __cdecl sub_00491A70(int, int, int);

class Class_0041A420 {
  public:
    void sub_0041A420();
    char m_pad00[0x8];       /* off 0x0 */
    Field08 *m_Field08;      /* off 0x8 */
    Field0C *m_Field0C;      /* off 0xC */
    unsigned char m_Field10; /* off 0x10 */
};

void Class_0041A420::sub_0041A420() {
    int value;
    int ptr;

    if (m_Field08->vfunc_16() < DAT_0072F994 && !m_Field10) {
        value = m_Field0C->sub_00402D20();
        ptr = m_Field08->sub_004E6DA0();
        if (ptr && *(unsigned char *)ptr) {
            sub_00491A70((int)DAT_00731054, value, ptr);
        }
        m_Field10 = 1;
    }
}

// ============================================================================
// [VERIFIED] ExecScriptFunctionAction::vfunc_12 (0x0041A470, 264 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably polls an input, ending the state on a strong negative push and restarting its timer on a strong positive one.
// ============================================================================
// bin: pc
// va: 0x0041A470
// what: Probably polls an input, ending the state on a strong negative push and restarting its timer on a strong positive one.
// how: read
// tool: gpt-6.1-sol
struct V15 {virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void f6();
virtual void f7();
virtual void f8();
virtual void f9();
virtual void f10();
virtual void f11();
virtual void f12();
virtual void f13();
virtual void f14(); virtual float value();};
struct V12 {virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void f6();
virtual void f7();
virtual void f8();
virtual void f9();
virtual void f10();
virtual void f11(); virtual V15* get();};
struct Node2 {char pad[12]; V12* p;};
struct Node1 {char pad[12]; Node2* p;};
struct Owner {char pad[0x178];Node1* p; const char* sub_00402D20();};
struct Input {virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void f6();
virtual void f7();
virtual void f8();
virtual void f9();
virtual void f10();
virtual void f11();
virtual void f12();
virtual void f13();
virtual void f14();
virtual void f15(); virtual float value(); const char* sub_004E6DA0();};
struct Clock {char pad[0x2c]; int ticks;};
extern "C" Clock* DAT_0080AC04;
extern "C" float DAT_007310A8,DAT_007495E8,DAT_0072F9B4,DAT_0072F994,DAT_007310A4;
extern "C" char DAT_00731054[];
extern "C" void sub_00491A70(const char*,const char*,const char*);
struct State { int pad[2]; Input* input; Owner* owner; bool done; char pad2[3]; unsigned start; void sub_0041A290(); bool sub_0041A470(int); };
bool State::sub_0041A470(int unused) {
 float f=input->value();
 if(f<DAT_007310A8) {
 float threshold=f*(-1.0f)-DAT_0072F9B4;
 float current=0.0f;
 Node1* a=owner->p;
 if(a) {Node2* b=a->p;if(b){V12* c=b->p;if(c){V15* obj=c->get();if(obj)current=obj->value();}}}
 if(threshold<current) {
 const char* name=owner->sub_00402D20();
 const char* arg=input->sub_004E6DA0();
 if(arg && *arg) sub_00491A70(DAT_00731054,name,arg);
 done=true; return false;
 }
 } else if(f>DAT_0072F994) {
 if(start+f*DAT_007310A4 < DAT_0080AC04->ticks) {sub_0041A290();return false;}
 }
 return true;
}

// ============================================================================
// [VERIFIED] ExecScriptFunctionAction::vfunc_03 (0x0041A580, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ExecScriptFunctionAction::vfunc_03 (0x0041A580, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041A350(void);
extern "C" void __cdecl sub_0043CE70(int);

class ExecScriptFunctionAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ExecScriptFunctionAction* vfunc_03(int a1);
};

ExecScriptFunctionAction* ExecScriptFunctionAction::vfunc_03(int a1)
{
    sub_0041A350();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

