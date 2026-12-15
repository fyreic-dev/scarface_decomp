// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ActiveVehicleObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ActiveVehicleObject::vfunc_08 (0x006364F0, 27 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards a stored value and a field to a sub-object's routine, if the field is set.
// ============================================================================
// bin: pc
// va: 0x006364F0
// what: Forwards a stored value and a field to a sub-object's routine, if the field is set.
// tool: claude-haiku
struct Inner {
    void sub_004D33F0(int, unsigned short);
};

class Class_006364F0
{
public:
    void sub_006364F0();
    char m_pad00[0xC];
    int m_Field0C;
};

void Class_006364F0::sub_006364F0()
{
    if (m_Field0C) {
        ((Inner*)(void*)((char*)this + 0x48))->sub_004D33F0(m_Field0C + 0x40, *(unsigned short*)(m_Field0C + 0x20));
    }
}

// ============================================================================
// [VERIFIED] ActiveVehicleObject::vfunc_00 (0x00639CC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveVehicleObject::vfunc_00 (0x00639CC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00638AB0(void);
extern "C" void __cdecl sub_0043CE70(int);

class ActiveVehicleObject
{
public:
    virtual ActiveVehicleObject* vfunc_00(int a1);
};

ActiveVehicleObject* ActiveVehicleObject::vfunc_00(int a1)
{
    sub_00638AB0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ActiveVehicleObject::vfunc_09 (0x00639CE0, 222 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00639CE0
// verify: --match 'vfunc_09@ActiveVehicleObject@'
// what: ActiveVehicleObject's create internal state: with a template, drops any old sound player and
// what: locomotion; when the art and physics templates exist, assigns the locomotion, creates the engine, assigns the sound and resets.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
}

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle
void __cdecl sub_0049AEC0(void* soundPlayer);                   // destroy a sound player

class Class_0043C710_and_0043C730
{
public:
    Class_0043C710_and_0043C730(int heap);
    ~Class_0043C710_and_0043C730();
    int m_Field00;
};

class DataBroker
{
public:
    static DataBroker* __cdecl sub_00430570();                  // the instance
    void sub_00431110(int key, float value, int a3 = 0);        // post a float
};

// A script-object pointer: a handle looked up at every use.
template <class T> class Class_ScriptPointer
{
public:
    operator T*() const { return (T*)sub_00443A00(m_Handle); }
    T* operator->() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class ActiveVehicleObject;
class Class_VehicleEngine;

class VehicleObject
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
    virtual void vfunc_17(bool visible);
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
    virtual void vfunc_30(const math::Vector& direction);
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
    virtual bool vfunc_46();
    const math::Vector& GetDirection() const { return m_Direction; }
    char m_Pad04[0x50];
    math::Vector m_Direction;   // +0x54: the third row
};

class StatePropObject
{
public:
    void sub_0060AA40();        // reset
};

class Class_ZoneMesh
{
public:
    void sub_0062C640(Class_VehicleEngine& engine);
};

class Class_BehaviourTemplate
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
    virtual void vfunc_31(ActiveVehicleObject* vehicle);
};

class Class_ArtTemplate
{
public:
    char m_Pad00[0xE4];
    Class_ScriptPointer<Class_BehaviourTemplate> m_Behaviours[5];   // +0xE4
    Class_ScriptPointer<Class_ZoneMesh> m_ZoneMesh;                 // +0xF8
};

class Class_PhysicsTemplate;

class VehicleTemplate
{
public:
    char m_Pad00[0x90];
    Class_ScriptPointer<Class_ArtTemplate> m_Art;           // +0x90
    Class_ScriptPointer<Class_PhysicsTemplate> m_Physics;   // +0x94
};

class Class_Locomotion
{
public:
    virtual ~Class_Locomotion();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();        // reset
};

class Class_BehaviourCollection
{
public:
    void sub_004D0390();        // init
    void sub_004D03C0();        // reset
    char m_Pad00[0x10];
};

