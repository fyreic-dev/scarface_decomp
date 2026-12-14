// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CarAITask_Enemy.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CarAITask_Enemy::vfunc_32 (0x00554AE0, 46 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets a field to a global constant when a lookup chain on the object yields a value, otherwise to zero.
// ============================================================================
// bin: pc
// va: 0x00554AE0
// what: Sets a field to a global constant when a lookup chain on the object yields a value, otherwise to zero.
// tool: claude-haiku
extern "C" int DAT_007CE0C0;
extern "C" int __cdecl sub_00443A00(int);

struct C {
    int sub_00636650();
    int sub_00637370(int a);
};

class Class_00554AE0
{
public:
    void sub_00554AE0();
    char m_pad00[0x20];
    int m_Field20;
    char m_pad24[0x8];
    int m_Field2C;
};

void Class_00554AE0::sub_00554AE0()
{
    int a = sub_00443A00(m_Field2C);
    int b = ((C*)a)->sub_00636650();
    int t = ((C*)b)->sub_00637370(0);
    m_Field20 = (t != 0) ? DAT_007CE0C0 : 0;
}

// ============================================================================
// [VERIFIED] CarAITask_Enemy::vfunc_30 (0x00554B10, 116 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies resolved references and stored parameters into a target object, clamps one scalar to a minimum and clears a pending flag.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00554B10.cpp --va 0x00554B10 --bin pc --match sub_00554B10@Class_00554B10
// bin: pc
// what: Copies resolved references and stored parameters into a target object, clamps one scalar to a minimum and clears a pending flag.
// va: 0x00554B10
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_00763FFC;
struct Target {
char p[0x10];int v10;char p14[0x10];int v24,v28;char p2c[0xf4];float v120,v124;
void sub_0054C020(int);
void set(float a,float b){if(a<DAT_00763FFC)a=DAT_00763FFC;v120=a;v124=b;}
};
extern "C" Target* __cdecl sub_00443A00(int);
struct Class_00554B10 {
char p[0x28];int v28;char p2c[0x14];int v40,v44;float v48,v4c;int v50;char p54[0x2b];bool v7f;
void sub_00554B10();
};
void Class_00554B10::sub_00554B10(){
Target* p=sub_00443A00(v28);
int t;
if(sub_00443A00(v50))t=sub_00443A00(v50)->v10;else t=0;
p->v24=t;
p->sub_0054C020(v44);
p->v28=v40;
p->set(v48,v4c);
v7f=false;
}

// ============================================================================
// [VERIFIED] CarAITask_Enemy::vfunc_31 (0x00554B90, 40 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00554B90
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00554B90.cpp --va 0x00554B90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@CarAITask_Enemy@@|vfunc_31@CarAITask_Enemy@' --size 40

// Same machine code as CarAITask_Enemy::vfunc_31 (0x00146590), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_Enemy::vfunc_31 (0x00554B90, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_0054C210(int);
};

extern "C" int __cdecl sub_00443A00(int);

class CarAITask_Enemy {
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
    char m_pad04[0x24];
    int m_Field28; // +0x28
    char m_pad2C[0x48];
    int m_Field74; // +0x74
    char m_pad78[0x8];
    bool m_Field80; // +0x80
};

void CarAITask_Enemy::vfunc_31() {
    int value;

    m_Field74 = 8;
    m_Field80 = false;
    value = sub_00443A00(m_Field28);
    if (value) {
        ((Object *)value)->sub_0054C210(1);
    }
}

// ============================================================================
// [VERIFIED] CarAITask_Enemy::vfunc_33 (0x00555190, 164 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00555190
// tool: Claude Opus 5.5

// sub_00555190 (PC 0x00555190, 164 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Target
{
    char m_pad00[0x98];
    int m_Field98; // +0x98
};

struct Object
{
    void sub_00636650();
};

extern "C" Target* __cdecl sub_00443A00(int);

class Class_00555190
{
public:
    void sub_00555190(int a1);
    void sub_00554BC0(int);
    void sub_00554FE0(int);
    void sub_005550F0(int);
    void sub_00555140(int);
    char m_pad00[0x28];
    int m_Field28; // +0x28
    int m_Field2C; // +0x2C
    char m_pad30[0x44];
    int m_Field74; // +0x74
    int m_Field78; // +0x78
    char m_pad7C[0x4];
    bool m_Field80; // +0x80
};

void Class_00555190::sub_00555190(int a1)
{
    Target* t = sub_00443A00(m_Field28);
    if (!t || !t->m_Field98)
        return;
    ((Object*)sub_00443A00(m_Field2C))->sub_00636650();
    int mode = m_Field78;
    if (m_Field80)
        mode = 1;
    if (mode != m_Field74)
        sub_00554BC0(mode);
    switch (m_Field74) {
    case 3:
        sub_00554FE0(a1);
        return;
    case 4:
    case 5:
        goto done;
    case 6:
        sub_005550F0(a1);
        return;
    case 7:
        sub_00555140(a1);
        return;
    }
done:
    ;
}

// ============================================================================
// [VERIFIED] CarAITask_Enemy::vfunc_34 (0x00555240, 70 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Enemy car task: resets its targets and settings to defaults and clears the vehicle's current order.
// ============================================================================
// bin: pc
// va: 0x00555240
// what: Enemy car task: resets its targets and settings to defaults and clears the vehicle's current order.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00555240.cpp --va 0x00555240 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_34@CarAITask_Enemy@@|vfunc_34@CarAITask_Enemy@' --size 70

extern "C" int __cdecl sub_00443A00(int);

class Mgr_00555240 {
  public:
    void sub_0054C020(int);
};

class Class_00555240 {
  public:
    void sub_00555240();
    void sub_00554DF0(int);
    char m_pad00[0x28];
    int m_Field28; // +0x28
    char m_pad2C[0x18];
    int m_Field44; // +0x44
    char m_pad48[0x1C];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
    char m_pad6C[0xC];
    int m_Field78;  // +0x78
    bool m_Field7C; // +0x7C
    char m_pad7D[0x1];
    bool m_Field7E; // +0x7E
};

void Class_00555240::sub_00555240() {
    int result;
    int value;

    m_Field64 = -1;
    m_Field68 = -1;
    value = m_Field28;
    m_Field78 = 1;
    m_Field7C = false;
    m_Field7E = true;
    m_Field44 = 0;
    result = sub_00443A00(value);
    if (result) {
        ((Mgr_00555240 *)result)->sub_0054C020(0);
    }
    sub_00554DF0(0);
}

// ============================================================================
// [VERIFIED] CarAITask_Enemy::vfunc_00 (0x00555370, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_Enemy::vfunc_00 (0x00555370, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824F84[];

class CarAITask_Enemy
{
public:
    virtual void* vfunc_00();
};

void* CarAITask_Enemy::vfunc_00()
{
    return DAT_00824F84;
}

