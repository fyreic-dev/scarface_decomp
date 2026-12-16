// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_ReactToVisibleGun.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_ReactToVisibleGun::vfunc_02 (0x00534870, 20 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_ReactToVisibleGun::vfunc_02 (Proto 0x0010BD00), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToVisibleGun::vfunc_02 (Proto 0x00534870, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0050C430(int);
};

class AITask_ReactToVisibleGun
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02(int a1);
};

int AITask_ReactToVisibleGun::vfunc_02(int a1)
{
    ((Object*)(int)this + 12)->sub_0050C430(a1);
    return a1;
}

// ============================================================================
// [VERIFIED] AITask_ReactToVisibleGun::vfunc_49 (0x00534890, 56 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00534890
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00534890.cpp --va 0x00534890 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_49@AITask_ReactToVisibleGun@@|vfunc_49@AITask_ReactToVisibleGun@' --size 56

// unit: byte twin of xb 0x001276E0 (AITask_ReactToVisibleGun::vfunc_49): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// AITask_ReactToVisibleGun::vfunc_49 (0x001276E0, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct FieldC4 {
    void sub_00401460(int, int);
};

extern "C" char sub_00015F90[];
extern "C" void __cdecl sub_00511EC0(int);

class AITask_ReactToVisibleGun {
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
    char m_pad04[0x50];
    int m_Field54; // +0x54
    char m_pad58[0x58];
    int m_FieldB0; // +0xB0
    char m_padB4[0x10];
    FieldC4 m_FieldC4; // +0xC4
};

void AITask_ReactToVisibleGun::vfunc_49() {
    int value;

    if (this) {
        value = (int)(&m_Field54);
    } else {
        value = 0;
    }
    sub_00511EC0(value);
    m_FieldC4.sub_00401460(30000, (int)sub_00015F90);
    m_FieldB0 = 2;
}

// ============================================================================
// [VERIFIED] AITask_ReactToVisibleGun::vfunc_50 (0x005348D0, 35 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005348D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005348D0.cpp --va 0x005348D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_50@AITask_ReactToVisibleGun@@|vfunc_50@AITask_ReactToVisibleGun@' --size 35

// Same machine code as AITask_ReactToVisibleGun::vfunc_47 (Proto 0x0010BD60), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToVisibleGun::vfunc_50 (Proto 0x005348D0, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00511EE0(int);

class AITask_ReactToVisibleGun {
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
    char m_pad04[0x50];
    int m_Field54; // +0x54
    char m_pad58[0x58];
    int m_FieldB0; // +0xB0
};

void AITask_ReactToVisibleGun::vfunc_50() {
    int value;

    if (this) {
        value = (int)(&m_Field54);
    } else {
        value = 0;
    }
    sub_00511EE0(value);
    m_FieldB0 = 0;
}

// ============================================================================
// [VERIFIED] AITask_ReactToVisibleGun::vfunc_45 (0x00534E60, 103 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true when a state flag is set, a counter is below six and two queries pass, then marks a flag.
// ============================================================================
// bin: pc
// va: 0x00534E60
// what: Returns true when a state flag is set, a counter is below six and two queries pass, then marks a flag.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_00743EC8[];

class Obj_00534E60
{
public:
    bool sub_00401220();
    bool sub_005292E0(int a);
    bool sub_005747B0(int a);
};

class Class_00534E60
{
public:
    bool sub_00534E60();
    int sub_0050D6B0();
    bool sub_0050F040();
    char m_pad00[0x58];
    int m_Field58; // +0x58
    char m_pad5C[0x54];
    int m_FieldB0; // +0xB0
    char m_padB4[0x10];
    int m_FieldC4; // +0xC4
};

bool Class_00534E60::sub_00534E60()
{
    bool r = false;
    int p = sub_0050D6B0();
    if (((Obj_00534E60*)&m_FieldC4)->sub_00401220()) {
        if (!sub_0050F040()) {
            if (*(int*)(p + 0xac) < 6) {
                if (((Obj_00534E60*)&m_Field58)->sub_005292E0(0xbb8)) {
                    if (((Obj_00534E60*)p)->sub_005747B0((int)DAT_00743EC8)) {
                        r = true;
                        m_FieldB0 = 1;
                    }
                }
            }
        }
    }
    return r;
}

// ============================================================================
// [VERIFIED] AITask_ReactToVisibleGun::vfunc_48 (0x00534ED0, 253 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds combined dialogue and stimulus actions using stimulus code 29 and a randomized value, then wraps them with member-provided data.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00534ED0.cpp --va 0x00534ED0 --bin pc --match sub_00534ED0@Self
// bin: pc
// what: Builds combined dialogue and stimulus actions using stimulus code 29 and a randomized value, then wraps them with member-provided data.
// va: 0x00534ED0
// tool: floor-recovery
// how: read

extern "C" char DAT_00743EC8[];
extern "C" int __cdecl sub_00511610(int,float);
extern "C" float __cdecl sub_005709E0();
struct Class_006EBBD0 { int a,b,c; void sub_006EBBD0(); ~Class_006EBBD0(){sub_006EBBD0();} };
struct Package { Class_006EBBD0 first; int flag; Class_006EBBD0 second; int a,b,c,d; };
extern "C" Package __cdecl sub_0049BBA0(const char*);
struct Value { int a,b,c,d,e; };
struct Arg {
 int sub_005299A0(const Package&,int);
 int sub_00529C70(int,int,int);
 int sub_00529BE0(int,int);
 int sub_00529600(int,int);
 int sub_00529F10(const Value&,float,int);
};
struct Info { int a,b,c,d,e; };
struct Part { int sub_0050C1F0(); Value sub_0050C430(); };
struct Self { char pad[96]; Part part; Info* sub_0050D6B0(); int sub_00534ED0(Arg*); };
int Self::sub_00534ED0(Arg* arg) {
 int initial=sub_00511610(1000,0.5f);
 Package p=sub_0049BBA0(DAT_00743EC8);
 p.d=1;
 int first=arg->sub_005299A0(p,0);
 int info=sub_0050D6B0()->e;
 int value=arg->sub_00529600(first,arg->sub_00529BE0(initial,arg->sub_00529C70(info,part.sub_0050C1F0(),29)));
 const Value& vec=part.sub_0050C430();
 return arg->sub_00529F10(vec,sub_005709E0(),value);
}

// ============================================================================
// [VERIFIED] AITask_ReactToVisibleGun::vfunc_00 (0x00535860, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToVisibleGun::vfunc_00 (0x00535860, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824240[];

class AITask_ReactToVisibleGun
{
public:
    virtual void* vfunc_00();
};

void* AITask_ReactToVisibleGun::vfunc_00()
{
    return DAT_00824240;
}

// ============================================================================
// [VERIFIED] AITask_ReactToVisibleGun::vfunc_03 (0x00535870, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToVisibleGun::vfunc_03 (0x00535870, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0074435C;

class AITask_ReactToVisibleGun
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float vfunc_03();
};

float AITask_ReactToVisibleGun::vfunc_03()
{
    return DAT_0074435C;
}

// ============================================================================
// [VERIFIED] AITask_ReactToVisibleGun::vfunc_01 (0x00535880, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToVisibleGun::vfunc_01 (0x00535880, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005358A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_ReactToVisibleGun
{
public:
    virtual void vfunc_00();
    virtual AITask_ReactToVisibleGun* vfunc_01(int a1);
};

AITask_ReactToVisibleGun* AITask_ReactToVisibleGun::vfunc_01(int a1)
{
    sub_005358A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