// The vehicle's engine object (at +0x48).
class Class_VehicleEngine
{
public:
    void sub_004D1680(VehicleObject* vehicle);     // set the game object
    void sub_004D61D0();                            // create
    bool sub_004D07F0();                            // has a renderable
    void sub_004D0860(int room);                    // set the room index
    void sub_004D61E0();                            // reset
    float sub_004D0AB0();                           // current health
    void SetLocomotion(Class_Locomotion* locomotion) { m_Locomotion = locomotion; }
    bool IsPlayerControlled() const { return m_PlayerControlled; }
    int m_Field000;
    char m_Pad004[0x2A4];
    Class_Locomotion* m_Locomotion; // +0x2A8
    char m_Pad2AC[0x30E];
    bool m_PlayerControlled;        // +0x5BA
    char m_Pad5BB[0x19];
};

class ActiveVehicleObject
{
public:
    virtual ~ActiveVehicleObject();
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
    void sub_00638C60();        // create the engine
    void sub_00636E00();        // destroy the engine
    void sub_00637420();        // stop the vehicle fire
    bool IsPlayerControlled() const
    {
        if (m_EngineCreated) {
            return m_Engine.IsPlayerControlled();
        }
        return false;
    }
    float CurrentHealth()
    {
        if (m_EngineCreated) {
            return m_Engine.sub_004D0AB0();
        }
        return 1.0f;    // the initial health; folded away here, so its value is not in these bytes
    }
    void UpdateHUDHealth()
    {
        if (IsPlayerControlled()) {
            DataBroker::sub_00430570()->sub_00431110(0x27, CurrentHealth());
        }
    }
    unsigned int m_LastDamager;                             // +0x004
    Class_ScriptPointer<VehicleObject> m_Vehicle;           // +0x008
    VehicleTemplate* m_Template;                            // +0x00C
    Class_Locomotion* m_Locomotion;                         // +0x010
    int m_SoundCollisionType;                               // +0x014
    void* m_SoundPlayer;                                    // +0x018
    void* m_CutSceneLocomotion;                             // +0x01C
    Class_ScriptPointer<StatePropObject> m_PlugIns[4];      // +0x020
    Class_BehaviourCollection m_Behaviours;                 // +0x030
    void* m_PlayerIntention;                                // +0x040
    bool m_EngineCreated;                                   // +0x044
    Class_VehicleEngine m_Engine;                           // +0x048
    int m_PhysicsLOD;                                       // +0x61C
    float m_StoppedTimer;                                   // +0x620
    Class_ScriptPointer<VehicleObject> m_Characters[6];     // +0x624
    bool m_CanBeDriven;                                     // +0x63C
    bool m_UseParticles;                                    // +0x63D
    bool m_Locked;                                          // +0x63E
    float m_DamageScale;                                    // +0x640
    int m_SpawnType;                                        // +0x644
    unsigned int m_Fire;                                    // +0x648
    bool m_HealthMeterShown;                                // +0x64C
    int m_HealthState;                                      // +0x650
    int m_ResetMotionCount;                                 // +0x654
};

void ActiveVehicleObject::vfunc_09()
{
    Class_0043C710_and_0043C730 heap(13);
    if (!m_Template) {
        // nothing to build from
        return;
    }
    if (m_SoundPlayer) {
        sub_0049AEC0(m_SoundPlayer);
        m_SoundPlayer = 0;
    }
    if (m_Locomotion) {
        delete m_Locomotion;
        m_Locomotion = 0;
    }
    Class_ArtTemplate* art = m_Template->m_Art;
    Class_PhysicsTemplate* physics = m_Template->m_Physics;
    if ((!art) || (!physics)) {
        return;
    }
    vfunc_18();
    m_Engine.SetLocomotion(m_Locomotion);
    sub_00638C60();
    vfunc_16();
    vfunc_03();
}

// ============================================================================
// [VERIFIED] ActiveVehicleObject::vfunc_01 (0x0063A650, 679 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates active physics and control components, copies the resulting transform and motion to linked objects, and tracks idle time.
// ============================================================================
// bin: pc
// va: 0x0063A650
// what: Updates active physics and control components, copies the resulting transform and motion to linked objects, and tracks idle time.
// tool: gpt-6.1-sol
// how: read

