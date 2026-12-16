// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CarAIBehavior.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 10 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_32 (0x0054BED0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAIBehavior::vfunc_32 (0x0054BED0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00447FF0(void);

class CarAIBehavior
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
};

void CarAIBehavior::vfunc_32()
{
    sub_00447FF0();
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_36 (0x0054BEE0, 103 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0054BEE0
// verify: --match 'vfunc_36@CarAIBehavior@'
// what: A car AI's engine AI state type: destroyed or burning first, then player (or crashed without flipping),
// what: crashed, mission (race, chase, tail, flee, patrol) or traffic.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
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
    float sub_006605D0();                                           // normalise safely
    bool sub_00660770(const Vector& other, float tolerance) const;  // equal within a tolerance
};
template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
inline float Abs(float value)
{
    float copy = value;
    *(unsigned int*)&copy &= 0x7FFFFFFF;
    return copy;
}
}

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle
// The frame-time record.
struct Class_00437770
{
    Class_00437770(unsigned int microseconds = 0, float scale = 1.0f);
    unsigned int m_Microseconds;    // +0x00
    unsigned int m_Milliseconds;    // +0x04
    int m_Field08;
    float m_Seconds;                // +0x0C
    char m_Pad10[0x18];
};

class NavMesh;

// One element of a road path (0x14 bytes).
struct Class_RoadPathElement
{
    math::Vector m_Position;    // +0x00
    NavMesh* m_NavMesh;         // +0x0C
    int m_Field10;
};

// The road path (0x48 bytes).
class Class_RoadPath
{
public:
    virtual void vfunc_00();
    virtual bool vfunc_01();        // is valid
    int Size() const { return m_Count; }
    const Class_RoadPathElement& operator[](short i) const { return m_Elements[i]; }
    Class_RoadPathElement* m_Elements;  // +0x04
    int m_Field08;
    short m_Count;                  // +0x0C
    char m_Pad0E[0x3A];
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

// The engine vehicle's motion state.
struct Class_MotionState
{
    char m_Pad00[0x58];
    math::Vector m_HeadsUpHeading;      // +0x58 (engine +0x21C)
    char m_Pad64[0xC];
    math::Vector m_HeadsUpSpeed;        // +0x70 (engine +0x234)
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
    int GetDestructionState() const { return m_DestructionState; }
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
    char m_Pad240[0x578 - 0x1C4 - sizeof(Class_MotionState)];
    int m_DestructionState;                 // +0x578
    char m_Pad57C[0x3E];
    bool m_PlayerControlled;                // +0x5BA
};

class Class_WheeledEngine
{
public:
    float sub_004E6080();       // the roll dot product
};

// The wheeled intention record.
struct Class_WheeledIntention
{
    float m_Steering;           // +0x00
    float m_Thrust;             // +0x04
    float m_Brake;              // +0x08
    bool m_EmergencyBrake;      // +0x0C
    bool m_WantReverse;         // +0x0D
};

class CharacterObject;
class GameObject;
class ActiveVehicleObject
{
public:
    GameObject* sub_00637370(int role);     // the character with a role
};

class ScriptObject
{
public:
    virtual ~ScriptObject();
    char m_Pad04[0x1C];
};

class WheeledVehicleObject : public ScriptObject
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
    virtual bool vfunc_18();
    ActiveVehicleObject* sub_00636650();        // the active object
    const math::Vector& GetPosition() const { return m_Position; }
    char m_Pad20[0x44];
    math::Vector m_Position;    // +0x64
};

// The engine's expiry timer.
class Class_ExpiryTimer
{
public:
    bool sub_00401220() const;                      // is expired
    int sub_00401240() const;                       // time since expiry
    void sub_00401230();                            // ensure expired
    void sub_00401460(int minimum, int maximum);    // set randomly within range
    int m_Time;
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
    virtual bool vfunc_30(const Class_00437770& time);
    virtual bool vfunc_31(const Class_00437770& time);
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35(NavMesh* mesh);
    virtual int vfunc_36() const;
    virtual void vfunc_37();
    float GetDesiredSpeedMPS() const { return m_DesiredSpeedKMH / 3.6f; }
    unsigned int m_VehicleId;       // +0x20
    unsigned int m_EngageTargetId;  // +0x24
    float m_DesiredSpeedKMH;        // +0x28
    int m_LOD;                      // +0x2C
};

class CarAIBehavior : public VehicleAI
{
public:
    virtual int vfunc_36() const;
    int GetState() const { return m_State; }
    CharacterObject* GetDriver() const { return (CharacterObject*)m_Vehicle->sub_00636650()->sub_00637370(0); }
    int m_AvoidanceMode;                        // +0x030
    Class_RoadPath m_RoadPath;                  // +0x034
    math::Vector m_Destination;                 // +0x07C
    math::Vector m_LastHeading;                 // +0x088
    WheeledVehicleObject* m_Vehicle;            // +0x094
    Class_EngineVehicle* m_EngineVehicle;       // +0x098
    Class_WheeledEngine* m_WheeledEngine;       // +0x09C
    Class_WheeledIntention* m_Intention;        // +0x0A0
    unsigned int m_HeadedIntersection;          // +0x0A4
    int m_State;                                // +0x0A8
    int m_StateBeforeCrash;                     // +0x0AC
    int m_EvasionState;                         // +0x0B0
    int m_CollisionState;                       // +0x0B4
    int m_CollisionFlags;                       // +0x0B8
    int m_EvasionFlags;                         // +0x0BC
    int m_ClosestWaypoint;                      // +0x0C0
    bool m_StopForMainCharacter;                // +0x0C4
    unsigned int m_Field0C8;                    // +0x0C8
    unsigned int m_ScriptedWaypoints;           // +0x0CC
    unsigned int m_WaypointsVersion;            // +0x0D0
    int m_Laps;                                 // +0x0D4
    int m_CurrentLap;                           // +0x0D8
    int m_RaceWaypoint;                         // +0x0DC
    float m_RaceDifficulty;                     // +0x0E0
    char m_RaceSolution[0x10];                  // +0x0E4
    int m_RaceNode;                             // +0x0F4
    float m_LaneShift;                          // +0x0F8
    float m_MaxCornering;                       // +0x0FC
    float m_ApproachDistance;                   // +0x100
    float m_DistanceLeft;                       // +0x104
    float m_SpeedVariance;                      // +0x108
    float m_EvasionTimer;                       // +0x10C
    float m_ChangeLaneTimer;                    // +0x110
    float m_LowestSpeedCap;                     // +0x114
    float m_StateTimer;                         // +0x118
    float m_CrashedControlsTime;                // +0x11C
    float m_CollisionStunTime;                  // +0x120
    float m_StunImpactScale;                    // +0x124
    float m_StuckTimer;                         // +0x128
    float m_RamTimer;                           // +0x12C
    float m_LastGoalSpeed;                      // +0x130
    float m_TrafficJamTimer;                    // +0x134
    float m_StoppedTimer;                       // +0x138
    float m_HornTimer;                          // +0x13C
    int m_OverrideStopUntil;                    // +0x140
    int m_NextRayCast;                          // +0x144
    int m_SleepStartCell;                       // +0x148
    int m_SleepEndCell;                         // +0x14C
    int m_WakeUpCounter;                        // +0x150
    Class_ExpiryTimer m_HonkTimer;              // +0x154
    char m_SpeedCaps[0x10];                     // +0x158
    unsigned int m_CollisionMask[2];            // +0x168
    bool m_ObstacleAhead;                       // +0x170
    bool m_AtEndOfPath : 1;                     // +0x171
    bool m_Avoiding : 1;
    bool m_PullingOverStarted : 1;
    bool m_ObeyingSpeedLimits : 1;
    bool m_GoingToDestination : 1;
    bool m_Arrived : 1;
    bool m_ApproachingDestination : 1;
    bool m_Sleeping : 1;
    bool m_DoneScream : 1;                      // +0x172
    bool m_Stuck : 1;
    bool m_TrafficFleeing : 1;
    bool m_FleeingGunfire : 1;
    bool m_BurningAhead : 1;
    bool m_BurningBehind : 1;
};

