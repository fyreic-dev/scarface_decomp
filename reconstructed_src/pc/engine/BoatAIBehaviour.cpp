// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatAIBehaviour.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatAIBehaviour::vfunc_32 (0x00447FF0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00447FF0.cpp --va 0x00447FF0 --bin pc --match 'vfunc_32@BoatAIBehaviour@@|vfunc_32@BoatAIBehaviour@'
// bin: pc
// va: 0x00447FF0
// unit: byte twin of xb 0x00104E10 (BoatAIBehaviour::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as BoatAIBehaviour::vfunc_30 (Proto 0x0025D780), which was matched first;
// its addresses and names were swapped for this function's.
// BoatAIBehaviour::vfunc_32 (Proto 0x00104E10, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class BoatAIBehaviour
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
    virtual int vfunc_32(int a1);
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
};

int BoatAIBehaviour::vfunc_32(int a1)
{
    m_Field2C = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] BoatAIBehaviour::vfunc_00 (0x00548210, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatAIBehaviour::vfunc_00 (0x00548210, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824DCC[];

class BoatAIBehaviour
{
public:
    virtual void* vfunc_00();
};

void* BoatAIBehaviour::vfunc_00()
{
    return DAT_00824DCC;
}

// ============================================================================
// [VERIFIED] BoatAIBehaviour::vfunc_38 (0x00548220, 25 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resets this object's fields to defaults and returns 0.
// ============================================================================
// bin: pc
// va: 0x00548220
// what: Resets this object's fields to defaults and returns 0.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00139540 (0x00139540), which was matched first;
// its addresses and names were swapped for this function's.
// sub_00548220 (0x00548220, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_00548220
{
public:
    int sub_00548220();
    char m_pad00[0x28];
    int m_Field28; // +0x28
    char m_pad2C[0x48];
    bool m_Field74; // +0x74
    char m_pad75[0xF];
    int m_Field84; // +0x84
    char m_pad88[0xBC];
    int m_Field144; // +0x144
};

int Class_00548220::sub_00548220()
{
    m_Field74 = false;
    m_Field28 = 0x43660000;
    m_Field84 = 0;
    m_Field144 = 0;
    return 0;
}

// ============================================================================
// [VERIFIED] BoatAIBehaviour::vfunc_36 (0x00548260, 37 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00548260
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00548260.cpp --va 0x00548260 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_36@BoatAIBehaviour@@|vfunc_36@BoatAIBehaviour@' --size 37

// unit: same source as xb 0x00138D00 (BoatAIBehaviour::vfunc_36): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// BoatAIBehaviour::vfunc_36 (0x00138D00, 41 bytes)

struct Unk_00548260_2 {
    char pad_00[0x578]; /* off 0x0 */
    int unk578;         /* off 0x578 */
    char pad_57C[0x3E]; /* off 0x57C */
    bool unk5BA;        /* off 0x5BA */
};

class BoatAIBehaviour {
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
    virtual int vfunc_36();
    char m_pad04[0x30];
    int m_Field34; // +0x34
};

int BoatAIBehaviour::vfunc_36() {
    int result;

    result = 2;
    if (m_Field34) {
        result = 4;
        if (((Unk_00548260_2 *)m_Field34)->unk578 != 4) {
            result = !((Unk_00548260_2 *)m_Field34)->unk5BA;
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] BoatAIBehaviour::vfunc_01 (0x005483E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// BoatAIBehaviour::vfunc_01 (0x005483E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00548200(void);
extern "C" void __cdecl sub_0043CE70(int);

class BoatAIBehaviour
{
public:
    virtual void vfunc_00();
    virtual BoatAIBehaviour* vfunc_01(int a1);
};

BoatAIBehaviour* BoatAIBehaviour::vfunc_01(int a1)
{
    sub_00548200();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] BoatAIBehaviour::vfunc_37 (0x00548400, 233 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00548400
// verify: --match 'vfunc_37@BoatAIBehaviour@'
// what: A boat AI takes its vehicle's members: the boat, engine vehicle, active boat and engine, the AI
// what: tuneables (or the default ones), its start position, and starts it moving at its spawn speed.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

#include <string.h>

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector& operator=(const Vector& o) { x = o.x; y = o.y; z = o.z; return *this; }
    Vector operator-(const Vector& o) const { return Vector(x - o.x, y - o.y, z - o.z); }
    Vector& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float MagnitudeSquared() const { return x * x + y * y + z * z; }
    float Dot(const Vector& o) const { return x * o.x + y * o.y + z * o.z; }
    void CrossProduct(const Vector& o)
    {
        float cx = y * o.z - z * o.y;
        float cy = z * o.x - x * o.z;
        float cz = x * o.y - y * o.x;
        x = cx;
        y = cy;
        z = cz;
    }
};
struct Vector2
{
    float x;
    float y;
    Vector2() {}
    Vector2(float ax, float ay) : x(ax), y(ay) {}
    Vector2 operator-(const Vector2& o) const { return Vector2(x - o.x, y - o.y); }
    float MagnitudeSquared() const { return x * x + y * y; }
};
inline float Square(const float& value) { return value * value; }
}

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle
float __cdecl sub_004029D0(const float& a, const float& b);     // the math library's minimum
float __cdecl sub_004029F0(const float& a, const float& b);     // the math library's maximum

class WaterManager
{
public:
    static math::Vector2 ProjectTo2D(const math::Vector& position) { return math::Vector2(position.x, position.z); }
};

// A script-object pointer: a handle looked up at every use.
template <class T> class Class_ScriptPointer
{
public:
    operator T*() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class PathGroup;

// The water manager's boat path (0xAC bytes).
class Class_0055BB80
{
public:
    Class_0055BB80();
    void Clear()
    {
        m_NodeCount = 0;
        m_StartNode = 0;
        m_LockedCount = 0;
        memset(m_Nodes, 0, 20 * sizeof(math::Vector2));
    }
    int GetNodeCount() const { return m_NodeCount; }
    void sub_0055BDE0(PathGroup* group, unsigned int version, unsigned int& nodeOffset, int& loops, const math::Vector2& position);
    math::Vector2 m_Nodes[20];      // +0x00
    unsigned char m_NodeCount;      // +0xA0
    unsigned char m_StartNode;      // +0xA1
    unsigned char m_LockedCount;    // +0xA2
    math::Vector2 m_LockedPosition; // +0xA4
};

// The engine vehicle's object-collision record (at engine +0x88).
struct Class_ObjectCollisionState
{
    class Class_EngineVehicle* sub_004DE6E0() const;   // the other vehicle
    char m_Pad00[0x44];
    math::Vector m_PreviousNormal;          // +0x44
    char m_Pad50[0xC];
    math::Vector m_PreviousOtherVelocity;   // +0x5C
    int m_Field68;
    float m_PreviousTangentialSpeed;        // +0x6C
    float m_PreviousNormalSpeed;            // +0x70
    char m_Pad74[4];
    unsigned char m_Bit0 : 1;               // +0x78
    unsigned char m_WasInCollision : 1;
};

struct Class_MotionState
{
    char m_Pad00[0x58];
    math::Vector m_HeadsUpHeading;      // +0x58 (engine +0x21C)
};

class Class_RigidBody
{
public:
    void sub_006C81F0(const math::Vector& velocity);     // set the linear velocity
    void sub_006C8230(const math::Vector& velocity);     // set the angular velocity
};

class GameSimObject;

class Class_EngineVehicle
{
public:
    GameSimObject* sub_004D1690() const;     // the game object
    int sub_004D08A0() const;                // the AI state type
    bool IsPlayerControlled() const { return m_PlayerControlled; }
    const Class_ObjectCollisionState& GetCollisionState() const { return m_Collision; }
    const Class_MotionState& GetMotionState() const { return m_Motion; }
    Class_RigidBody* GetRigidBody() const { return m_RigidBody; }
    char m_Pad00[0x28];
    Class_RigidBody* m_RigidBody;           // +0x28
    char m_Pad2C[0x5C];
    Class_ObjectCollisionState m_Collision; // +0x88
    char m_Pad10[0x1C4 - 0x88 - sizeof(Class_ObjectCollisionState)];
    Class_MotionState m_Motion;             // +0x1C4
    char m_Pad228[0x5BA - 0x1C4 - sizeof(Class_MotionState)];
    bool m_PlayerControlled;                // +0x5BA
};

struct Class_BoatTuneables
{
    char m_Pad00[0x28];
    float m_PatrolEngageDistance;   // +0x28
};

struct Class_BoatTemplate
{
    char m_Pad00[0xC8];
    Class_ScriptPointer<Class_BoatTuneables> m_AITuneables;     // +0xC8
};

class Class_BoatEngine;

class GameObject;

class Class_ActiveBoat
{
public:
    GameObject* sub_00637370(int role);             // the character with a role
    const Class_BoatTemplate* sub_00633DF0();       // the boat template
    Class_BoatEngine* GetEngine() { return (Class_BoatEngine*)m_Engine; }
    char m_Pad000[0x660];
    char m_Engine[4];                               // +0x660
};

Class_BoatTuneables* __cdecl sub_0061BD90();        // the boat tuneables' default template

class GameObject
{
public:
    virtual ~GameObject();
    char m_Pad04[0xC];
    unsigned int m_Id;          // +0x10
    char m_Pad14[0x40];
    math::Vector m_Direction;   // +0x54
    char m_Pad60[4];
    math::Vector m_Position;    // +0x64
};

class GameSimObject : public GameObject
{
};

class BoatObject : public GameSimObject
{
public:
    Class_EngineVehicle* sub_00636740();        // the engine vehicle
    Class_ActiveBoat* sub_00636650();           // the active object
    int sub_00633E80(BoatObject* escort);       // choose an escort position
    float GetSpawnSpeed() const { return m_SpawnSpeed; }
    char m_Pad70[0x4C];
    float m_SpawnSpeed;         // +0xBC
    char m_PadC0[0x2C];
    bool m_EscortFront;         // +0xEC
    bool m_EscortBack;          // +0xED
    bool m_EscortLeft;          // +0xEE
    bool m_EscortRight;         // +0xEF
};

class ScriptObject
{
public:
    virtual ~ScriptObject();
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
    char m_Pad04[0x1C];
};

class VehicleAI : public ScriptObject
{
public:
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
    virtual bool vfunc_30(float step);
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual int vfunc_36() const;
    virtual void vfunc_37();
    void SetDesiredSpeedKMH(float speed) { m_DesiredSpeedKMH = speed; }
    GameSimObject* sub_00559010(int& spawnType, unsigned int id);     // the target lookup
    GameSimObject* GetEngageTarget(int& spawnType) { return sub_00559010(spawnType, m_EngageTargetId); }
    void SetEngageTarget(const unsigned int& id) { m_EngageTargetId = id; }
    unsigned int m_VehicleId;       // +0x20
    unsigned int m_EngageTargetId;  // +0x24
    float m_DesiredSpeedKMH;        // +0x28
    int m_LOD;                      // +0x2C
};

class BoatAIBehaviour : public VehicleAI
{
public:
    virtual void vfunc_37();
    BoatObject* m_Boat;                         // +0x030
    Class_EngineVehicle* m_EngineVehicle;       // +0x034
    Class_ActiveBoat* m_ActiveBoat;             // +0x038
    Class_BoatEngine* m_BoatEngine;             // +0x03C
    const Class_BoatTuneables* m_Tuneables;     // +0x040
    int m_State;                                // +0x044
    float m_StateTime;                          // +0x048
    int m_AttackType;                           // +0x04C
    int m_AttackState;                          // +0x050
    float m_AttackStateTime;                    // +0x054
    float m_AttackStateTimeOut;                 // +0x058
    math::Vector2 m_DesiredPosition;            // +0x05C
    math::Vector2 m_DesiredDirection;           // +0x064
    math::Vector2 m_StartPosition;              // +0x06C
    bool m_UseDesiredDirection;                 // +0x074
    bool m_CanUseShallowWater;                  // +0x075
    float m_CirclingDistance;                   // +0x078
    float m_MaxCornering;                       // +0x07C
    float m_CrashedTimer;                       // +0x080
    int m_PatrolType;                           // +0x084
    unsigned int m_DefendTargetId;              // +0x088
    Class_0055BB80 m_Path;                      // +0x08C
    Class_ScriptPointer<PathGroup> m_OverridePathGroup;     // +0x138
    unsigned int m_OverrideVersion;             // +0x13C
    unsigned int m_OverrideNodeOffset;          // +0x140
    int m_OverrideLaps;                         // +0x144
    bool m_ApproachingEnd;                      // +0x148
    bool m_HasDefendEngageTarget;               // +0x149
    bool m_WorldObstacleAhead;                  // +0x14A
};

void BoatAIBehaviour::vfunc_37()
{
    m_Boat = static_cast<BoatObject*>((GameSimObject*)sub_00443A00(m_VehicleId));
    m_EngineVehicle = m_Boat->sub_00636740();
    m_ActiveBoat = m_Boat->sub_00636650();
    m_BoatEngine = m_ActiveBoat->GetEngine();
    const Class_BoatTemplate* boatTemplate = m_ActiveBoat->sub_00633DF0();
    m_Tuneables = (const Class_BoatTuneables*)(Class_BoatTuneables*)boatTemplate->m_AITuneables;
    if (!m_Tuneables) {
        m_Tuneables = sub_0061BD90();
    }
    m_StartPosition = WaterManager::ProjectTo2D(m_Boat->m_Position);
    math::Vector velocity = m_Boat->m_Direction;
    velocity *= m_Boat->GetSpawnSpeed();
    m_EngineVehicle->GetRigidBody()->sub_006C81F0(velocity);
    m_EngineVehicle->GetRigidBody()->sub_006C8230(math::Vector(0.0f, 0.0f, 0.0f));
}

// ============================================================================
// [VERIFIED] BoatAIBehaviour::vfunc_30 (0x0054AE90, 532 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Updates boat AI timers and state, applies temporary oscillating steering when active, or dispatches the current behaviour update.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0054AE90.cpp --va 0x0054AE90 --bin pc --match sub_0054AE90@Unk_0054AE90
// bin: pc
// what: Updates boat AI timers and state, applies temporary oscillating steering when active, or dispatches the current behaviour update.
// va: 0x0054AE90
// tool: gpt-6.1-sol
// how: read

namespace math { struct Vector2 { void sub_004C8F10(); }; }
struct Vec {
 float sub_006605D0();
 float x,y,z;
 Vec() {}
 Vec(float a,float b,float c):x(a),y(b),z(c){}
 Vec scaled(float f) const {double a=x; a*=f; double b=y; b*=f; double c=z; c*=f; return Vec((float)a,(float)b,(float)c);}
 Vec operator*(float f) const {return Vec(x*f,y*f,z*f);}
 Vec& operator+=(const Vec& a) {double t=x; t+=a.x; x=(float)t;y+=a.y;z+=a.z;return *this;}
};
struct Frame {char pad[0x4c];Vec dir;char gap[0xc];Vec pos;};
struct Obj {char pad[0x1b8];Frame frame;};
struct Timer {char pad[0x2c];int time;};
struct Arg {char pad[12];float dt;};
struct Service {float sub_006365F0();};
struct Unk_0054AE90 {
 char pad_00[0x28]; /* off 0x0 */
 float unk28;       /* off 0x28 */
 char pad_2C[8];    /* off 0x2c */
 Obj *unk34;        /* off 0x34 */
 Service *unk38;    /* off 0x38 */
 char *unk3C;       /* off 0x3c */
 int pad_40;        /* off 0x40 */
 int field_44;      /* off 0x44 */
 float unk48;       /* off 0x48 */
 int pad_4C;        /* off 0x4c */
 int field_50;      /* off 0x50 */
 float unk54;       /* off 0x54 */
 char pad_58[0x28]; /* off 0x58 */
 float unk80;       /* off 0x80 */
 char pad_84[0xa8]; /* off 0x84 */
 unsigned char unk12C; /* off 0x12c */
void sub_00548990(Vec*,float); void sub_005484F0();void sub_0054A140(float);void sub_0054AC10(float);void sub_0054ADF0(float);void sub_0054A1B0(float);void sub_00548DF0(float);void sub_00549E00(float);void sub_005488C0(float);bool sub_0054AE90(Arg*);
};
extern "C" {
extern float DAT_0072F994,DAT_007644EC,DAT_0073CB48,DAT_00745E2C,DAT_00763E28;
extern Timer* DAT_0080AC04;
double __cdecl sin(double);
}
bool Unk_0054AE90::sub_0054AE90(Arg* a) { Unk_0054AE90* s=this;
 ((math::Vector2*)(s->unk3C+0x18))->sub_004C8F10();
 double dt=a->dt; dt+=s->unk48; s->unk48=(float)dt; s->unk54+=a->dt;
 if(s->unk38->sub_006365F0()<=DAT_0072F994) {
  if(s->field_44!=7) {
   s->field_44=7;s->unk48=0;
   if(s->field_50!=0) {s->field_50=0;s->unk54=0;}
  }
 }
 if(s->unk80>DAT_0072F994) {
  s->unk80-=a->dt;
  Frame* frame=&s->unk34->frame;
  Vec pos=frame->pos;
  Vec dir=frame->dir.scaled(DAT_007644EC);
  float sn=(float)sin(DAT_0080AC04->time*DAT_0073CB48);
  pos+=dir*sn;
  pos.sub_006605D0();
  double scale=s->unk28; scale*=DAT_00745E2C;
  s->sub_00548990(&pos,(float)(scale-DAT_00763E28));
  return true;
 }
 s->sub_005484F0();
 switch(s->field_44) {
 case 1:s->sub_0054A140(a->dt);break;
 case 2:s->sub_0054AC10(a->dt);break;
 case 3:s->sub_0054ADF0(a->dt);if(s->unk12C>1)s->sub_00549E00(a->dt);break;
 case 4:s->sub_0054A1B0(a->dt);break;
 case 5:s->sub_00548DF0(a->dt);if(s->unk12C>1)s->sub_00549E00(a->dt);break;
 case 6:s->sub_005488C0(a->dt);if(s->unk12C>1)s->sub_00549E00(a->dt);break;
 }
 return true;
}

