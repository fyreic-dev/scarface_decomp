// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_Cower.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_Cower::vfunc_45 (0x00534A50, 113 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: AITask_Cower: once the timer at +0x5C passes 3000 ms, true if the ped says so, 0x0050F040 says so or 0x004207F0 rejects the ped's value at +0xB8, else whether t
// ============================================================================
// bin: pc
// va: 0x00534A50
// verify: --match ?vfunc_45@AITask_Cower@@
// what: AITask_Cower: once the timer at +0x5C passes 3000 ms, true if the ped says so, 0x0050F040 says so or 0x004207F0 rejects the ped's value at +0xB8, else whether the stimulus kind is 10.
// tool: Claude Opus 5.5 (compiler study cs3: the kept bool)

bool __cdecl sub_004207F0(int a1);

struct Class_00534A50_Info
{
    char m_Pad00[0xB8];
    int m_FieldB8;
    int GetFieldB8() const { return m_FieldB8; }
};

struct Class_00534A50_Ped
{
    bool sub_00573200();
    Class_00534A50_Info* sub_005731C0();
};

struct Class_00534A50_Timer
{
    bool sub_005292E0(int ms);
};

struct Class_00534A50_State
{
    char m_Pad00[3];
    unsigned char m_Kind : 4;
    int GetKind() const { return m_Kind; }
};

struct Class_00534A50_Stimulus
{
    Class_00534A50_State* sub_0051EBA0();
};

class AITask_Cower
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
    virtual bool vfunc_45();
    Class_00534A50_Ped* sub_0050D6B0();
    bool sub_0050F040();
    char m_Pad04[0x58];
    Class_00534A50_Timer m_Field5C;
    char m_Pad5D[7];
    Class_00534A50_Stimulus m_Field64;
};

bool AITask_Cower::vfunc_45()
{
    bool result = false;
    Class_00534A50_Ped* ped = sub_0050D6B0();
    if (m_Field5C.sub_005292E0(3000)) {
        if (ped->sub_00573200() || sub_0050F040() || !sub_004207F0(ped->sub_005731C0()->GetFieldB8()))
            result = true;
        else
            result = m_Field64.sub_0051EBA0()->m_Kind == 10;
    }
    return result;
}

// ============================================================================
// [VERIFIED] AITask_Cower::vfunc_47 (0x00534AD0, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_Cower" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00534AD0.cpp --va 0x00534AD0 --bin pc --size 101 --match 'vfunc_47@AITask_Cower@@|vfunc_47@AITask_Cower@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00534AD0
// what: Returns the id 0x4920B0 gives for "gAITW_Cower" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x001278D0 (AITask_Cower::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_Cower::vfunc_47 (0x001278D0, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_Cower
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
    virtual int vfunc_47();
};

// C++ linkage: it may throw, so the PC build guards the first call with an exception frame.
int __cdecl sub_004920B0(const char* name, int a2);