int CarAIBehavior::vfunc_36() const
{
    int result = 2;
    if (m_EngineVehicle) {
        if (m_EngineVehicle->GetDestructionState() == 4) {
            result = 4;
        } else if (m_EngineVehicle->GetDestructionState() >= 3) {
            result = 3;
        } else if (m_EngineVehicle->IsPlayerControlled() || m_State == 9) {
            result = 0;
        } else if (m_State == 8) {
            result = 3;
        } else if (m_State == 3 || m_State == 4 || m_State == 5 || m_State == 6 || m_State == 7) {
            result = 1;
        } else {
            result = 2;
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_33 (0x0054C160, 90 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a yes or no result for the current state, with fixed answers for low states and a child check for two others.
// ============================================================================
// bin: pc
// va: 0x0054C160
// what: Returns a yes or no result for the current state, with fixed answers for low states and a child check for two others.
// how: read
// tool: gemini-4 (high effort)
struct Obj_0054C160
{
    bool sub_00637470();
};

struct Field94
{
    Obj_0054C160* sub_00636650();
};

class Class_0054C160
{
public:
    int sub_0054C160();
    char m_pad00[0x94];
    Field94* m_Field94; // +0x94
    char m_pad98[0x10];
    int m_FieldA8; // +0xA8
};

int Class_0054C160::sub_0054C160()
{
    int res = 1;
    switch (m_FieldA8)
    {
    case 0:
    case 1:
    case 2:
        return 1;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return 0;
    case 8:
    case 9:
        res = !m_Field94->sub_00636650()->sub_00637470();
        break;
    }
    return res;
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_37 (0x0054DAC0, 707 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0054DAC0
// verify: --match 'vfunc_37@CarAIBehavior@'
// what: A car AI takes its vehicle's members (vehicle, engines, intention), may vary its speed, builds its road path
// what: from an intersection spawn (or finds one for a fleeing car), starts it at its initial speed and works out its lowest speed cap.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

#include <math.h>

namespace math {
inline float Cos(float angle) { return (float)cos(angle); }
inline float DegreesToRadians(float degrees) { return degrees * (3.14159265f / 180.0f); }
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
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
    float sub_006605D0();                                           // normalise safely
    bool sub_00660770(const Vector& other, float tolerance) const;  // equal within a tolerance
};
template <class T> inline T Min(const T& a, const T& b) { return a < b ? a : b; }
inline float Abs(float value)
{
    float copy = value;
    *(unsigned int*)&copy &= 0x7FFFFFFF;
    return copy;
}
}

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle
// The frame-time record.
struct Class_00437770
{
    Class_00437770(unsigned int microseconds = 0, float scale = 1.0f);
    unsigned int m_Microseconds;    // +0x00
    unsigned int m_Milliseconds;    // +0x04
    int m_Field08;
    float m_Seconds;                // +0x0C
    char m_Pad10[0x18];
};
class IntersectionObject;
class ScriptObject;
class Class_RoadPath;
class NavMesh
{
public:
    void sub_0044C320(Class_RoadPath* path, char intersectionA, char intersectionB, short firstCell, bool a5 = true);
    IntersectionObject* sub_00449190(int intersection);       // the controlled intersection
};
bool __cdecl sub_0044ED80(NavMesh* mesh);       // is the nav mesh loaded
bool __cdecl sub_0044EE00(const math::Vector& position, const math::Vector& direction, Class_RoadPath* path, bool a4 = true);
unsigned int __cdecl sub_00401330(unsigned int minimum, unsigned int maximum);     // a random unsigned in a range

class HUDCallout2
{
public:
    static HUDCallout2* GetInstance() { return DAT_00829E88; }
    void sub_005D8470(int type, const char* text);
    static HUDCallout2* DAT_00829E88;
};

// A script-object pointer to an intersection.
class Class_IntersectionPointer
{
public:
    void sub_004BF5B0(ScriptObject* object);
    void sub_0055F0E0(IntersectionObject* object);
    unsigned int m_Handle;
};

class NavMesh;

// One element of a road path (0x14 bytes).
struct Class_RoadPathElement
{
    math::Vector m_Position;    // +0x00
    NavMesh* m_NavMesh;         // +0x0C
    int m_Field10;
};

// The road path (0x48 bytes).
class Class_RoadPath
{
public:
    virtual void vfunc_00();
    virtual bool vfunc_01();        // is valid
    void sub_0044D820(bool a1 = false);     // clear
    void sub_0044D580(int& lane);           // shift to a lane
    bool sub_0044D460();                    // is a valid street
    int GetEndIntersection() const { return m_EndIntersection; }
    NavMesh* GetEndNavMesh() const { return m_Elements[(short)(m_Count - 1)].m_NavMesh; }
    int Size() const { return m_Count; }
    const Class_RoadPathElement& operator[](short i) const { return m_Elements[i]; }
    Class_RoadPathElement* m_Elements;  // +0x04
    int m_Field08;
    short m_Count;                  // +0x0C
    char m_Pad0E[0x1A];
    int m_EndIntersection;          // +0x28
    char m_Pad2C[0x1C];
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

// The engine vehicle's motion state.
struct Class_MotionState
{
    char m_Pad00[0x58];
    math::Vector m_HeadsUpHeading;      // +0x58 (engine +0x21C)
    char m_Pad64[0xC];
    math::Vector m_HeadsUpSpeed;        // +0x70 (engine +0x234)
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
    int GetDestructionState() const { return m_DestructionState; }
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
    char m_Pad240[0x578 - 0x1C4 - sizeof(Class_MotionState)];
    int m_DestructionState;                 // +0x578
    char m_Pad57C[0x3E];
    bool m_PlayerControlled;                // +0x5BA
};

struct Class_PhysicsAttributes
{
    char m_Pad00[0x1C];
    float m_FourthGearSpeed;    // +0x1C
};

struct Class_WheeledIntention;

class Class_WheeledEngine
{
public:
    float sub_004E6080();       // the roll dot product
    const Class_PhysicsAttributes* sub_004C6B90();      // the physics attributes
    Class_WheeledIntention& GetIntention() { return *(Class_WheeledIntention*)m_Intention; }
    char m_Pad00[8];
    char m_Intention[0x10];     // +0x08
};

// The wheeled intention record.
struct Class_WheeledIntention
{
    float m_Steering;           // +0x00
    float m_Thrust;             // +0x04
    float m_Brake;              // +0x08
    bool m_EmergencyBrake;      // +0x0C
    bool m_WantReverse;         // +0x0D
};

class CharacterObject;
class GameObject;
class ActiveVehicleObject
{
public:
    GameObject* sub_00637370(int role);     // the character with a role
    Class_WheeledEngine* GetWheeledEngine() { return &m_WheeledEngine; }
    char m_Pad000[0x67C];
    Class_WheeledEngine m_WheeledEngine;    // +0x67C
};

class ScriptObject
{
public:
    virtual ~ScriptObject();
    char m_Pad04[0x1C];
};

class Class_EngineVehicle;

// The intersection-spawn record a car carries.
struct Class_IntersectionSpawn
{
    bool IsValid() const { return m_NavMesh != 0 && m_IntersectionA >= 0 && m_IntersectionB >= 0 && m_FirstCell >= 0; }
    NavMesh* m_NavMesh;         // +0x00
    float m_InitialSpeed;       // +0x04
    int m_IntersectionA;        // +0x08
    int m_IntersectionB;        // +0x0C
    int m_FirstCell;            // +0x10
    int m_Lane;                 // +0x14
};

class WheeledVehicleObject : public ScriptObject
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
    virtual bool vfunc_18();
    ActiveVehicleObject* sub_00636650();        // the active object
    bool sub_004444E0(int callback);            // is the script callback defined
    Class_EngineVehicle* sub_00636740();        // the engine vehicle
    const math::Vector& GetPosition() const { return m_Position; }
    const math::Vector& GetDirection() const { return m_Direction; }
    Class_IntersectionSpawn* GetIntersectionSpawn() { return &m_IntersectionSpawn; }
    char m_Pad20[0x34];
    math::Vector m_Direction;   // +0x54
    char m_Pad60[4];
    math::Vector m_Position;    // +0x64
    char m_Pad70[0x7C];
    Class_IntersectionSpawn m_IntersectionSpawn;    // +0xEC
};

// The engine's expiry timer.
class Class_ExpiryTimer
{
public:
    bool sub_00401220() const;                      // is expired
    int sub_00401240() const;                       // time since expiry
    void sub_00401230();                            // ensure expired
    void sub_00401460(int minimum, int maximum);    // set randomly within range
    int m_Time;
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
    virtual bool vfunc_30(const Class_00437770& time);
    virtual bool vfunc_31(const Class_00437770& time);
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35(NavMesh* mesh);
    virtual int vfunc_36() const;
    virtual void vfunc_37();
    float GetDesiredSpeedMPS() const { return m_DesiredSpeedKMH / 3.6f; }
    unsigned int m_VehicleId;       // +0x20
    unsigned int m_EngageTargetId;  // +0x24
    float m_DesiredSpeedKMH;        // +0x28
    int m_LOD;                      // +0x2C
};

class CarAIBehavior : public VehicleAI
{
public:
    virtual void vfunc_37();
    bool sub_0054D110(const math::Vector& position, const int lookAhead, int& closest, float& distance, math::Vector& closestPoint, float& distanceAlong);
    void sub_0054D010();        // calculate the lowest speed cap
    int GetState() const { return m_State; }
    CharacterObject* GetDriver() const
    {
        ActiveVehicleObject* active = m_Vehicle->sub_00636650();
        return (CharacterObject*)active->sub_00637370(0);
    }
    int m_AvoidanceMode;                        // +0x030
    Class_RoadPath m_RoadPath;                  // +0x034
    math::Vector m_Destination;                 // +0x07C
    math::Vector m_LastHeading;                 // +0x088
    WheeledVehicleObject* m_Vehicle;            // +0x094
    Class_EngineVehicle* m_EngineVehicle;       // +0x098
    Class_WheeledEngine* m_WheeledEngine;       // +0x09C
    Class_WheeledIntention* m_Intention;        // +0x0A0
    Class_IntersectionPointer m_HeadedIntersection;     // +0x0A4
    int m_State;                                // +0x0A8
    int m_StateBeforeCrash;                     // +0x0AC
    int m_EvasionState;                         // +0x0B0
    int m_CollisionState;                       // +0x0B4
    int m_CollisionFlags;                       // +0x0B8
    int m_EvasionFlags;                         // +0x0BC
    int m_ClosestWaypoint;                      // +0x0C0
    bool m_StopForMainCharacter;                // +0x0C4
    unsigned int m_Field0C8;                    // +0x0C8
    unsigned int m_ScriptedWaypoints;           // +0x0CC
    unsigned int m_WaypointsVersion;            // +0x0D0
    int m_Laps;                                 // +0x0D4
    int m_CurrentLap;                           // +0x0D8
    int m_RaceWaypoint;                         // +0x0DC
    float m_RaceDifficulty;                     // +0x0E0
    char m_RaceSolution[0x10];                  // +0x0E4
    int m_RaceNode;                             // +0x0F4
    float m_LaneShift;                          // +0x0F8
    float m_MaxCornering;                       // +0x0FC
    float m_ApproachDistance;                   // +0x100
    float m_DistanceLeft;                       // +0x104
    float m_SpeedVariance;                      // +0x108
    float m_EvasionTimer;                       // +0x10C
    float m_ChangeLaneTimer;                    // +0x110
    float m_LowestSpeedCap;                     // +0x114
    float m_StateTimer;                         // +0x118
    float m_CrashedControlsTime;                // +0x11C
    float m_CollisionStunTime;                  // +0x120
    float m_StunImpactScale;                    // +0x124
    float m_StuckTimer;                         // +0x128
    float m_RamTimer;                           // +0x12C
    float m_LastGoalSpeed;                      // +0x130
    float m_TrafficJamTimer;                    // +0x134
    float m_StoppedTimer;                       // +0x138
    float m_HornTimer;                          // +0x13C
    int m_OverrideStopUntil;                    // +0x140
    int m_NextRayCast;                          // +0x144
    int m_SleepStartCell;                       // +0x148
    int m_SleepEndCell;                         // +0x14C
    int m_WakeUpCounter;                        // +0x150
    Class_ExpiryTimer m_HonkTimer;              // +0x154
    char m_SpeedCaps[0x10];                     // +0x158
    unsigned int m_CollisionMask[2];            // +0x168
    bool m_ObstacleAhead;                       // +0x170
    bool m_AtEndOfPath : 1;                     // +0x171
    bool m_Avoiding : 1;
    bool m_PullingOverStarted : 1;
    bool m_ObeyingSpeedLimits : 1;
    bool m_GoingToDestination : 1;
    bool m_Arrived : 1;
    bool m_ApproachingDestination : 1;
    bool m_Sleeping : 1;
    bool m_DoneScream : 1;                      // +0x172
    bool m_Stuck : 1;
    bool m_TrafficFleeing : 1;
    bool m_FleeingGunfire : 1;
    bool m_BurningAhead : 1;
    bool m_BurningBehind : 1;
};

static const float s_SpeedVariance = 15.0f;

void CarAIBehavior::vfunc_37()
{
    WheeledVehicleObject* car = static_cast<WheeledVehicleObject*>((ScriptObject*)sub_00443A00(m_VehicleId));
    ActiveVehicleObject* active = car->sub_00636650();
    m_Vehicle = car;
    m_EngineVehicle = car->sub_00636740();
    m_WheeledEngine = active->GetWheeledEngine();
    m_Intention = &m_WheeledEngine->GetIntention();
    m_ObstacleAhead = false;
    m_DoneScream = false;
    const Class_PhysicsAttributes* attributes = m_WheeledEngine->sub_004C6B90();
    const float maximumSpeed = attributes->m_FourthGearSpeed / 3.6f;
    const static float fastCar = 145.0f;
    const static int varianceChance = 75;
    if (maximumSpeed >= fastCar && sub_00401330(0, 100) > varianceChance) {
        m_SpeedVariance = s_SpeedVariance;
    }
    Class_IntersectionSpawn* spawnData = car->GetIntersectionSpawn();
    if (spawnData->IsValid() && sub_0044ED80(spawnData->m_NavMesh)) {
        int lane = spawnData->m_Lane;
        m_RoadPath.sub_0044D820();
        m_ClosestWaypoint = 0;
        spawnData->m_NavMesh->sub_0044C320(&m_RoadPath, spawnData->m_IntersectionA, spawnData->m_IntersectionB, spawnData->m_FirstCell);
        if (!m_RoadPath.vfunc_01()) {
            HUDCallout2* callout = HUDCallout2::GetInstance();
            if (callout) {
                callout->sub_005D8470(1, "INVALID ROAD PATH");
            }
        }
        if (m_RoadPath.vfunc_01() && m_RoadPath.Size() > 1) {
            m_RoadPath.sub_0044D580(lane);
            int size = m_RoadPath.Size();
            float distance, distanceAlong;
            math::Vector closestPoint;
            m_ClosestWaypoint = 0;
            sub_0054D110(car->GetPosition(), m_RoadPath.Size(), m_ClosestWaypoint, distance, closestPoint, distanceAlong);
            m_HeadedIntersection.sub_004BF5B0(0);
            if (m_RoadPath.sub_0044D460()) {
                m_HeadedIntersection.sub_0055F0E0(m_RoadPath.GetEndNavMesh()->sub_00449190(m_RoadPath.GetEndIntersection()));
            }
        } else {
            m_RoadPath.sub_0044D820();
            m_ClosestWaypoint = 0;
        }
    } else if (car && m_State == 6 && !m_RoadPath.vfunc_01()) {
        m_RoadPath.sub_0044D820();
        m_ClosestWaypoint = 0;
        bool found = false;
        found = sub_0044EE00(car->GetPosition(), car->GetDirection(), &m_RoadPath);
        if (found) {
            int unused;
        }
    }
    if (spawnData && spawnData->m_InitialSpeed > 0.0f) {
        math::Vector velocity = m_Vehicle->GetDirection();
        velocity *= spawnData->m_InitialSpeed;
        if (m_EngineVehicle->GetRigidBody()) {
            m_EngineVehicle->GetRigidBody()->sub_006C81F0(velocity);
            m_EngineVehicle->GetRigidBody()->sub_006C8230(math::Vector(0, 0, 0));
        }
    }
    sub_0054D010();
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_35 (0x0054E4C0, 231 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0054E4C0
// verify: --match 'vfunc_35@CarAIBehavior@'
// what: A car AI hears that a nav mesh was unloaded: if its road path used it, it finishes the path when it
// what: had already passed that part, a mission car is put to sleep, and any other car parks.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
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
    float sub_006605D0();                                           // normalise safely
    bool sub_00660770(const Vector& other, float tolerance) const;  // equal within a tolerance
};
template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
inline float Abs(float value)
{
    float copy = value;
    *(unsigned int*)&copy &= 0x7FFFFFFF;
    return copy;
}
}

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle
// The frame-time record.
struct Class_00437770
{
    Class_00437770(unsigned int microseconds = 0, float scale = 1.0f);
    unsigned int m_Microseconds;    // +0x00
    unsigned int m_Milliseconds;    // +0x04
    int m_Field08;
    float m_Seconds;                // +0x0C
    char m_Pad10[0x18];
};
class WheeledVehicleObject;
class CVManager
{
public:
    static CVManager* GetInstance() { return DAT_00822AF8; }
    void sub_004E8990(WheeledVehicleObject* vehicle);     // put to sleep
    static CVManager* DAT_00822AF8;
};

class NavMesh;

// One element of a road path (0x14 bytes).
struct Class_RoadPathElement
{
    math::Vector m_Position;    // +0x00
    NavMesh* m_NavMesh;         // +0x0C
    int m_Field10;
};

// The road path (0x48 bytes).
class Class_RoadPath
{
public:
    virtual void vfunc_00();
    virtual bool vfunc_01();        // is valid
    int Size() const { return m_Count; }
    const Class_RoadPathElement& operator[](short i) const { return m_Elements[i]; }
    Class_RoadPathElement* m_Elements;  // +0x04
    int m_Field08;
    short m_Count;                  // +0x0C
    char m_Pad0E[0x3A];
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

// The engine vehicle's motion state.
struct Class_MotionState
{
    char m_Pad00[0x58];
    math::Vector m_HeadsUpHeading;      // +0x58 (engine +0x21C)
    char m_Pad64[0xC];
    math::Vector m_HeadsUpSpeed;        // +0x70 (engine +0x234)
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
    int GetDestructionState() const { return m_DestructionState; }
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
    char m_Pad240[0x578 - 0x1C4 - sizeof(Class_MotionState)];
    int m_DestructionState;                 // +0x578
    char m_Pad57C[0x3E];
    bool m_PlayerControlled;                // +0x5BA
};

class Class_WheeledEngine
{
public:
    float sub_004E6080();       // the roll dot product
};

// The wheeled intention record.
struct Class_WheeledIntention
{
    float m_Steering;           // +0x00
    float m_Thrust;             // +0x04
    float m_Brake;              // +0x08
    bool m_EmergencyBrake;      // +0x0C
    bool m_WantReverse;         // +0x0D
};

class CharacterObject;
class GameObject;
class ActiveVehicleObject
{
public:
    GameObject* sub_00637370(int role);     // the character with a role
};

class ScriptObject
{
public:
    virtual ~ScriptObject();
    char m_Pad04[0x1C];
};

class WheeledVehicleObject : public ScriptObject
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
    virtual bool vfunc_18();
    ActiveVehicleObject* sub_00636650();        // the active object
    const math::Vector& GetPosition() const { return m_Position; }
    char m_Pad20[0x44];
    math::Vector m_Position;    // +0x64
};

// The engine's expiry timer.
class Class_ExpiryTimer
{
public:
    bool sub_00401220() const;                      // is expired
    int sub_00401240() const;                       // time since expiry
    void sub_00401230();                            // ensure expired
    void sub_00401460(int minimum, int maximum);    // set randomly within range
    int m_Time;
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
    virtual bool vfunc_30(const Class_00437770& time);
    virtual bool vfunc_31(const Class_00437770& time);
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35(NavMesh* mesh);
    virtual int vfunc_36() const;
    virtual void vfunc_37();
    float GetDesiredSpeedMPS() const { return m_DesiredSpeedKMH / 3.6f; }
    unsigned int m_VehicleId;       // +0x20
    unsigned int m_EngageTargetId;  // +0x24
    float m_DesiredSpeedKMH;        // +0x28
    int m_LOD;                      // +0x2C
};

class CarAIBehavior : public VehicleAI
{
public:
    virtual void vfunc_35(NavMesh* mesh);
    void SetState(int state)
    {
        if (state == 8 && m_State == 2) {
            m_StateBeforeCrash = 2;
            m_CrashedControlsTime = 8.0f;
        }
        m_State = state;
        m_StateTimer = 0;
        m_RamTimer = 0;
    }
    int GetState() const { return m_State; }
    CharacterObject* GetDriver() const { return (CharacterObject*)m_Vehicle->sub_00636650()->sub_00637370(0); }
    int m_AvoidanceMode;                        // +0x030
    Class_RoadPath m_RoadPath;                  // +0x034
    math::Vector m_Destination;                 // +0x07C
    math::Vector m_LastHeading;                 // +0x088
    WheeledVehicleObject* m_Vehicle;            // +0x094
    Class_EngineVehicle* m_EngineVehicle;       // +0x098
    Class_WheeledEngine* m_WheeledEngine;       // +0x09C
    Class_WheeledIntention* m_Intention;        // +0x0A0
    unsigned int m_HeadedIntersection;          // +0x0A4
    int m_State;                                // +0x0A8
    int m_StateBeforeCrash;                     // +0x0AC
    int m_EvasionState;                         // +0x0B0
    int m_CollisionState;                       // +0x0B4
    int m_CollisionFlags;                       // +0x0B8
    int m_EvasionFlags;                         // +0x0BC
    int m_ClosestWaypoint;                      // +0x0C0
    bool m_StopForMainCharacter;                // +0x0C4
    unsigned int m_Field0C8;                    // +0x0C8
    unsigned int m_ScriptedWaypoints;           // +0x0CC
    unsigned int m_WaypointsVersion;            // +0x0D0
    int m_Laps;                                 // +0x0D4
    int m_CurrentLap;                           // +0x0D8
    int m_RaceWaypoint;                         // +0x0DC
    float m_RaceDifficulty;                     // +0x0E0
    char m_RaceSolution[0x10];                  // +0x0E4
    int m_RaceNode;                             // +0x0F4
    float m_LaneShift;                          // +0x0F8
    float m_MaxCornering;                       // +0x0FC
    float m_ApproachDistance;                   // +0x100
    float m_DistanceLeft;                       // +0x104
    float m_SpeedVariance;                      // +0x108
    float m_EvasionTimer;                       // +0x10C
    float m_ChangeLaneTimer;                    // +0x110
    float m_LowestSpeedCap;                     // +0x114
    float m_StateTimer;                         // +0x118
    float m_CrashedControlsTime;                // +0x11C
    float m_CollisionStunTime;                  // +0x120
    float m_StunImpactScale;                    // +0x124
    float m_StuckTimer;                         // +0x128
    float m_RamTimer;                           // +0x12C
    float m_LastGoalSpeed;                      // +0x130
    float m_TrafficJamTimer;                    // +0x134
    float m_StoppedTimer;                       // +0x138
    float m_HornTimer;                          // +0x13C
    int m_OverrideStopUntil;                    // +0x140
    int m_NextRayCast;                          // +0x144
    int m_SleepStartCell;                       // +0x148
    int m_SleepEndCell;                         // +0x14C
    int m_WakeUpCounter;                        // +0x150
    Class_ExpiryTimer m_HonkTimer;              // +0x154
    char m_SpeedCaps[0x10];                     // +0x158
    unsigned int m_CollisionMask[2];            // +0x168
    bool m_ObstacleAhead;                       // +0x170
    bool m_AtEndOfPath : 1;                     // +0x171
    bool m_Avoiding : 1;
    bool m_PullingOverStarted : 1;
    bool m_ObeyingSpeedLimits : 1;
    bool m_GoingToDestination : 1;
    bool m_Arrived : 1;
    bool m_ApproachingDestination : 1;
    bool m_Sleeping : 1;
    bool m_DoneScream : 1;                      // +0x172
    bool m_Stuck : 1;
    bool m_TrafficFleeing : 1;
    bool m_FleeingGunfire : 1;
    bool m_BurningAhead : 1;
    bool m_BurningBehind : 1;
};

void CarAIBehavior::vfunc_35(NavMesh* mesh)
{
    if (m_Vehicle->vfunc_18()) {
        return;
    }
    bool canSalvage = true;
    bool affected = false;
    for (int i = 0; i < m_RoadPath.Size(); i++) {
        if (m_RoadPath[i].m_NavMesh == mesh) {
            affected = true;
            if (i >= m_ClosestWaypoint) {
                canSalvage = false;
            }
        }
    }
    if (affected) {
        if (canSalvage) {
            m_AtEndOfPath = true;
            Class_00437770 time;
            vfunc_30(time);
        } else if (m_State == 4 || m_State == 3 || m_State == 6) {
            CVManager::GetInstance()->sub_004E8990(m_Vehicle);
        } else {
            SetState(1);
        }
    }
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_00 (0x005508C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAIBehavior::vfunc_00 (0x005508C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824EA8[];

class CarAIBehavior
{
public:
    virtual void* vfunc_00();
};

void* CarAIBehavior::vfunc_00()
{
    return DAT_00824EA8;
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_19 (0x00550970, 1127 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Switches object activation, saves or rebuilds path state, updates position and direction, and resets body motion when reactivating.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00550970.cpp --va 0x00550970 --bin pc --match sub_00550970@Self
// bin: pc
// what: Switches object activation, saves or rebuilds path state, updates position and direction, and resets body motion when reactivating.
// va: 0x00550970
// tool: floor-recovery
// how: read

extern "C" {extern int DAT_007CE090;extern float DAT_00746620,DAT_00746234,DAT_00730C8C;
void sub_0054C0C0(const void*,float);bool sub_004251E0(const void*,float*,int,float);}
struct Vec{float x,y,z;void scale(const volatile float& s){x=(const volatile float&)x*s;y=(const volatile float&)y*s;z=(const volatile float&)z*s;}void sub_004012A0(Vec*,const Vec*);void sub_00660640();};
struct Path;
struct Data{void sub_0044C320(Path*,int,int,int,int);void* sub_00449190(int);};
struct Elem{Vec v;Data*data;int extra;};
struct Path{int h;Elem*first;int p8;short count;short pe;char p10[12];int offsetA;char p20[8];int offsetB;char p2c[16];Data*dataA;
bool sub_0044D460();void sub_0044D820(int);void sub_0044D580(int*);
Data*last(){return first[(short)(count-1)].data;}
};
struct Timer{void sub_004BF5B0(int);void sub_0055F0E0(void*);};
struct Body{void sub_006C7BF0(void*);void sub_006C8030();};
struct Vehicle{char pad[0x28];Body*body;void sub_004D15F0();};
struct Object{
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
virtual void setPos(Vec*);
virtual void setDir(Vec*);
virtual void f31();
virtual void f32();
virtual void f33();
virtual void f34();
virtual void f35();
virtual void f36();
virtual void f37();
virtual void f38();
virtual void f39();
virtual void f40();
virtual void f41();
virtual void enable(int);
char pad4[0x30];char mat[0x20];Vec dir;int pad60;Vec pos;
};
struct Manager{bool sub_004552F0(Data*,int,int*);void sub_00454220(Vec*,int);bool sub_004541A0(int,Data**,int*);};
struct Self{char pad[0x34];Path path;char pad74[0x20];Object*object;Vehicle*vehicle;int p9c,pa0;Timer timer;int state;char padac[0x14];int index;char padc4[0x54];int v118;char pad11c[0x10];int v12c;char pad130[0x18];int keyA,keyB,tick;char pad154[0x1d];unsigned char bits;
Manager*sub_00454250();bool sub_0054C140();bool sub_0054DFA0();bool sub_0054D110(Vec*,int,int*,float*,Vec*,float*);bool sub_00550970(bool);
};
bool Self::sub_00550970(bool enabled){static int DAT_00824D90=0;
struct Work{float height;int nodeB,nodeA;Data*dataA;int step;Data*dataB;float param;Vec calc,dir,pos,tmp;}w;
Manager*m=sub_00454250();
if(!m||!vehicle||!object){v118=0;v12c=0;state=1;return false;}
if(enabled){
vehicle->sub_004D15F0();object->enable(0);
if(state==6||state==3){
if(state==6&&sub_0054C140()&&!sub_0054DFA0()){state=1;v118=0;v12c=0;return false;}
if(!path.sub_0044D460()){v118=0;v12c=0;state=1;return false;}
m->sub_004552F0(path.dataA,path.offsetA,&keyA);
m->sub_004552F0(path.last(),path.offsetB,&keyB);
m->sub_00454220(&w.tmp,keyB);object->setPos(&w.tmp);
}
}else{
w.pos=object->pos;w.dir=object->dir;
if(state!=6&&state!=3){
path.sub_0044D820(0);index=0;DAT_00824D90=DAT_00824D90%8+1;
if(DAT_00824D90){w.calc=w.dir;w.calc.scale(DAT_00746620);sub_0054C0C0(&w.calc,(float)DAT_00824D90*DAT_00746234);}
}else{
path.sub_0044D820(0);index=0;
if(!m->sub_004541A0(keyA,&w.dataA,&w.nodeA))return false;
if(!m->sub_004541A0(keyB,&w.dataB,&w.nodeB))return false;
w.dataA->sub_0044C320(&path,w.nodeA,w.nodeB,-1,1);
if(!path.sub_0044D460())return false;
w.step=1;path.sub_0044D580(&w.step);
index=0;sub_0054D110(&object->pos,path.count,&index,&w.param,&w.tmp,(float*)&w.step);
timer.sub_004BF5B0(0);
if(path.sub_0044D460()){int offset=*(volatile int*)&path.offsetB;timer.sub_0055F0E0(path.last()->sub_00449190(offset));}
path.first[(short)(index+1)].v.sub_004012A0(&w.calc,&path.first[(short)index].v);w.calc.sub_00660640();
w.pos=w.tmp;w.dir=w.calc;
}
w.height=0;if(sub_004251E0(&w.pos,&w.height,1,3.0f))w.pos.y=(const volatile float&)w.height+DAT_00730C8C;
object->setPos(&w.pos);object->setDir(&w.dir);
vehicle->body->sub_006C7BF0(object->mat);vehicle->sub_004D15F0();vehicle->body->sub_006C8030();object->enable(1);
tick=DAT_007CE090;keyA=-1;keyB=-1;
}
bits=(bits&0x7f)|((unsigned char)enabled<<7);return true;
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_31 (0x00550DE0, 48 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00550DE0
// verify: --match 'vfunc_31@CarAIBehavior@'
// what: A sleeping car AI's process: a fleeing or racing car still moves along (0x0054E5B0); returns whether it did.
// tool: Claude Opus 5.5
// Written from SPEC-025 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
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
    float sub_006605D0();                                           // normalise safely
    bool sub_00660770(const Vector& other, float tolerance) const;  // equal within a tolerance
};
template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
inline float Abs(float value)
{
    float copy = value;
    *(unsigned int*)&copy &= 0x7FFFFFFF;
    return copy;
}
}

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle
// The frame-time record.
struct Class_00437770
{
    Class_00437770(unsigned int microseconds = 0, float scale = 1.0f);
    unsigned int m_Microseconds;    // +0x00
    unsigned int m_Milliseconds;    // +0x04
    int m_Field08;
    float m_Seconds;                // +0x0C
    char m_Pad10[0x18];
};

class NavMesh;

// One element of a road path (0x14 bytes).
struct Class_RoadPathElement
{
    math::Vector m_Position;    // +0x00
    NavMesh* m_NavMesh;         // +0x0C
    int m_Field10;
};

// The road path (0x48 bytes).
class Class_RoadPath
{
public:
    virtual void vfunc_00();
    virtual bool vfunc_01();        // is valid
    int Size() const { return m_Count; }
    const Class_RoadPathElement& operator[](short i) const { return m_Elements[i]; }
    Class_RoadPathElement* m_Elements;  // +0x04
    int m_Field08;
    short m_Count;                  // +0x0C
    char m_Pad0E[0x3A];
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

// The engine vehicle's motion state.
struct Class_MotionState
{
    char m_Pad00[0x58];
    math::Vector m_HeadsUpHeading;      // +0x58 (engine +0x21C)
    char m_Pad64[0xC];
    math::Vector m_HeadsUpSpeed;        // +0x70 (engine +0x234)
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
    int GetDestructionState() const { return m_DestructionState; }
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
    char m_Pad240[0x578 - 0x1C4 - sizeof(Class_MotionState)];
    int m_DestructionState;                 // +0x578
    char m_Pad57C[0x3E];
    bool m_PlayerControlled;                // +0x5BA
};

class Class_WheeledEngine
{
public:
    float sub_004E6080();       // the roll dot product
};

// The wheeled intention record.
struct Class_WheeledIntention
{
    float m_Steering;           // +0x00
    float m_Thrust;             // +0x04
    float m_Brake;              // +0x08
    bool m_EmergencyBrake;      // +0x0C
    bool m_WantReverse;         // +0x0D
};

class CharacterObject;
class GameObject;
class ActiveVehicleObject
{
public:
    GameObject* sub_00637370(int role);     // the character with a role
};

class ScriptObject
{
public:
    virtual ~ScriptObject();
    char m_Pad04[0x1C];
};

class WheeledVehicleObject : public ScriptObject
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
    virtual bool vfunc_18();
    ActiveVehicleObject* sub_00636650();        // the active object
    const math::Vector& GetPosition() const { return m_Position; }
    char m_Pad20[0x44];
    math::Vector m_Position;    // +0x64
};

// The engine's expiry timer.
class Class_ExpiryTimer
{
public:
    bool sub_00401220() const;                      // is expired
    int sub_00401240() const;                       // time since expiry
    void sub_00401230();                            // ensure expired
    void sub_00401460(int minimum, int maximum);    // set randomly within range
    int m_Time;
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
    virtual bool vfunc_30(const Class_00437770& time);
    virtual bool vfunc_31(const Class_00437770& time);
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35(NavMesh* mesh);
    virtual int vfunc_36() const;
    virtual void vfunc_37();
    float GetDesiredSpeedMPS() const { return m_DesiredSpeedKMH / 3.6f; }
    unsigned int m_VehicleId;       // +0x20
    unsigned int m_EngageTargetId;  // +0x24
    float m_DesiredSpeedKMH;        // +0x28
    int m_LOD;                      // +0x2C
};

class CarAIBehavior : public VehicleAI
{
public:
    virtual bool vfunc_31(const Class_00437770& time);
    void sub_0054E5B0(const Class_00437770& time);     // update a fleeing car while sleeping
    int GetState() const { return m_State; }
    CharacterObject* GetDriver() const { return (CharacterObject*)m_Vehicle->sub_00636650()->sub_00637370(0); }
    int m_AvoidanceMode;                        // +0x030
    Class_RoadPath m_RoadPath;                  // +0x034
    math::Vector m_Destination;                 // +0x07C
    math::Vector m_LastHeading;                 // +0x088
    WheeledVehicleObject* m_Vehicle;            // +0x094
    Class_EngineVehicle* m_EngineVehicle;       // +0x098
    Class_WheeledEngine* m_WheeledEngine;       // +0x09C
    Class_WheeledIntention* m_Intention;        // +0x0A0
    unsigned int m_HeadedIntersection;          // +0x0A4
    int m_State;                                // +0x0A8
    int m_StateBeforeCrash;                     // +0x0AC
    int m_EvasionState;                         // +0x0B0
    int m_CollisionState;                       // +0x0B4
    int m_CollisionFlags;                       // +0x0B8
    int m_EvasionFlags;                         // +0x0BC
    int m_ClosestWaypoint;                      // +0x0C0
    bool m_StopForMainCharacter;                // +0x0C4
    unsigned int m_Field0C8;                    // +0x0C8
    unsigned int m_ScriptedWaypoints;           // +0x0CC
    unsigned int m_WaypointsVersion;            // +0x0D0
    int m_Laps;                                 // +0x0D4
    int m_CurrentLap;                           // +0x0D8
    int m_RaceWaypoint;                         // +0x0DC
    float m_RaceDifficulty;                     // +0x0E0
    char m_RaceSolution[0x10];                  // +0x0E4
    int m_RaceNode;                             // +0x0F4
    float m_LaneShift;                          // +0x0F8
    float m_MaxCornering;                       // +0x0FC
    float m_ApproachDistance;                   // +0x100
    float m_DistanceLeft;                       // +0x104
    float m_SpeedVariance;                      // +0x108
    float m_EvasionTimer;                       // +0x10C
    float m_ChangeLaneTimer;                    // +0x110
    float m_LowestSpeedCap;                     // +0x114
    float m_StateTimer;                         // +0x118
    float m_CrashedControlsTime;                // +0x11C
    float m_CollisionStunTime;                  // +0x120
    float m_StunImpactScale;                    // +0x124
    float m_StuckTimer;                         // +0x128
    float m_RamTimer;                           // +0x12C
    float m_LastGoalSpeed;                      // +0x130
    float m_TrafficJamTimer;                    // +0x134
    float m_StoppedTimer;                       // +0x138
    float m_HornTimer;                          // +0x13C
    int m_OverrideStopUntil;                    // +0x140
    int m_NextRayCast;                          // +0x144
    int m_SleepStartCell;                       // +0x148
    int m_SleepEndCell;                         // +0x14C
    int m_WakeUpCounter;                        // +0x150
    Class_ExpiryTimer m_HonkTimer;              // +0x154
    char m_SpeedCaps[0x10];                     // +0x158
    unsigned int m_CollisionMask[2];            // +0x168
    bool m_ObstacleAhead;                       // +0x170
    bool m_AtEndOfPath : 1;                     // +0x171
    bool m_Avoiding : 1;
    bool m_PullingOverStarted : 1;
    bool m_ObeyingSpeedLimits : 1;
    bool m_GoingToDestination : 1;
    bool m_Arrived : 1;
    bool m_ApproachingDestination : 1;
    bool m_Sleeping : 1;
    bool m_DoneScream : 1;                      // +0x172
    bool m_Stuck : 1;
    bool m_TrafficFleeing : 1;
    bool m_FleeingGunfire : 1;
    bool m_BurningAhead : 1;
    bool m_BurningBehind : 1;
};

bool CarAIBehavior::vfunc_31(const Class_00437770& time)
{
    bool moved = false;
    switch (m_State) {
    case 6: {
        sub_0054E5B0(time);
        moved = true;
        break;
    }
    case 3: {
        sub_0054E5B0(time);
        moved = true;
        break;
    }
    default:
        break;
    }
    return moved;
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_01 (0x00553430, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CarAIBehavior::vfunc_01 (0x00553430, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005508D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class CarAIBehavior
{
public:
    virtual void vfunc_00();
    virtual CarAIBehavior* vfunc_01(int a1);
};

CarAIBehavior* CarAIBehavior::vfunc_01(int a1)
{
    sub_005508D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CarAIBehavior::vfunc_30 (0x00554390, 828 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances timers, checks the linked body's condition, runs the current mode's update, and writes the resulting control state.
// ============================================================================
// bin: pc
// va: 0x00554390
// what: Advances timers, checks the linked body's condition, runs the current mode's update, and writes the resulting control state.
// tool: gpt-6-astra
// how: read

extern "C" float DAT_0072F994,DAT_007652E4,DAT_0075F8FC;
extern "C" double __cdecl cos(double);
struct Unk_00554390_2{char pad_00[0xc]; /* off 0x0 */ float unk0C; /* off 0xC */};
struct Vec{float x,y,z;};
struct Unk_00554390_3{char pad_00[0x64]; /* off 0x0 */ Vec unk64; /* off 0x64 */};
struct Body{void sub_006C8030();};
struct Unk_00554390_4{char pad_00[0x28]; /* off 0x0 */ Body *unk28; /* off 0x28 */ char pad_2C[0x1c]; /* off 0x2C */ float unk48; /* off 0x48 */void sub_004D15F0();float sub_004D0AB0();};
struct Unk_00554390_5{float x,y,z; /* off 0x0..0x8 */ unsigned char unk0C; /* off 0xC */ char pad_0D[3]; /* off 0xD */ int unk10; /* off 0x10 */void sub_004E6470();};
struct Unk_00554390_6{char pad_00[0x60]; /* off 0x0 */bool sub_0044D460();};
struct Unk_00554390_7{void sub_00455EE0(int,int,Unk_00554390_6*,Vec,float*,int*,int);};
extern "C" Unk_00554390_7* __cdecl sub_00454250();
struct Unk_00554390 {
 char pad_00[0x28]; /* off 0x0 */
 int unk28; /* off 0x28 */
 char pad_2C[8]; /* off 0x2C */
 char unk34[0x60]; /* off 0x34 */
 Unk_00554390_3 *unk94; /* off 0x94 */
 Unk_00554390_4 *unk98; /* off 0x98 */
 int pad_9C; /* off 0x9C */
 Unk_00554390_5 *unkA0; /* off 0xA0 */
 int pad_A4; /* off 0xA4 */
 int unkA8; /* off 0xA8 */
 int unkAC; /* off 0xAC */
 int unkB0; /* off 0xB0 */
 char pad_B4[0x24]; /* off 0xB4 */
 int unkD8; /* off 0xD8 */
 int unkDC; /* off 0xDC */
 char pad_E0[0x30]; /* off 0xE0 */
 float unk110; /* off 0x110 */
 int pad_114; /* off 0x114 */
 volatile float unk118; /* off 0x118 */
 float unk11C; /* off 0x11C */
 float unk120; /* off 0x120 */
 char pad_124[8]; /* off 0x124 */
 int unk12C; /* off 0x12C */
 char pad_130[0xc]; /* off 0x130 */
 float unk13C; /* off 0x13C */
 char pad_140[0x10]; /* off 0x140 */
 int unk150; /* off 0x150 */
 char pad_154[0x1e]; /* off 0x154 */
 unsigned char unk172; /* off 0x172 */
 bool sub_00554390(Unk_00554390_2*);
 void sub_0054C370();void sub_0054CD70(Unk_00554390_2*);void sub_0054EAD0(Unk_00554390_2*);void sub_00552700(Unk_00554390_2*);void sub_005542D0(Unk_00554390_2*);
 void sub_00553450(Unk_00554390_2*);void sub_00551420(Unk_00554390_2*);void sub_005523F0(Unk_00554390_2*);void sub_005539D0(Unk_00554390_2*);void sub_00550E10(Unk_00554390_2*,int);void sub_00551370(Unk_00554390_2*);
 void sub_0054C210(int);void sub_005503E0();
};
bool Unk_00554390::sub_00554390(Unk_00554390_2*arg0){
 if(unk150>=0){unk98->sub_004D15F0();unk98->unk28->sub_006C8030();unk150--;}
 unk118+=arg0->unk0C;
 int value=0;
 if(unkA8==3 && ((Unk_00554390_6 *)unk34)->sub_0044D460()){
  float value2=-1;
  ((Unk_00554390_7 *)sub_00454250())->sub_00455EE0(unkD8,unkDC,(Unk_00554390_6 *)unk34,unk94->unk64,&value2,&value,0);
 }
 if(unk13C>DAT_0072F994)unk13C-=arg0->unk0C;
 if(unk110>DAT_0072F994)unk110-=arg0->unk0C;
 if(unk98->sub_004D0AB0()<=DAT_0072F994){
  if(unkA8==2){unkAC=2;unk11C=8;}
  unkA8=8;unk118=0;unk12C=0;
 }
 if(unk120>DAT_0072F994)sub_0054C370();
 if(unkA8==1){unkA0->sub_004E6470();unkA0->unk0C=1;}
 else if(unkA8!=8 && unkA8!=9){
  sub_0054CD70(arg0);
  if(unk172&2)sub_0054EAD0(arg0);
  else if(unkB0)sub_00552700(arg0);
  else{
   sub_005542D0(arg0);
   switch(unkA8){
    case 2:sub_00553450(arg0);break;
    case 6:sub_00551420(arg0);break;
    case 4:sub_005523F0(arg0);break;
    case 5:sub_005539D0(arg0);break;
    case 3:sub_00550E10(arg0,value);break;
    case 7:sub_00551370(arg0);break;
    default:unkA0->sub_004E6470();break;
   }
  }
 }else{
  if(unk118>=unk11C && unkAC>0 && unkA8!=9)sub_0054C210(unkAC);
  else{
   float value3=0.5f;
   if(!((float)cos(unk118*DAT_007652E4)>DAT_0072F994))value3=-0.5f;
   unkA0->sub_004E6470();unkA0->x=value3;unkA0->y=0;unkA0->unk0C=0;unkA0->z=0.5f;
   sub_005503E0();
   if(unkAC>2){if(unk98->unk48<DAT_0075F8FC)unkA8=9;else unkA8=8;}
  }
 }
 unkA0->unk10=unk28;
 return true;
}

