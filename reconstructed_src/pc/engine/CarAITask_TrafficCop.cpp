// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CarAITask_TrafficCop.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_00 (0x00555560, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_TrafficCop::vfunc_00 (0x00555560, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824F2C[];

class CarAITask_TrafficCop
{
public:
    virtual void* vfunc_00();
};

void* CarAITask_TrafficCop::vfunc_00()
{
    return DAT_00824F2C;
}

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_32 (0x00555590, 120 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00555590
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00555590.cpp --va 0x00555590 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@CarAITask_TrafficCop@@|vfunc_32@CarAITask_TrafficCop@' --size 120

// unit: same source as xb 0x00146FB0 (CarAITask_TrafficCop::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// CarAITask_TrafficCop::vfunc_32 (0x00146FB0, 121 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    bool sub_00636510(int);
    int sub_00636650();
};

struct Unk_00555590_2 {
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
    char pad_28[0x70]; /* off 0x28 */
    int unk98;         /* off 0x98 */
};

extern "C" int DAT_007CE0B8;
extern "C" int __cdecl sub_004028C0(int, int);
extern "C" int __cdecl sub_00443A00(int);

class CarAITask_TrafficCop {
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
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    char m_pad24[0x4];
    int m_Field28; // +0x28
    int m_Field2C; // +0x2C
    char m_pad30[0x10];
    int m_Field40; // +0x40
};

