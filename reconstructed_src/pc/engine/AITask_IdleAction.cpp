// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_IdleAction.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_42 (0x00510190, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleAction::vfunc_42 (0x00107850), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleAction::vfunc_42 (0x00510190, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_004F7BA0(void);

class AITask_IdleAction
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
    void sub_00447FF0(int);
};

void AITask_IdleAction::vfunc_42()
{
    sub_00447FF0(sub_004F7BA0());
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_37 (0x005101B0, 52 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005101B0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005101B0.cpp --va 0x005101B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@AITask_IdleAction@@|vfunc_37@AITask_IdleAction@' --size 52

// Same machine code as AITask_IdleAction::vfunc_37 (0x00107870), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleAction::vfunc_37 (0x005101B0, 52 bytes)

struct Object {
    void sub_0051F8E0();
};

struct Unk_005101B0 {
    char pad_00[0x154]; /* off 0x0 */
    Object *unk154;     /* off 0x154 */
};

extern "C" void __cdecl sub_00511EC0(int);

class AITask_IdleAction {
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
    int sub_0050D6C0();
    char m_pad04[0x50];
    int m_Field54; // +0x54
    char m_pad58[0x118];
    int m_Field170; // +0x170
};

void AITask_IdleAction::vfunc_37() {
    Unk_005101B0 *ptr;
    Object *obj;

    sub_00511EC0(this ? (int)&m_Field54 : 0);
    m_Field170 = 0;
    ptr = (Unk_005101B0 *)sub_0050D6C0();
    obj = ptr->unk154;
    obj->sub_0051F8E0();
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_45 (0x005102E0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleAction::vfunc_45 (0x00107930), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleAction::vfunc_45 (0x005102E0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_IdleAction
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
    virtual void* vfunc_45();
    char m_pad04[0x160];
    int m_Field164; // +0x164
};

void* AITask_IdleAction::vfunc_45()
{
    return &m_Field164;
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_46 (0x00510500, 34 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleAction::vfunc_46 (0x00107B30), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleAction::vfunc_46 (0x00510500, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005184F0(int);
};

extern "C" int __cdecl sub_00443A00(int);

class AITask_IdleAction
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
    virtual void vfunc_45();
    virtual int vfunc_46(int a1);
    char m_pad04[0x15C];
    int m_Field160; // +0x160
};

int AITask_IdleAction::vfunc_46(int a1)
{
    ((Object*)sub_00443A00(m_Field160))->sub_005184F0(a1);
    return a1;
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_47 (0x00510530, 114 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably computes a count from a linked object, reduced by a fraction when a flag is set.
// ============================================================================
// bin: pc
// va: 0x00510530
// what: Probably computes a count from a linked object, reduced by a fraction when a flag is set.
// tool: claude-haiku
class Rhs_00510530 {
public:
    int sub_00517EC0();
};

extern "C" Rhs_00510530* sub_00443A00(int a);
extern "C" int sub_00511610(int a, float b);
extern "C" float sub_004C10F0();

class Obj_00510530 {
public:
    int sub_00510530();
    char pad0[0x160];
    int m160;
    char pad1[0x178 - 0x164];
    unsigned char m178;
};

int Obj_00510530::sub_00510530() {
    Rhs_00510530* p = sub_00443A00(m160);
    int q = p->sub_00517EC0();
    int edi = sub_00511610(q, 0.3f);
    if (m178 == 0) {
        return edi;
    }
    float t = sub_004C10F0();
    int conv = (int)(t * (float)(edi + 1));
    if (edi >= conv) {
        return conv;
    }
    return edi;
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_39 (0x005105D0, 251 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Retires an idle-action task: lets go of its attract point (stops using it, cancels its reservation,
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005105D0.cpp --va 0x005105D0 --bin pc --match 'sub_005105D0@'
// bin: pc
// va: 0x005105D0
// what: Retires an idle-action task: lets go of its attract point (stops using it, cancels its reservation,
// what: stops targeting it), ends the listening animation, stops the character's behaviour and aiming.
// tool: Claude Opus 5.5
// Written from SPEC-027 (docs/cleanroom) and the game's own code.

void* __cdecl sub_00443A00(unsigned int handle);   // LookUpHandle

class ScriptObject
{
public:
    virtual void vfunc_00();
};

ScriptObject* __cdecl sub_00443A30(unsigned int id, int a2);   // find an object by its id

template <class T> inline T* FindById(unsigned int id)
{
    ScriptObject* found = sub_00443A30(id, 0);
    return dynamic_cast<T*>(found);
}

class AIBehavior : public ScriptObject
{
public:
    void sub_004FB480(bool a1, bool a2 = false);    // stop
    void sub_004F9C80(bool a1);                     // stop aiming
};

class AttractPoint
{
public:
    void sub_00517EE0(bool inUse);                  // an actor is using it
    void sub_00517E90(unsigned int taskId);         // cancel the reservation
    void sub_00517E50();                            // remove a targeter
};

// A script handle to an object; 0x004BF5B0 is its assignment.
template <class T> struct ScriptHandle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    ScriptHandle& sub_004BF5B0(T* object);
    unsigned int m_Handle;
};

class CharacterObject
{
public:
    int sub_00572250();                             // animation priority
    void sub_00574990(int a1 = 0);                  // clear the animation
    char m_Pad00[0xD8];
    unsigned int m_BehaviorId;                      // +0xD8
};

class AITaskFourth;
void __cdecl sub_00511EE0(AITaskFourth* task);      // no longer the active danger task

class AITaskPrimary
{
public:
    virtual void vfunc_00();
    char m_Pad04[0xC];
    unsigned int m_Id;                              // +0x10 the task's id
    char m_Pad14[0x38];
};

class AITaskSecond { public: virtual void vfunc_00(); };
class AITaskThird { public: virtual void vfunc_00(); };
class AITaskFourth { public: virtual void vfunc_00(); };

class AIActionTreeCreatingTask : public AITaskPrimary, public AITaskSecond, public AITaskThird, public AITaskFourth
{
public:
    CharacterObject* sub_0050D6B0() const;          // the character
    void sub_004F7C00();                            // make sure there is no tree action
    bool HasTreeAction() const { return m_TreeAction != 0; }
    void* m_TreeAction;                             // +0x58
    char m_Pad5C[0x104];
};

class AITask_IdleAction : public AIActionTreeCreatingTask
{
public:
    void sub_005105D0();
    bool sub_005103A0();                            // has the reservation
    static int sub_00510270();                      // the listen priority
    void Disengage()
    {
        m_ActiveTarget.Get()->sub_00517EE0(false);
        sub_004F7C00();
    }
    unsigned int GetId() const { return m_Id; }

    ScriptHandle<AttractPoint> m_ActiveTarget;      // +0x160
    char m_Pad164[0x14];
    bool m_SnappedAtSpawn;                          // +0x178
};

void AITask_IdleAction::sub_005105D0()
{
    if (m_ActiveTarget.Get()) {
        if (HasTreeAction())
            Disengage();
        if (sub_005103A0())
            m_ActiveTarget.Get()->sub_00517E90(GetId());
        m_ActiveTarget.Get()->sub_00517E50();
        m_ActiveTarget.sub_004BF5B0(0);
    }
    int priority = sub_0050D6B0()->sub_00572250();
    if (priority == sub_00510270())
        sub_0050D6B0()->sub_00574990();
    AIBehavior* behavior = FindById<AIBehavior>(sub_0050D6B0()->m_BehaviorId);
    behavior->sub_004FB480(true);
    behavior->sub_004F9C80(true);
    m_SnappedAtSpawn = false;
    sub_00511EE0(this);
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_34 (0x00510CA0, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleAction::vfunc_34 (0x00108350), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleAction::vfunc_34 (0x00510CA0, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00443A00(int);

class AITask_IdleAction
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
    int sub_0050D6B0(int);
    void sub_00510A20(int);
    char m_pad04[0x15C];
    int m_Field160; // +0x160
};

void AITask_IdleAction::vfunc_34()
{
    if (sub_00443A00(m_Field160)) {
        sub_00510A20(sub_0050D6B0(1));
    }
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_44 (0x00510CD0, 777 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Works out how much an idle character wants to use an attract point now: finds one assigned to it or the
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00510CD0.cpp --va 0x00510CD0 --bin pc --match 'sub_00510CD0@'
// bin: pc
// va: 0x00510CD0
// what: Works out how much an idle character wants to use an attract point now: finds one assigned to it or the
// what: best one nearby, or, with none, how much it wants to walk back to where it stood before.
// tool: Claude Opus 5.5
// Written from SPEC-028 B.1 (docs/cleanroom) and the game's own code.

#define _DLL
#include <stdlib.h>
#include <math.h>

void* __cdecl sub_00443A00(unsigned int handle);   // LookUpHandle
int __cdecl sub_004920B0(const char* name, int a2 = 0);    // the console's "get integer variable"
const char* __cdecl sub_00491F50(const char* name);        // the console's "get variable"

struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-(const Vec3& r) const { return Vec3(x - r.x, y - r.y, z - r.z); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

class AIBehavior
{
public:
    bool sub_004FA490();                            // the get-clear timer is active
};

class AttractPoint;
struct SuppressionRecord;

class AttractPoint
{
public:
    void sub_00519830(SuppressionRecord* record);   // make sure it is not suppressing
};

struct AttractPointSet
{
    AttractPoint** m_Begin;
    AttractPoint** m_End;
};

// The attract-point registry (one shared instance).
class Class_00518E30
{
public:
    bool sub_00518F00(unsigned int id, float* out);         // largest range for a character
    AttractPoint* sub_00519A80(unsigned int id);            // point assigned to a character
    bool sub_00518F40(unsigned int id);                     // the character was snapped to it
    char m_Pad00[0xC0];
    AttractPointSet m_Points;                               // +0xC0
};

Class_00518E30* __cdecl sub_00518E30();             // GetInstance

template <class T> struct ScriptHandle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class CharacterObject
{
public:
    char m_Pad00[0x10];
    unsigned int m_Id;                              // +0x10
    char m_Pad14[0x50];
    Vec3 m_Position;                                // +0x64
    char m_Pad70[0x3C];
    int m_AlertStatus;                              // +0xAC
    char m_PadB0[0x373];
    unsigned char m_ProcessedTasks : 1;             // +0x423 bit 0
};

struct PositionAndFacing
{
    PositionAndFacing(const CharacterObject& character) { sub_004014A0(character); }
    void sub_004014A0(const CharacterObject& character);
    PositionAndFacing& sub_00427260(const PositionAndFacing& other);   // assign
    Vec3 m_Position;
    Vec3 m_Direction;
};

struct ExpiryTimer
{
    bool sub_00401220();                            // has expired
    int m_Time;
};

// The file's "potential target": one pointer with inline members.
struct PotentialTarget
{
    void Reset() { m_Point = 0; }
    void Assign(AttractPoint* point) { m_Point = point; }
    AttractPoint* m_Point;
};

extern "C" PotentialTarget DAT_0082380C;

class AITaskPrimary
{
public:
    virtual void vfunc_00();
    char m_Pad04[0x48];
};

class AITaskSecond { public: virtual void vfunc_00(); };
class AITaskThird { public: virtual void vfunc_00(); };
class AITaskFourth { public: virtual void vfunc_00(); };

class AIActionTreeCreatingTask : public AITaskPrimary, public AITaskSecond, public AITaskThird, public AITaskFourth
{
public:
    CharacterObject* sub_0050D6B0() const;          // the character
    AIBehavior* sub_0050D6C0() const;               // the character's AI behaviour
    bool sub_004F7B80();                            // needs the gun-visible reaction
    int sub_004F7BA0();                             // that reaction's weight
    void* m_TreeAction;                             // +0x58
    char m_Pad5C[0x104];
};

class AITask_IdleAction : public AIActionTreeCreatingTask
{
public:
    virtual int sub_00510CD0();
    bool sub_005103A0();                                        // holds the reservation
    float sub_00510950(const AttractPoint& point) const;        // the candidate's score
    AttractPoint* sub_005106D0(const AttractPointSet& set);     // the best candidate in a set

    ScriptHandle<AttractPoint> m_ActiveTarget;      // +0x160
    char m_Pad164[0x14];
    bool m_SnappedAtSpawn;                          // +0x178
    char m_Pad179[3];
    SuppressionRecord* m_Suppression[0x10];         // +0x17C
    float m_NearMiss;                               // +0x1BC closest near miss
    Vec3 m_LastOutside;                             // +0x1C0
    PositionAndFacing m_Original;                   // +0x1CC
    ExpiryTimer m_ReturnUntil;                      // +0x1E4
    char m_Pad1E8[8];
    float m_LargestRange;                           // +0x1F0
};

int AITask_IdleAction::sub_00510CD0()
{
    int result = 0;
    DAT_0082380C.Reset();
    m_SnappedAtSpawn = false;
    int alert = sub_0050D6B0()->m_AlertStatus;
    if (alert <= 3) {
        static int noRes = sub_004920B0("gAITW_IdleActionNoRes");
        int weight = noRes;
        if (sub_0050D6C0()->sub_004FA490()) {
            static int convRespond = sub_004920B0("gAITW_IdleConvRespond") + 2;
            weight = convRespond;
        }
        if (!m_ActiveTarget.Get()) {
            AttractPoint* point = 0;
            if (!sub_0050D6B0()->m_ProcessedTasks) {
                unsigned int id = sub_0050D6B0()->m_Id;
                if (sub_00518E30()->sub_00518F00(id, &m_LargestRange))
                    m_Original.sub_00427260(PositionAndFacing(*sub_0050D6B0()));
                AttractPoint* candidate = sub_00518E30()->sub_00519A80(id);
                if (candidate) {
                    point = candidate;
                    if (sub_00518E30()->sub_00518F40(id))
                        m_SnappedAtSpawn = true;
                    point->sub_00519830((SuppressionRecord*)m_Suppression);
                }
            }
            if (!point) {
                bool search = true;
                if (m_NearMiss > 0.0f) {
                    const CharacterObject& owner = *sub_0050D6B0();
                    if ((m_LastOutside - owner.m_Position).Length() < m_NearMiss)
                        search = false;
                }
                if (search)
                    point = sub_005106D0(sub_00518E30()->m_Points);
            }
            if (point) {
                DAT_0082380C.Assign(point);
                result = weight;
            }
        } else {
            static int res = atoi(sub_00491F50("gAITW_IdleActionRes"));
            if (sub_005103A0())
                result = res;
            else if (sub_00510950(*m_ActiveTarget.Get()) >= 0.0f)
                result = weight;
        }
    }
    if (result == 0 && !m_ReturnUntil.sub_00401220()) {
        static int returnToPre = atoi(sub_00491F50("gAITW_ReturnToPreAttractPointPos"));
        result = returnToPre;
    }
    if (result > 0 && sub_004F7B80())
        return sub_004F7BA0();
    return result;
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_41 (0x00511170, 651 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the idle-action task each tick: walks the character to its attract point and uses it, or, with
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00511170.cpp --va 0x00511170 --bin pc --match 'sub_00511170@'
// bin: pc
// va: 0x00511170
// what: Runs the idle-action task each tick: walks the character to its attract point and uses it, or, with
// what: no point to use, walks back to where it stood before and turns to face the way it was facing.
// tool: Claude Fable 5.2
// Written from SPEC-028 B.2 (docs/cleanroom) and the game's own code.

void* __cdecl sub_00443A00(unsigned int handle);   // LookUpHandle

class ScriptObject
{
public:
    virtual void vfunc_00();
};

ScriptObject* __cdecl sub_00443A30(unsigned int id, int a2);   // find an object by its id

template <class T> inline T* FindById(unsigned int id)
{
    ScriptObject* found = sub_00443A30(id, 0);
    return dynamic_cast<T*>(found);
}

struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3& operator=(const Vec3& r) { x = r.x; y = r.y; z = r.z; return *this; }
    Vec3 operator-(const Vec3& r) const { return Vec3(x - r.x, y - r.y, z - r.z); }
    Vec3 operator+(const Vec3& r) const { return Vec3(x + r.x, y + r.y, z + r.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    float Dot(const Vec3& r) const { return z * r.z + y * r.y + x * r.x; }
    float LengthSquared() const { return z * z + y * y + x * x; }
};

// What "aim at" takes: a position between two words that are 0 for a plain point.
struct AimTarget
{
    AimTarget(const Vec3& position) : m_Field00(0), m_Position(position), m_Field10(0) {}
    int m_Field00;
    Vec3 m_Position;
    int m_Field10;
};

class AIBehavior : public ScriptObject
{
public:
    void sub_004FB550(const AimTarget& target, bool a2 = true);   // aim at
};

class AttractPoint
{
public:
    bool sub_00518740(const Vec3& position) const;  // within the reservation range
};

template <class T> struct ScriptHandle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class CharacterObject
{
public:
    char m_Pad00[0x54];
    Vec3 m_Direction;                               // +0x54
    char m_Pad60[4];
    Vec3 m_Position;                                // +0x64
    char m_Pad70[0x68];
    unsigned int m_BehaviorId;                      // +0xD8
};

// A position and the way something faces there.
struct PositionAndFacing
{
    PositionAndFacing(const CharacterObject& character) { sub_004014A0(character); }
    void sub_004014A0(const CharacterObject& character);
    Vec3 m_Position;
    Vec3 m_Direction;
};

struct ExpiryTimer
{
    void sub_00401200(int milliseconds);            // set
    bool sub_00401220();                            // has expired
    void sub_00401230();                            // ensure expired
    int m_Time;
};

// The file's "potential target": one pointer with inline members.
struct PotentialTarget
{
    bool HasValue() const { return m_Point != 0; }
    AttractPoint* Value() const { return m_Point; }
    AttractPoint* m_Point;
};

extern "C" PotentialTarget DAT_0082380C;

class AITaskPrimary
{
public:
    virtual void vfunc_00();
    char m_Pad04[0xC];
    unsigned int m_Id;                              // +0x10 the task's id
    char m_Pad14[0x38];
};

class AITaskSecond { public: virtual void vfunc_00(); };
class AITaskThird { public: virtual void vfunc_00(); };
class AITaskFourth { public: virtual void vfunc_00(); };

class AIActionTreeCreatingTask : public AITaskPrimary, public AITaskSecond, public AITaskThird, public AITaskFourth
{
public:
    CharacterObject* sub_0050D6B0() const;          // the character
    AIBehavior* sub_0050D6C0() const;               // the character's AI behaviour
    int sub_004F7C40();                             // test and run the tree action
    bool sub_0050EDE0();                            // may synchronise to free roaming
    bool HasTreeAction() const { return m_TreeAction != 0; }
    void* m_TreeAction;                             // +0x58
    char m_Pad5C[0x104];
};

class AITask_IdleAction : public AIActionTreeCreatingTask
{
public:
    void sub_00511170();
    AttractPoint* sub_005102F0(AttractPoint* point);            // make it the active target
    bool sub_00510200(const Vec3& position, float tolerance);  // move to a position at the standard speed
    void sub_00510990(CharacterObject* character);              // the action was completed
    void sub_00510A20(CharacterObject* character, int rule);    // the target can't be used right now
    void sub_00510FE0(AIBehavior* behavior, CharacterObject* character);   // approach the target and use it
    void RunTreeAction()
    {
        int status = sub_004F7C40();
        if (status == 2)
            sub_00510990(sub_0050D6B0());
        else if (status == 0)
            sub_00510A20(sub_0050D6B0(), 0);
    }

    ScriptHandle<AttractPoint> m_ActiveTarget;      // +0x160
    char m_Pad164[0x14];
    bool m_SnappedAtSpawn;                          // +0x178
    char m_Pad179[0x53];
    PositionAndFacing m_Original;                   // +0x1CC
    ExpiryTimer m_ReturnUntil;                      // +0x1E4
};

void AITask_IdleAction::sub_00511170()
{
    const CharacterObject& owner = *sub_0050D6B0();
    if (m_ReturnUntil.sub_00401220()
        || (m_Original.m_Position - owner.m_Position).LengthSquared() > 2500.0f)
        m_Original = owner;
    m_ReturnUntil.sub_00401200(60000);
    AIBehavior* behavior = FindById<AIBehavior>(sub_0050D6B0()->m_BehaviorId);
    if (m_ActiveTarget.Get() || DAT_0082380C.HasValue()) {
        if (!m_ActiveTarget.Get())
            sub_005102F0(DAT_0082380C.Value());
        if (!HasTreeAction()) {
            const Vec3& position = sub_0050D6B0()->m_Position;
            if (!m_ActiveTarget.Get()->sub_00518740(position))
                m_SnappedAtSpawn = false;
            bool sync = m_SnappedAtSpawn || sub_0050EDE0();
            if (sync) {
                sub_00510FE0(behavior, sub_0050D6B0());
                m_SnappedAtSpawn = false;
            }
        }
        if (HasTreeAction())
            RunTreeAction();
    } else {
        if (sub_00510200(m_Original.m_Position, 0.4f)) {
            float facing = m_Original.m_Direction.Dot(owner.m_Direction);
            if (facing >= 0.93f) {
                m_ReturnUntil.sub_00401230();
            } else {
                Vec3 ahead = m_Original.m_Position + m_Original.m_Direction * 20.0f;
                sub_0050D6C0()->sub_004FB550(ahead);
            }
        }
    }
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_00 (0x00511560, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleAction::vfunc_00 (0x00511560, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824004[];

class AITask_IdleAction
{
public:
    virtual void* vfunc_00();
};

void* AITask_IdleAction::vfunc_00()
{
    return DAT_00824004;
}

// ============================================================================
// [VERIFIED] AITask_IdleAction::vfunc_01 (0x00511570, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleAction::vfunc_01 (0x00511570, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00511590(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_IdleAction
{
public:
    virtual void vfunc_00();
    virtual AITask_IdleAction* vfunc_01(int a1);
};

AITask_IdleAction* AITask_IdleAction::vfunc_01(int a1)
{
    sub_00511590();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