struct Time {char pad[12];float dt;};
struct Vec {float x,y,z;};
struct Physics {unsigned char b0:1,b1:1,enabled:1,rest:5;char pad[0x4b];Vec velocity,rotation;void sub_006C8030();};
struct Engine {virtual void first(Time*);virtual void second(Time*);virtual void third(Time*);virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void seventh(Time*);int unk;bool active;};
struct Special {virtual void begin();virtual void end();};
struct Dynamic {virtual void f0();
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
virtual void f16();
virtual void f17();
virtual void f18();
virtual void f19();
virtual void f20();
virtual void f21();
virtual void f22();
virtual void f23();
virtual void f24();
virtual void f25();
virtual void f26();
virtual void f27();
virtual void f28();
virtual void f29();
virtual void f30();
virtual void f31();
virtual void f32();
virtual void f33();
virtual void f34();
virtual void f35();virtual int mode();};
struct Motion {void sub_004AD500(const Vec*,const Vec*,int);};
struct Obj {char pad[0xb0];int field;char padB4[0x14];Motion*motion;Dynamic*dyn;Obj*sub_004BF5D0(int);void sub_00441F60(void*);};
struct Body {char pad[0x28];Physics*physics;char pad2c[0xc];void sub_004D15F0();bool sub_004D2190(int);void sub_004D08B0(int);void sub_004D16F0();void sub_004D4340(Time*);void sub_004D3530(Time*);void sub_004D0B10();};
struct Timer {char pad[16];void sub_004D03F0(Time*);};
extern "C" {extern Obj DAT_0082FF08;extern int DAT_0082FF0C;Obj*sub_00443A00(int);void sub_005E1BB0(...);extern float DAT_00763FFC;}
struct Manager {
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
virtual void f16();
virtual void f17();
 int pad4,id,padC;Engine*engine;char pad14[8];Special*special;int ids[4];Timer timer;Engine*control;bool active;char pad45[3];Body body;char pad80[0x530];int field5b0;char pad5b4[0x4e];bool flag602;char pad603[0x1d];float idle;int target;char pad628[0x14];bool flag63c;char pad63d[15];bool flag64c;char pad64d[7];int counter;
 bool sub_00639DC0(Time*);void sub_0063A650(Time*);
};
void Manager::sub_0063A650(Time*t){
 if(!active)return;
 if(counter>0){--counter;body.sub_004D15F0();body.physics->sub_006C8030();}
 if(DAT_0082FF08.sub_004BF5D0(DAT_0082FF0C))field5b0=DAT_0082FF08.sub_004BF5D0(DAT_0082FF0C)->field;
 bool handled=false;
 bool fallback=true;
 if(flag63c){
 if(flag602){if(control){control->first(t);handled=control->active;fallback=false;}}
 else if(active&&body.sub_004D2190(0)){sub_005E1BB0(11);handled=sub_00639DC0(t);sub_005E1BB0();fallback=false;}
 }
 if(fallback)f10();
 if(sub_00443A00(id)){
 if(!sub_00443A00(target))body.sub_004D08B0(3);
 else if(sub_00443A00(id)->dyn)body.sub_004D08B0(sub_00443A00(id)->dyn->mode());
 }
 bool update=true;
 if(special)special->begin();
 else if(engine){if(handled){update=false;body.sub_004D16F0();}engine->second(t);}
 if(body.physics)body.physics->enabled=update;
 f17();body.sub_004D4340(t);
 sub_00443A00(id)->sub_00441F60(&body.pad2c[8]);
 Vec*velocity=&body.physics->velocity;Vec*rotation=&body.physics->rotation;
 if(body.physics){for(int i=0;i<4;++i){Obj*o=sub_00443A00(ids[i]);if(o&&o->motion)o->motion->sub_004AD500(velocity,rotation,1);}}
 if(engine)engine->third(t);
 timer.sub_004D03F0(t);
 if(special)special->end();else if(engine)engine->seventh(t);
 body.sub_004D3530(t);
 if(flag64c&&(!active||!flag602))body.sub_004D0B10();
 float z=velocity->z,y=velocity->y,x=velocity->x;
 if(x*x+y*y+z*z<DAT_00763FFC)idle+=t->dt;else idle=0;
}

