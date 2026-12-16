// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_CopChallenge.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_44 (0x005300A0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005300A0.cpp --va 0x005300A0 --bin pc --match 'vfunc_44@AITask_CopChallenge@@|vfunc_44@AITask_CopChallenge@'
// bin: pc
// va: 0x005300A0
// unit: byte twin of xb 0x00123720 (AITask_CopChallenge::vfunc_44): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AITask_CopChallenge::vfunc_41 (Proto 0x00107FD0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CopChallenge::vfunc_44 (Proto 0x00123720, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_CopChallenge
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
    char m_pad04[0xCA];
    bool m_FieldCE; // +0xCE
};

void AITask_CopChallenge::vfunc_44()
{
    m_FieldCE = false;
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_50 (0x005300B0, 39 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005300B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005300B0.cpp --va 0x005300B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_50@AITask_CopChallenge@@|vfunc_50@AITask_CopChallenge@' --size 39

// Same machine code as AITask_CopChallenge::vfunc_47 (Proto 0x00107FE0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CopChallenge::vfunc_50 (Proto 0x005300B0, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00511EE0(int);

class AITask_CopChallenge {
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
    char m_pad04[0x54];
    int m_Field58; // +0x58
    char m_pad5C[0x70];
    bool m_FieldCC; // +0xCC
    bool m_FieldCD; // +0xCD
};

void AITask_CopChallenge::vfunc_50() {
    int value;

    if (this) {
        value = (int)(&m_Field58);
    } else {
        value = 0;
    }
    sub_00511EE0(value);
    m_FieldCC = false;
    m_FieldCD = false;
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_00 (0x005300E0, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_CopChallenge::vfunc_00 (Proto 0x00108090), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CopChallenge::vfunc_00 (Proto 0x005300E0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_CopChallenge
{
public:
    virtual bool vfunc_00();
    char m_pad04[0x73];
    bool m_Field77; // +0x77
};

bool AITask_CopChallenge::vfunc_00()
{
    return m_Field77;
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_01 (0x005300F0, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_CopChallenge::vfunc_01 (Proto 0x001080A0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CopChallenge::vfunc_01 (Proto 0x005300F0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0050D6B0();
};

class AITask_CopChallenge
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void AITask_CopChallenge::vfunc_01()
{
    ((Object*)(int)this + -88)->sub_0050D6B0();
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_46 (0x00530240, 279 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Whether a police challenge goes on: it ends when the player shoots, obeys, walks off, or the officer has waited long enough.
// ============================================================================
// bin: pc
// va: 0x00530240
// what: Whether a police challenge goes on: it ends when the player shoots, obeys, walks off, or the officer has waited long enough.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00530240.cpp --va 0x00530240 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match '?sub_00530240@AITask_CopChallenge@@' --size 279

struct Unk_00443A00 {
    char pad_00[0x64];         /* off 0x0 */
    float unk64[3];            /* off 0x64 */
    char pad_70[0x4da - 0x70]; /* off 0x70 */
    unsigned short unk4da;     /* off 0x4da */
};

struct Unk_00825A78 {
    char pad_00[0x10];        /* off 0x0 */
    int unk10;                /* off 0x10 */
    char pad_14[0x64 - 0x14]; /* off 0x14 */
    float unk64[3];           /* off 0x64 */
};

struct Unk_0080AC04 {
    char pad_00[0x2c]; /* off 0x0 */
    int unk2c;         /* off 0x2c */
};

extern "C" float DAT_0073EDEC;
extern "C" Unk_00825A78 *DAT_00825A78;
extern "C" Unk_0080AC04 *DAT_0080AC04;
extern "C" int __cdecl sub_00443A00(int);

struct S50C {
    bool sub_0050C1E0();
    int sub_0050C200();
    int sub_0050C1F0();
};

struct S30240 {
    char p0[0x20];
    int f20;
    int f24;
    char p28[0x64 - 0x28];
    S50C s64;
    char p65[0xc8 - 0x65];
    unsigned int fc8;
    unsigned char fcc;
    unsigned char fcd;
    unsigned char fce;
    bool sub_00530100();
    bool sub_00530240();
};

bool S30240::sub_00530240() {
    Unk_00443A00 *ptr = (Unk_00443A00 *)sub_00443A00(f24);
    ptr->unk4da = 2;
    if (!s64.sub_0050C1E0()) {
        if (s64.sub_0050C200() < 0x7d0) {
            int value = DAT_00825A78->unk10;
            if (s64.sub_0050C1F0() == value) {
                Unk_00443A00 *ptr2 = (Unk_00443A00 *)sub_00443A00(f24);
                ptr2->unk4da = 8;
                return false;
            }
        }
    }
    bool result = sub_00530100();
    if (fce && result) {
        float *value_ptr = &((Unk_00443A00 *)sub_00443A00(f20))->unk64[0];
        float dx = DAT_00825A78->unk64[0] - value_ptr[0];
        float dy = DAT_00825A78->unk64[1] - value_ptr[1];
        float dz = DAT_00825A78->unk64[2] - value_ptr[2];
        if (dz * dz + dy * dy + dx * dx <= DAT_0073EDEC)
            return false;
    }
    if (fcc != 0) {
        if (!result) {
            if ((int)(DAT_0080AC04->unk2c - fc8) > 0x1388)
                return false;
        } else if (fcd != 0) {
            if ((int)(DAT_0080AC04->unk2c - fc8) > 0x1f4)
                return false;
        }
    }
    return true;
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_49 (0x00530360, 172 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: A police officer starts a challenge: notes the time and whether the player is in a car, and raises a gun on a second challenge.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00530360.cpp --va 0x00530360 --bin pc --match '?sub_00530360@AITask_CopChallenge@@'
// bin: pc
// va: 0x00530360
// what: A police officer starts a challenge: notes the time and whether the player is in a car, and raises a gun on a second challenge.
// how: clean room, written from docs/cleanroom/SPEC-033-cop-challenge-taunt-and-chicken-tasks.md A.4
// tool: claude-opus-5-5

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

struct Vector
{
    float x, y, z;
};

class VehicleObject
{
public:
    bool sub_00638500(float speed);     // going at least this fast
};

class CharacterObject
{
public:
    VehicleObject* sub_005755D0();      // the character's vehicle
    void* sub_00575CE0();               // the weapon in hand
    const Vector* sub_00572E60();       // velocity
    char m_pad000[0x10];
    unsigned int m_Id;                  // +0x10
    char m_pad014[0x64 - 0x14];
    Vector m_Position;                  // +0x64
};
extern "C" CharacterObject* DAT_00825A78;   // the player's character

class AIBehaviour
{
public:
    void sub_004FA500(int priority);    // the update priority
    void sub_004F9CA0(int raise);       // raise the gun
    void sub_005021C0();                // choose a weapon
    char m_pad000[0x4DA];
    short m_Result;                     // +0x4DA
};

struct Clock
{
    char m_pad00[0x2C];
    int m_Now;                          // +0x2C
};
extern "C" Clock* DAT_0080AC04;

class StimulusRecord
{
public:
    bool sub_0050C1E0();                // empty
    unsigned int sub_0050C1F0();        // source id
    int sub_0050C200();                 // milliseconds since it came in
};

class AITask_DangerReactionTask;
extern "C" void __cdecl sub_00511EC0(AITask_DangerReactionTask* part);   // register
extern "C" void __cdecl sub_00511EE0(AITask_DangerReactionTask* part);   // unregister

class AIStructuredActionTask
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
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void sub_00530360();
    virtual void vfunc_50();
    virtual void vfunc_51();

    CharacterObject* sub_0050D6B0();    // the task's character
    AIBehaviour* sub_0050D6C0();        // the task's behaviour
    AIBehaviour* Behaviour() { return (AIBehaviour*)sub_00443A00(m_BehaviourHandle); }
    void SetResult(short result) { ((AIBehaviour*)sub_00443A00(m_BehaviourHandle))->m_Result = result; }
    char m_pad04[0x20 - 0x04];
    unsigned int m_CharacterHandle;     // +0x20
    unsigned int m_BehaviourHandle;     // +0x24
    char m_pad28[0x54 - 0x28];
};

class AIActionCustomLogicalEffectImplementor
{
public:
    virtual void CustomEffect(int number);
};

class AITask_DangerReactionTask
{
public:
    virtual bool SuggestsPoint();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float VisibleRange();
};

class AITask_CopChallenge : public AIStructuredActionTask, public AIActionCustomLogicalEffectImplementor,
                            public AITask_DangerReactionTask
{
public:
    virtual void sub_00530360();
    char m_Monitor[8];                  // +0x5C: the stimulus monitor
    StimulusRecord m_Stimulus;          // +0x64: its record
    char m_pad65[0xB8 - 0x65];
    char m_Detector[0x10];              // +0xB8
    int m_SpokeTime;                    // +0xC8
    bool m_Spoken;                      // +0xCC
    bool m_InPosition;                  // +0xCD
    bool m_SecondChallenge;             // +0xCE
    bool m_OffersDanger;                // +0xCF
    bool m_PlayerInVehicle;             // +0xD0
};

void AITask_CopChallenge::sub_00530360()
{
    sub_00511EC0(this);
    SetResult(2);
    Behaviour()->sub_004FA500(10);
    m_Spoken = false;
    m_InPosition = false;
    m_OffersDanger = false;
    m_SpokeTime = DAT_0080AC04->m_Now;
    m_PlayerInVehicle = DAT_00825A78->sub_005755D0() != 0;
    if (m_SecondChallenge && sub_0050D6B0()->sub_00575CE0()) {
        sub_0050D6C0()->sub_004F9CA0(1);
        m_OffersDanger = true;
    }
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_00 (0x00530410, 240 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: The police challenge's scripted steps: note that the officer spoke, draw a gun, note being in position, or warn people nearby.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00530410.cpp --va 0x00530410 --bin pc --match '?sub_00530410@AITask_CopChallenge@@'
// bin: pc
// va: 0x00530410
// what: The police challenge's scripted steps: note that the officer spoke, draw a gun, note being in position, or warn people nearby.
// how: clean room, written from docs/cleanroom/SPEC-033-cop-challenge-taunt-and-chicken-tasks.md A.5
// tool: claude-opus-5-5

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

struct Matrix
{
    float m[4][4];
};

struct Vector
{
    float x, y, z;
    void sub_006606D0(const Matrix& transform);     // Transform
};

class VehicleObject
{
public:
    bool sub_00638500(float speed);     // going at least this fast
    Vector sub_00636850(unsigned int locator);      // a locator's offset
    char m_pad000[0x34];
    Matrix m_Transform;                 // +0x34
};

class CharacterObject
{
public:
    VehicleObject* sub_005755D0();      // the character's vehicle
    void* sub_00575CE0();               // the weapon in hand
    const Vector* sub_00572E60();       // velocity
    char m_pad000[0x10];
    unsigned int m_Id;                  // +0x10
    char m_pad014[0x64 - 0x14];
    Vector m_Position;                  // +0x64
};
extern "C" CharacterObject* DAT_00825A78;   // the player's character

class AIBehaviour
{
public:
    void sub_004FA500(int priority);    // the update priority
    void sub_004F9CA0(int raise);       // raise the gun
    void sub_005021C0();                // choose a weapon
    char m_pad000[0x4DA];
    short m_Result;                     // +0x4DA
};

struct Clock
{
    char m_pad00[0x2C];
    int m_Now;                          // +0x2C
};
extern "C" Clock* DAT_0080AC04;

// A position record: a character id, or a callback that fills a position.
class PositionRecord
{
public:
    void sub_004015D0();                // finish setting it up
    unsigned int m_Id;                  // +0x00
    int m_04;
    int m_08;
    int m_0C;
    bool (__cdecl* m_Callback)(Vector* position, int unused);   // +0x10
};

class StimulusRecord
{
public:
    bool sub_0050C1E0();                // empty
    unsigned int sub_0050C1F0();        // source id
    int sub_0050C200();                 // milliseconds since it came in
};

class AITask_DangerReactionTask;
extern "C" void __cdecl sub_00511EC0(AITask_DangerReactionTask* part);   // register
extern "C" void __cdecl sub_00511EE0(AITask_DangerReactionTask* part);   // unregister

class AIStructuredActionTask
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
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();

    CharacterObject* sub_0050D6B0();    // the task's character
    AIBehaviour* sub_0050D6C0();        // the task's behaviour
    AIBehaviour* Behaviour() { return (AIBehaviour*)sub_00443A00(m_BehaviourHandle); }
    void SetResult(short result) { ((AIBehaviour*)sub_00443A00(m_BehaviourHandle))->m_Result = result; }
    char m_pad04[0x20 - 0x04];
    unsigned int m_CharacterHandle;     // +0x20
    unsigned int m_BehaviourHandle;     // +0x24
    char m_pad28[0x54 - 0x28];
};

class AIActionCustomLogicalEffectImplementor
{
public:
    virtual void sub_00530410(int number);     // a custom effect by number
};

class AITask_DangerReactionTask
{
public:
    virtual bool SuggestsPoint();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float VisibleRange();
};

class AITask_CopChallenge : public AIStructuredActionTask, public AIActionCustomLogicalEffectImplementor,
                            public AITask_DangerReactionTask
{
public:
    virtual void sub_00530410(int number);
    char m_Monitor[8];                  // +0x5C: the stimulus monitor
    StimulusRecord m_Stimulus;          // +0x64: its record
    char m_pad65[0xB8 - 0x65];
    char m_Detector[0x10];              // +0xB8
    int m_SpokeTime;                    // +0xC8
    bool m_Spoken;                      // +0xCC
    bool m_InPosition;                  // +0xCD
    bool m_SecondChallenge;             // +0xCE
    bool m_OffersDanger;                // +0xCF
    bool m_PlayerInVehicle;             // +0xD0
};



struct DeliveryRecord
{
    DeliveryRecord() {}
    DeliveryRecord(const DeliveryRecord& other);
    ~DeliveryRecord();
    static DeliveryRecord Instant();
    int m_Words[4];
};
DeliveryRecord __cdecl sub_004FA690();     // instant delivery
void __cdecl sub_005084A0(int kind, PositionRecord& where, float range, int a4, int a5, int a6, DeliveryRecord delivery);
void __cdecl sub_0063EFC0();

void AITask_CopChallenge::sub_00530410(int number)
{
    switch (number) {
    case 0:
        m_Spoken = true;
        m_SpokeTime = DAT_0080AC04->m_Now;
        if (m_PlayerInVehicle)
            sub_0063EFC0();
        break;
    case 1:
        if (!sub_0050D6B0()->sub_00575CE0())
            sub_0050D6C0()->sub_005021C0();
        sub_0050D6C0()->sub_004F9CA0(1);
        m_OffersDanger = true;
        break;
    case 2:
        m_InPosition = true;
        break;
    case 3: {
        PositionRecord where;
        where.m_Id = sub_0050D6B0()->m_Id;
        where.m_Callback = 0;
        where.sub_004015D0();
        sub_005084A0(0x23, where, 40.0f, 0, 0, 0, sub_004FA690());
        break;
    }
    }
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_48 (0x005305F0, 758 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds a composite AI action using context-dependent dialogue and position, owner modes 0 through 3, and a step with value 3000.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005305F0.cpp --va 0x005305F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_005305F0@Owner
// bin: pc
// what: Builds a composite AI action using context-dependent dialogue and position, owner modes 0 through 3, and a step with value 3000.
// va: 0x005305F0
// tool: floor-recovery
// how: read

struct Text;
extern "C" Text* __cdecl sub_0049BB10(Text*,const char*);
struct Class_006EBBD0 {
 char data[12];
 void sub_006EB7A0(const char*,int);
 void sub_006EB9D0(const Class_006EBBD0*);
 void sub_006EBBD0();
 Class_006EBBD0(){}
 Class_006EBBD0(const char*s,int n){sub_006EB7A0(s,n);}
 ~Class_006EBBD0(){sub_006EBBD0();}
};
struct Text { Class_006EBBD0 a; int f0c; Class_006EBBD0 b; char pad[12]; int f28;
 Text(const char*s){sub_0049BB10(this,s);}
};
struct Ref {
 int id,x,y,z; void*fn;
 void sub_004015D0();
 Ref(){}
 Ref(int n,void*f=0){id=n;fn=f;}
 const Ref& refresh(){sub_004015D0();return *this;}
};
struct Param { int a; float b; Param(int,float); };
struct Scene {
 int sub_00529840(const Ref*,float,Param*,int);
 int sub_005299A0(const Text*,int);
 int sub_00529DD0(void*,int);
 int sub_00529BE0(int);
 int sub_00529600(int,int,int);
 int sub_00529F10(const Ref*,float,int);
 int sub_00529710(int);
 int sub_005296A0(int,int,int);
};
struct Manager {
 char pad[16]; int id;
 int sub_005755D0();
 int sub_00575CE0();
};
extern "C" {
 extern Manager* DAT_00825a78;
 extern const char DAT_00743198[], DAT_00743184[], DAT_00743170[], DAT_00743160[], DAT_00743154[];
 void sub_00530500();
 Param __cdecl sub_005709A0(int,float);
 float __cdecl sub_005709E0();
}

struct Owner {
 int sub_005305F0(Scene*);
 void* base(){return this?(char*)this+0x54:0;}
 __forceinline void label(Text& caption){if(DAT_00825a78->sub_00575CE0()) {caption.a.sub_006EB9D0(&Class_006EBBD0(*((char*)this+0xce)?DAT_00743170:DAT_00743160,0));}else if(*((char*)this+0xce)){caption.a.sub_006EB9D0(&Class_006EBBD0(DAT_00743154,0));}}
};
int Owner::sub_005305F0(Scene* scene) {
 int found=DAT_00825a78->sub_005755D0();
 Text caption(DAT_00743198);
 if(found) {caption.a.sub_006EB9D0(&Class_006EBBD0(DAT_00743184,0));} else {label(caption);}
 Ref position=found ? Ref(0,(void*)sub_00530500).refresh() : Ref(DAT_00825a78->id).refresh();
 
 int a0=scene->sub_00529840(&position,12.0f,&sub_005709A0(2,1.0f),1);
 int a1=scene->sub_005299A0(&caption,0);
 int a2=scene->sub_00529DD0(base(),1);
 int a3=scene->sub_00529DD0(base(),0);
 
 int a4=scene->sub_00529840(&position,2.5f,&sub_005709A0(2,1.0f),1);
 int a5=scene->sub_00529DD0(base(),2);
 int a6=scene->sub_00529BE0(3000);
 int c1=scene->sub_00529600(a1,a2,a3);
 int c2=scene->sub_00529600(c1,a4,a5);
 int c3=scene->sub_00529600(a0,c2,a6);
 int c4=scene->sub_00529F10(&Ref(DAT_00825a78->id).refresh(),sub_005709E0(),c3);
 int c5=scene->sub_00529710(scene->sub_00529DD0(base(),3));
 return scene->sub_005296A0(c4,c5,2);
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_00 (0x005309A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CopChallenge::vfunc_00 (0x005309A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008242F0[];

class AITask_CopChallenge
{
public:
    virtual void* vfunc_00();
};

void* AITask_CopChallenge::vfunc_00()
{
    return DAT_008242F0;
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_03 (0x005309B0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CopChallenge::vfunc_03 (0x005309B0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00737760;

class AITask_CopChallenge
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual float vfunc_03();
};

float AITask_CopChallenge::vfunc_03()
{
    return DAT_00737760;
}

// ============================================================================
// [VERIFIED] AITask_CopChallenge::vfunc_01 (0x005309C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_CopChallenge::vfunc_01 (0x005309C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005309E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_CopChallenge
{
public:
    virtual void vfunc_00();
    virtual AITask_CopChallenge* vfunc_01(int a1);
};

AITask_CopChallenge* AITask_CopChallenge::vfunc_01(int a1)
{
    sub_005309E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