void CarAITask_TrafficCop::vfunc_32() {
    Unk_00555590_2 *obj;
    int value;

    m_Field20 = 0;
    obj = (Unk_00555590_2 *)sub_00443A00(m_Field28);
    if (obj) {
        if (obj->unk98) {
            value = ((Object *)sub_00443A00(m_Field2C))->sub_00636650();
            if (value) {
                if (((Object *)value)->sub_00636510(0)) {
                    m_Field20 = DAT_007CE0B8;
                    if (sub_004028C0(m_Field40, 0)) {
                        obj->unk24 = m_Field40;
                        return;
                    }
                    m_Field40 = 0;
                }
            }
        }
    }
}

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_30 (0x00555610, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets state fields and copies a related value from a lookup chain, also storing a global timer value.
// ============================================================================
// bin: pc
// va: 0x00555610
// what: Resets state fields and copies a related value from a lookup chain, also storing a global timer value.
// tool: model not recorded
extern "C" void* DAT_00822af8;
extern "C" void* __cdecl sub_00443A00(int);

struct Mgr {
    void* sub_00636650();
    void* sub_00637370(int);
    void* sub_00574010();
    void* sub_004E8BE0();
    void* sub_005F4080();
};

struct Obj {
    char pad00[0x4c];
    int m4c;
};

struct Self {
    char pad00[0x2c];
    int m2c;
    char pad30[0x38 - 0x30];
    int m38;
    int m3c;
    char pad40[4];
    unsigned char m44;
    char pad45[3];
    int m48;
    int m4c;
};

extern "C" void __fastcall sub_00555610(Self* self, int unused)
{
    if (self->m38 != 6) {
        self->m38 = 0;
    }
    self->m44 = 0;
    self->m48 = 0;
    void* x = ((Mgr*)sub_00443A00((self->m2c)))->sub_00636650();
    void* y = ((Mgr*)x)->sub_00637370(0);
    if (y) {
        self->m4c = ((Obj*)(((Mgr*)y)->sub_00574010()))->m4c;
    } else {
        self->m4c = 0;
    }
    self->m3c = (int)((Mgr*)(((Mgr*)DAT_00822af8)->sub_004E8BE0()))->sub_005F4080();
}

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_31 (0x00555670, 48 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00555670
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00555670.cpp --va 0x00555670 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@CarAITask_TrafficCop@@|vfunc_31@CarAITask_TrafficCop@' --size 48

// Same machine code as CarAITask_TrafficCop::vfunc_31 (0x001470A0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_TrafficCop::vfunc_31 (0x00555670, 48 bytes)

struct Unk_00555670 {
    void sub_0054C210(int);
    char pad_00[0x24]; // +0x00
    int field_24;      // +0x24
};

extern "C" int __cdecl sub_00443A00(int);

class CarAITask_TrafficCop {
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
    char m_pad2C[0xC];
    int m_Field38; // +0x38
    char m_pad3C[0x8];
    bool m_Field44; // +0x44
};

void CarAITask_TrafficCop::vfunc_31() {
    Unk_00555670 *ptr;

    m_Field38 = 6;
    ptr = (Unk_00555670 *)sub_00443A00(m_Field28);
    if (ptr) {
        ptr->field_24 = 0;
        ptr->sub_0054C210(1);
    }
    m_Field44 = false;
}

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_33 (0x00555870, 1159 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Updates linked actors and control strength from motion, proximity, and state checks, selecting the nearer attachment when required.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00555870.cpp --va 0x00555870 --bin pc --match sub_00555870@Self
// bin: pc
// what: Updates linked actors and control strength from motion, proximity, and state checks, selecting the nearer attachment when required.
// va: 0x00555870
// tool: gpt-6.1-sol
// how: read

namespace math {struct Vector {float x,y,z;void set(float a,float b,float c){x=a;y=b;z=c;} float sub_006605D0();float sub_00401880();Vector operator-(const Vector& b)const {Vector r;r.z=z-b.z;r.y=y-b.y;r.x=x-b.x;return r;}};}
using math::Vector;
struct Object;struct Data;struct Actor;
struct Control {char pad[0x4c];float value;void sub_005020F0(int,int);};
struct Selector {void sub_00584840(int);};
struct Object {char pad[0xac];int type;char p1[0x2e8-0xb0];Selector select;Control* sub_00574010();};
struct State {char pad[0x38];float value;void sub_0054C210(int);};
struct Body {char pad[0x68];float value;char p1[12];unsigned char flags;void* sub_004DE6E0();};
struct Data {char pad[0x48];int field48;char p1[0xd0-0x4c];Body body;Vector* sub_00636EF0();Object* sub_00637370(int);};
struct Actor {char pad[0x10];int id;char p1[0x38-0x14];float value;char p2[0x54-0x3c];Vector forward;char p3[4];Vector pos;char p4[0x98-0x70];void* field98;
 void sub_0054C210(int);Data* sub_00636650();Actor* sub_005755D0();Vector* sub_00572E60();void sub_006381D0(Vector*,int);
};
extern "C" Actor* __cdecl sub_00443A00(int);
extern "C" Actor* DAT_00825A78;
extern "C" void __cdecl sub_006404A0(int);
extern "C" float __cdecl sub_005504A0(Actor*,Actor*,float,float);
extern "C" float DAT_0072F994,DAT_00746564,DAT_0073050C,DAT_00746614,DAT_00764000,DAT_0074660C,DAT_0073C520,DAT_007652E4,DAT_00764544;
struct Tick {char p[12];float dt;};
struct Self {char p[0x20];int field20;int field24;int ref28,ref2c,field30,state34,state38,mode3c,ref40,field44;float timer,value;
void sub_005556A0(int);void sub_00555870(Tick* tick);};
__forceinline float dot(const Vector&a,const Vector&b){return a.z*b.z+a.y*b.y+a.x*b.x;}
void Self::sub_00555870(Tick* tick){
 Actor* initial=sub_00443A00(ref28);
 if(initial && initial->field98){
 State* state=(State*)((char*)sub_00443A00(ref2c)->sub_00636650()+0x67c);
 if(timer>DAT_0072F994)timer-=tick->dt;
 else{
 Body* body=&sub_00443A00(ref2c)->sub_00636650()->body;
 if((body->flags&2) && (state38==2||state38==4) && body->value>DAT_00746564){
 Actor* player=DAT_00825A78->sub_005755D0();
 if(player){Data* pd=player->sub_00636650();void* other=body->sub_004DE6E0();if(&pd->field48==other){
 sub_006404A0(0x39);timer=5;
 }
 }
 }
 }
 if(state34!=state38)sub_005556A0(state34);
 Actor* actor=sub_00443A00(ref40);
 if(actor){
 Actor* partner=actor->sub_005755D0();
 bool flag=false;
 Vector delta,velocity,a,b,c,d;
 if(!partner){
 Vector& p=sub_00443A00(ref2c)->pos;delta.set(p.x-actor->pos.x,p.y-actor->pos.y,p.z-actor->pos.z);
 Vector* axis=actor->sub_00572E60();
 velocity=*sub_00443A00(ref2c)->sub_00636650()->sub_00636EF0();
 float speed=velocity.sub_006605D0();
 float distance=delta.sub_006605D0();
 if((dot(delta,sub_00443A00(ref2c)->forward)>DAT_0073050C && distance<DAT_00746614) ||
 (distance<DAT_00764000 && dot(velocity,*axis)<DAT_0072F994) ||
 distance<DAT_0074660C ||
 (speed>DAT_0072F994 && dot(velocity,sub_00443A00(ref2c)->forward)<DAT_0073C520))
 initial->sub_0054C210(1);
 if(state->value>DAT_007652E4)flag=true;
 }else{
 if(*(float*)((char*)partner->sub_00636650()+0x6b4)>DAT_00764544 && state->value>DAT_007652E4){
 initial->sub_0054C210(1);flag=true;
 }
 float strength;
 if(mode3c==0)strength=sub_005504A0(sub_00443A00(ref2c),partner,0.1f,0.7f);
 else if(mode3c==1)strength=sub_005504A0(sub_00443A00(ref2c),partner,0.4f,1.0f);
 else strength=sub_005504A0(sub_00443A00(ref2c),partner,1.0f,1.0f);
 Data* data=sub_00443A00(ref2c)->sub_00636650();
 Object* obj=data->sub_00637370(0);
 if(obj)obj->sub_00574010()->value=strength;
 }
 if(flag){
 initial->sub_0054C210(1);
 Data* data=sub_00443A00(ref2c)->sub_00636650();
 Object* obj=data->sub_00637370(0);
 if(obj){
 Control* ctl=obj->sub_00574010();
 ctl->sub_005020F0(actor->id,1);
 sub_00443A00(ref2c)->sub_006381D0(&delta,0);
 sub_00443A00(ref2c)->sub_006381D0(&a,1);
 velocity=actor->pos;
 b.x=delta.x-velocity.x;b.y=delta.y-velocity.y;b.z=delta.z-velocity.z;c.x=a.x-velocity.x;c.y=a.y-velocity.y;c.z=a.z-velocity.z;
 int choice=0;
 float dist=b.sub_00401880();
 if(c.sub_00401880()<dist)choice=1;
 if(obj->type>=4)choice=1-choice;
 obj->select.sub_00584840(choice);
 ctl->value=value;
 field20=0;
 }
 }
 }
 }
}

