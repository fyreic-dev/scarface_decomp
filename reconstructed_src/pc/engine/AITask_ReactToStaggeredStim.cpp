// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_ReactToStaggeredStim.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStim::vfunc_37 (0x00512430, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToStaggeredStim::vfunc_37 (0x00512430, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0050EE20(void);

class AITask_ReactToStaggeredStim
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
};

void AITask_ReactToStaggeredStim::vfunc_37()
{
    sub_0050EE20();
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStim::vfunc_39 (0x00512440, 122 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// AITask_ReactToStaggeredStim::vfunc_39 (PC 0x00512440, 122 bytes)
// The PC build keeps an exception frame alive around a 4-byte temporary that is
// built from a string (init 0x00668440) and destroyed (dtor 0x005E1BB0) before
// the flag at +0x4C is cleared.

// 4-byte object built from a C string; it has a real destructor.
// The inline constructor forwards to sub_00668440; the destructor is at 0x005E1BB0.
struct NameKey
{
    NameKey(const char* text) { sub_00668440(text); }
    ~NameKey();                          // sub_005E1BB0
    void sub_00668440(const char* text);
    int m_Value;
};

struct Object
{
    void sub_00576FC0();
};

extern "C" char DAT_0073FB58[];
extern "C" int DAT_007CF5B0;
extern "C" void __cdecl sub_0050EE20(void);

class AITask_ReactToStaggeredStim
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
    Object* sub_0050D6B0(const NameKey& name, int a2, int a3);
    char m_pad04[0x48];
    bool m_Field4C; // +0x4C
};

void AITask_ReactToStaggeredStim::vfunc_39()
{
    sub_0050EE20();
    if (m_Field4C) {
        sub_0050D6B0(NameKey(DAT_0073FB58), DAT_007CF5B0, 0)->sub_00576FC0();
        m_Field4C = false;
    }
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStim::vfunc_41 (0x00512700, 261 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets actor state, submits a cached target record, and updates the engine when the target fails a direction check.
// ============================================================================
// bin: pc
// va: 0x00512700
// what: Resets actor state, submits a cached target record, and updates the engine when the target fails a direction check.
// tool: gpt-6.1-sol
// how: read

struct Vec{float x,y,z;};
struct Info{int data[9];};
struct Mid {int a;Vec position;int dirty;void sub_004015D0();};
struct MidHolder{char pad[16];Mid mid;};
struct State {void sub_0050B3F0();MidHolder* sub_0050B3B0();};
struct Engine {char pad[1004];State state;void sub_004FB550(Mid*,int);};
struct Setter{void sub_0051EB30(int,const Info&);};
struct Actor {char pad[620];Setter setter;char pad26d[431];int id;Engine* sub_00574010();};
struct Other{char pad[1394];bool flag;};
struct Ray {Vec origin,direction;void sub_004014A0(Actor*);};
extern "C" float __cdecl sub_005709E0();
extern "C" Info* __cdecl sub_00571310(Info*,Mid*,float);
extern "C" float __cdecl sub_0040AF70();
extern "C" int* __cdecl sub_0041EB80();
extern "C" float* __cdecl sub_0050F090(float*,float);
extern "C" bool __cdecl sub_0050EE50(const Ray*,const Vec*,float,int);
struct Self {Actor* sub_0050D6B0();Other* sub_0050D6C0();void sub_0050EDE0();void sub_00512700();};
void Self::sub_00512700() {
 union {Info info;Ray ray;} storage;
 State* state=&sub_0050D6B0()->sub_00574010()->state;
 state->sub_0050B3F0();
 sub_0050D6C0()->flag=true;
 Engine* engine=sub_0050D6B0()->sub_00574010();
 Mid* mid=&state->sub_0050B3B0()->mid;
 Actor* actor=sub_0050D6B0();
 actor->setter.sub_0051EB30(4,*sub_00571310(&storage.info,mid,sub_005709E0()));
 float angle=sub_0040AF70();
 int id=sub_0050D6B0()->id;
 bool same=id==*sub_0041EB80();
 storage.ray.sub_004014A0(sub_0050D6B0());
 if(mid->dirty || mid->a)mid->sub_004015D0();
 float value;
 if(!sub_0050EE50(&storage.ray,&mid->position,*sub_0050F090(&value,angle),0)) {
  if(!same)sub_0050EDE0();
  engine->sub_004FB550(mid,1);
 }
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStim::vfunc_00 (0x00512840, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToStaggeredStim::vfunc_00 (0x00512840, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082410C[];

class AITask_ReactToStaggeredStim
{
public:
    virtual void* vfunc_00();
};

void* AITask_ReactToStaggeredStim::vfunc_00()
{
    return DAT_0082410C;
}

// ============================================================================
// [VERIFIED] AITask_ReactToStaggeredStim::vfunc_01 (0x00512850, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_ReactToStaggeredStim::vfunc_01 (0x00512850, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00512870(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_ReactToStaggeredStim
{
public:
    virtual void vfunc_00();
    virtual AITask_ReactToStaggeredStim* vfunc_01(int a1);
};

AITask_ReactToStaggeredStim* AITask_ReactToStaggeredStim::vfunc_01(int a1)
{
    sub_00512870();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