int AITask_Cower::vfunc_47()
{
    static int id = sub_004920B0("gAITW_Cower", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_Cower::vfunc_00 (0x00534B90, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_Cower::vfunc_00 (0x00127960), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_Cower::vfunc_00 (0x00534B90, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00501300();
    int sub_0050D6C0();
};

class AITask_Cower
{
public:
    virtual void vfunc_00(int a1);
};

void AITask_Cower::vfunc_00(int a1)
{
    ((Object*)((Object*)(int)this + -88)->sub_0050D6C0())->sub_00501300();
}

// ============================================================================
// [VERIFIED] AITask_Cower::vfunc_49 (0x00534BB0, 153 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Registers embedded state, records the current clock, and sends a named event when a queried state byte equals 2.
// ============================================================================
// bin: pc
// va: 0x00534BB0
// what: Registers embedded state, records the current clock, and sends a named event when a queried state byte equals 2.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00534BB0.cpp --va 0x00534BB0 --bin pc --match sub_00534BB0

extern "C" char DAT_00712E08[];
extern "C" char DAT_0073ECC8[];
extern "C" void* DAT_0080AC04;
extern "C" void __cdecl sub_00511EC0(void* p) throw(...);
extern "C" void __cdecl sub_0049BA80(void* obj, char* tag) throw(...);
class Mem_00571F50 { public: void sub_00571F50(); };
class Mem_0050D6B0;
class Mem_0051EBA0 { public: unsigned char* sub_0051EBA0(); };
struct Class_0041A6E0{char pad[0x2c]; Class_0041A6E0(char*tag){sub_0049BA80(this,tag);} ~Class_0041A6E0();};
class Self
{
public:
    void sub_00534BB0();
 unsigned char* set(int x){m_FieldC8=x;return ((Mem_0051EBA0*)&m_Field64)->sub_0051EBA0();}
    unsigned char* sub_0050D6B0(void* p);
    char m_pad00[0x54];
    char m_pad54[0x10];
    int m_Field64;
    char m_pad68[0x60];
    int m_FieldC8;
};
void Self::sub_00534BB0()
{
    sub_00511EC0(this ? (char*)this + 0x54 : 0);
    char* g = (char*)DAT_0080AC04;
    unsigned char* r=set(*(int*)(g+0x2c));
    if (r[1] == 2) {
        Class_0041A6E0 loc(DAT_0073ECC8);
        unsigned char* q = this->sub_0050D6B0(&loc);
        ((Mem_00571F50*)q)->sub_00571F50();
    }
}

// ============================================================================
// [VERIFIED] AITask_Cower::vfunc_02 (0x00535220, 207 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the global object's location when within a squared-distance threshold, otherwise the local position minus 20 times its direction.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00535220.cpp --va 0x00535220 --bin pc --match sub_00535220@Root
// bin: pc
// what: Returns the global object's location when within a squared-distance threshold, otherwise the local position minus 20 times its direction.
// va: 0x00535220
// tool: claude-haiku
// how: read

extern "C" float DAT_0073CD80;
struct Vec {float x,y,z;Vec(){}Vec(float a,float b,float c):x(a),y(b),z(c){}
 Vec operator-(const Vec&v)const{return Vec(x-v.x,y-v.y,z-v.z);}
 Vec operator+(const Vec&v)const{return Vec(x+v.x,y+v.y,z+v.z);}
 Vec operator*(float f)const{return Vec(x*f,y*f,z*f);}
 float sq()const{return (z*z+x*x)+y*y;}
};
struct Obj {char pad[16];int id;char pad14[64];Vec dir;int pad60;Vec pos;};
extern "C" Obj*DAT_00825A78;
struct Result {int id;Vec pos;int flag;Result(int x):id(x),flag(0){sub_004015D0();}Result(const Vec&v):id(0),pos(v),flag(0){}void sub_004015D0();};
struct Base {Obj*sub_0050D6B0();};
struct Root {Result sub_00535220();};
Result Root::sub_00535220() {
 Obj*p=((Base*)((char*)this-84))->sub_0050D6B0();
 Vec d=DAT_00825A78->pos-p->pos;
 if(d.sq()<DAT_0073CD80)return Result(DAT_00825A78->id);
 return Result(p->dir*-20.0f+p->pos);
}

// ============================================================================
// [VERIFIED] AITask_Cower::vfunc_48 (0x00535380, 258 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Selects a type using status checks, builds the corresponding value, and creates a record linking it to this object's base with code 2.
// ============================================================================
// bin: pc
// va: 0x00535380
// what: Selects a type using status checks, builds the corresponding value, and creates a record linking it to this object's base with code 2.
// tool: floor-recovery
// how: read

extern "C" char DAT_00743FA0[],DAT_00743F88[];
int __cdecl sub_004920B0(const char*,int);
struct State {
 int sub_00529DD0(void*,int);
 int sub_00529710(int);
 void sub_005296A0(int,int,int);
};
struct Child { bool sub_00573200(); };
struct Base { char p[1]; };
struct Obj : Base {
 char pad[0x57];
 Base base;
 Child* sub_0050D6B0();
 bool sub_0050F040();
 int sub_00534B40(State*,int);
 int sub_005351A0(State*,int);
 void sub_00535380(State*);
};
void Obj::sub_00535380(State* state) {
 static int DAT_00824B5C=sub_004920B0(DAT_00743FA0,0);
 static int DAT_00824B58=sub_004920B0(DAT_00743F88,0);
 int type=DAT_00824B5C;
 if(sub_0050D6B0()->sub_00573200() || sub_0050F040()) type=DAT_00824B58;
 int value;
 if(sub_0050F040()) value=sub_00534B40(state,type);
 else value=sub_005351A0(state,type);
 Base* b=this?&base:0;
 int key=state->sub_00529710(state->sub_00529DD0(b,0));
 state->sub_005296A0(value,key,2);
}

// ============================================================================
// [VERIFIED] AITask_Cower::vfunc_00 (0x00535700, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_Cower::vfunc_00 (0x00535700, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824298[];

class AITask_Cower
{
public:
    virtual void* vfunc_00();
};

void* AITask_Cower::vfunc_00()
{
    return DAT_00824298;
}

