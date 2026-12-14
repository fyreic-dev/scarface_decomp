// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ActiveBoatObject.cpp (13 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 13 of 15 functions matched (86.67%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_10 (0x00633AF0, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveAirplaneObject::vfunc_10 (0x00213440), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveBoatObject::vfunc_10 (0x00633AF0, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004C8F10();
};

class ActiveBoatObject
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
};

void ActiveBoatObject::vfunc_10()
{
    ((Object*)(int)this + 1656)->sub_004C8F10();
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_03 (0x00633B00, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveBoatObject::vfunc_03 (0x00633B00, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00638D50(void);

class ActiveBoatObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
};

void ActiveBoatObject::vfunc_03()
{
    sub_00638D50();
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_18 (0x00633B10, 109 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00633B10
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// ActiveBoatObject::vfunc_18 (PC 0x00633B10, 109 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

class Class_004C7090
{
public:
    Class_004C7090(int, int);
    char m_pad00[0x14];
};

class ActiveBoatObject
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
    char m_pad04[0xC];
    int m_Field10; // +0x10
    char m_pad14[0x34];
    int m_Field48; // +0x48
    char m_pad4C[0x614];
    int m_Field660; // +0x660
};

void ActiveBoatObject::vfunc_18()
{
    m_Field10 = (int)(new Class_004C7090((int)(&m_Field48), (int)(&m_Field660)));
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_09 (0x00633B80, 122 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00633B80
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// ActiveBoatObject::vfunc_09 (PC 0x00633B80, 122 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field660
{
    void sub_004C6C80();
};

struct Field788
{
    void sub_004CB170(int, int);
};

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C730
{
public:
    Class_0043C730(int a1) { sub_0043C710(a1); }
    void sub_0043C710(int);
    ~Class_0043C730();
    char m_pad00[0x4];
};

class ActiveBoatObject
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
    void sub_00639CE0();
    char m_pad04[0x3C];
    int m_Field40; // +0x40
    char m_pad44[0x4];
    int m_Field48; // +0x48
    char m_pad4C[0x614];
    Field660 m_Field660; // +0x660
    char m_pad661[0x127];
    Field788 m_Field788; // +0x788
};

void ActiveBoatObject::vfunc_09()
{
    Class_0043C730 local_10(13);
    sub_00639CE0();
    m_Field788.sub_004CB170((int)(&m_Field660), (int)(&m_Field48));
    m_Field40 = (int)(&m_Field788);
    m_Field660.sub_004C6C80();
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_19 (0x00633C00, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveBoatObject::vfunc_19 (0x00214BF0), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveBoatObject::vfunc_19 (0x00633C00, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field660
{
    void sub_004C6DA0(int);
};

extern "C" void __stdcall sub_00636560(int);

class ActiveBoatObject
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
    virtual void vfunc_19(int a1);
    char m_pad04[0x65C];
    Field660 m_Field660; // +0x660
};

void ActiveBoatObject::vfunc_19(int a1)
{
    sub_00636560(a1);
    m_Field660.sub_004C6DA0(a1);
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_00 (0x00633D60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveBoatObject::vfunc_00 (0x00633D60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00633A80(void);
extern "C" void __cdecl sub_0043CE70(int);

class ActiveBoatObject
{
public:
    virtual ActiveBoatObject* vfunc_00(int a1);
};

ActiveBoatObject* ActiveBoatObject::vfunc_00(int a1)
{
    sub_00633A80();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_01 (0x00633D80, 102 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the base update, then notifies a sub-object when its flag is set and a related check passes.
// ============================================================================
// bin: pc
// va: 0x00633D80
// what: Runs the base update, then notifies a sub-object when its flag is set and a related check passes.
// tool: claude-haiku
extern "C" char DAT_0082e2dc[];
extern "C" char DAT_0082e2e0[];

extern "C" void __stdcall sub_0063A650(int a1);

class Sub660
{
public:
    void sub_004C7070(int a1);
};

class GlobalObj
{
public:
    int sub_004BF5D0(int a1);
};

class Sub24
{
public:
    void sub_004CE530(int a1, int a2);
};

class Cls00633D80
{
public:
    void sub_00633D80(int a1);
    bool sub_00636610();
    char m_pad00[0x44];
    unsigned char m_Field44; // +0x44
};

void Cls00633D80::sub_00633D80(int a1)
{
    sub_0063A650(a1);
    if (m_Field44) {
        ((Sub660*)(void*)((char*)this + 0x660))->sub_004C7070(a1);
    }
    if (!sub_00636610()) {
        return;
    }
    int esi = (int)this + 0x48;
    if (esi == 0) {
        return;
    }
    if (!((GlobalObj*)DAT_0082e2dc)->sub_004BF5D0(*(int*)DAT_0082e2e0)) {
        return;
    }
    int e = ((GlobalObj*)DAT_0082e2dc)->sub_004BF5D0(*(int*)DAT_0082e2e0) + 0x24;
    ((Sub24*)(void*)e)->sub_004CE530(a1, esi);
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_16 (0x0063AB90, 77 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Once, resolves the stored value into a handle and name, then runs the follow-up step when the handle is valid.
// ============================================================================
// bin: pc
// va: 0x0063AB90
// what: Once, resolves the stored value into a handle and name, then runs the follow-up step when the handle is valid.
// how: read
// tool: gemini-4 (high effort)
extern "C" const char DAT_0073E278[];
extern "C" int __cdecl sub_0049E030(int*);
extern "C" int __cdecl sub_0049B8C0(const char*);

class Class_0063AB90
{
public:
    char m_pad00[0xD0];
    int m_FieldD0;
};

class Class_0063AB90_2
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
    virtual void sub_0063AB90();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    char m_pad04[0x8];
    Class_0063AB90* m_Field0C;
    int m_Field10;
    int m_Field14;
    int m_Field18;
};

void Class_0063AB90_2::sub_0063AB90()
{
    if (m_Field0C->m_FieldD0 && !m_Field18) {
        int source = m_Field0C->m_FieldD0;
        m_Field18 = sub_0049E030(&source);
        m_Field14 = sub_0049B8C0(DAT_0073E278);
        if (m_Field18) {
            vfunc_17();
        }
    }
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_11 (0x0063ABE0, 101 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably sends an update built from the argument's lookups and this object's position to the attached handle when set.
// ============================================================================
// bin: pc
// va: 0x0063ABE0
// what: Probably sends an update built from the argument's lookups and this object's position to the attached handle when set.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0063ABE0.cpp --va 0x0063ABE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@ActiveBoatObject@@|vfunc_11@ActiveBoatObject@' --size 101

struct C426FE0 { unsigned char sub_00426FE0(); };
struct C426E50 { int sub_00426E50(int* p); };
struct C426DF0 { int sub_00426DF0(); };
struct Class_00636EF0 { int sub_00636EF0(); };

extern "C" int* __cdecl sub_00421DA0(int v);
extern "C" void __cdecl sub_0049DF70(int a1, int a2, int a3, int a4, int a5);

class Class_0063ABE0 {
  public:
    char m_pad00[0x18];
    volatile int m_Field18;
    void sub_0063ABE0(int a1);
};

void Class_0063ABE0::sub_0063ABE0(int a1) {
    if (m_Field18) {
        int v = (int)((C426FE0*)a1)->sub_00426FE0();
        if (v < 0) return;
        int* p = sub_00421DA0(v);
        if (p == 0) return;
        int buf[3];
        int t = ((Class_00636EF0*)this)->sub_00636EF0();
        sub_0049DF70(m_Field18, p[9], (((C426DF0*)a1)->sub_00426DF0()), (((C426E50*)a1)->sub_00426E50(buf)), t);
    }
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_12 (0x0063AC50, 112 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes source data and a temporary position record to an available manager.
// ============================================================================
// bin: pc
// va: 0x0063AC50
// what: Passes source data and a temporary position record to an available manager.
// how: read
// tool: claude-haiku
struct Unk_0063AC50 {
    unsigned unk00; /* off 0x0 */
    int unk04;      /* off 0x4 */
    int unk08;      /* off 0x8 */
};

struct Unk_0063AC50_2 {
    unsigned unk00; /* off 0x0 */
    int unk04;      /* off 0x4 */
    int unk08;      /* off 0x8 */
    int unk0C;      /* off 0xC */
    char pad_10[8]; /* off 0x10 */
};

struct Unk_0063AC50_3 {
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
};

extern "C" void *__cdecl sub_00421DA0(int arg0);
extern "C" void __cdecl sub_0049DF70(int arg0, int arg1, int arg2, int arg3, int arg4);

struct Unk_0063AC50_4 {
    int sub_00426BA0();
    int sub_00426C40(int *ptr);
};

struct Unk_0063AC50_5 {
    Unk_0063AC50 *sub_00636EF0();
};

class Class_0063AC50 {
  public:
    void sub_0063AC50(int arg0, int arg1);
    char m_pad00[0x18]; /* off 0x0 */
    int m_Field18;      // +0x18
};

void Class_0063AC50::sub_0063AC50(int arg0, int arg1) {
    if (m_Field18) {
        Unk_0063AC50_3 *ptr = (Unk_0063AC50_3 *)sub_00421DA0(0);
        if (ptr) {
            Unk_0063AC50 *ptr1 = ((Unk_0063AC50_5 *)this)->sub_00636EF0();
            Unk_0063AC50_2 value;
            value.unk00 = ptr1->unk00;
            value.unk04 = ptr1->unk04;
            value.unk08 = ptr1->unk08;
            sub_0049DF70(m_Field18, ptr->unk24, ((Unk_0063AC50_4 *)arg0)->sub_00426BA0(),
                         ((Unk_0063AC50_4 *)arg0)->sub_00426C40(&value.unk0C), (int)&value);
        }
    }
}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_13 (0x0063ACC0, 76 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards the three arguments and the current vector to the attached handle when one is set.
// ============================================================================
// bin: pc
// va: 0x0063ACC0
// what: Forwards the three arguments and the current vector to the attached handle when one is set.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_0063ACC0.cpp --va 0x0063ACC0 --bin pc --match 'vfunc_00@MultiController@audio@@|vfunc_00@MultiController@audio@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// origin-what: Passes the three values at +0x18 (through 0x220750) and its arguments to 0x86F00 of the object at +0x18, when there is one.
// origin-how: twin
// unit: same source as xb 0x0021CC30 (audio::MultiController::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" char DAT_007646B4[];
extern "C" int __cdecl sub_00636EF0(void);
extern "C" void __cdecl sub_0049DF70(int, int, int, int, int);

namespace audio {

class MultiController
{
public:
    virtual void vfunc_00(int a1, int a2, int a3);
    char m_pad04[0x14];
    int m_Field18; // +0x18
};

void MultiController::vfunc_00(int a1, int a2, int a3)
{
    if (m_Field18) {
        int* p = (int*)sub_00636EF0();
        int v[3];
        v[0] = p[0];
        v[1] = p[1];
        v[2] = p[2];
        sub_0049DF70(m_Field18, (int)DAT_007646B4, a1, a2, (int)v);
    }
}

}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_14 (0x0063AD10, 122 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards two properties and a scaled vector to an optional handler.
// ============================================================================
// bin: pc
// va: 0x0063AD10
// what: Forwards two properties and a scaled vector to an optional handler.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0063AD10.cpp --va 0x0063AD10 --bin pc --match sub_0063AD10@Root
struct Vec{volatile float x,y,z;Vec& operator*=(float f){x*=f;y*=f;z*=f;return *this;}};
extern "C" float DAT_0072F990;
extern "C" void sub_0049DF70(void*,int,void*,const Vec&,const Vec&);
struct Base{Vec sub_00426C40();void* sub_00426BA0();};
struct Root{char pad[0x18];void*p;void sub_0063AD10(Base*,int);};
void Root::sub_0063AD10(Base*a,int n){if(p){Vec v=a->sub_00426C40();v*=DAT_0072F990;sub_0049DF70(p,n,a->sub_00426BA0(),a->sub_00426C40(),v);}}

// ============================================================================
// [VERIFIED] ActiveBoatObject::vfunc_15 (0x0063AD90, 24 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0063AD90
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0063AD90.cpp --va 0x0063AD90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_15@ActiveBoatObject@@|vfunc_15@ActiveBoatObject@' --size 24

// Same machine code as ActiveWheeledVehicleObject::vfunc_15 (0x0021B8B0), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveBoatObject::vfunc_15 (0x0063AD90, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_0049DF90(int, int);

class ActiveBoatObject {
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
    virtual int vfunc_15(int a1);
    char m_pad04[0x14];
    int m_Field18; // +0x18
};

int ActiveBoatObject::vfunc_15(int a1) {
    int result;

    result = m_Field18;
    if (result) {
        result = sub_0049DF90(result, a1);
    }
    return result;
}

