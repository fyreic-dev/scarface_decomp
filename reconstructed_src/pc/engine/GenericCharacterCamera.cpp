// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GenericCharacterCamera.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 10 of 11 functions matched (90.91%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_00 (0x00563290, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GenericCharacterCamera::vfunc_00 (0x00563290, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00825490[];

class GenericCharacterCamera
{
public:
    virtual void* vfunc_00();
};

void* GenericCharacterCamera::vfunc_00()
{
    return DAT_00825490;
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_43 (0x00563370, 71 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores two looked-up values and clears three flags, then returns false.
// ============================================================================
// bin: pc
// va: 0x00563370
// what: Stores two looked-up values and clears three flags, then returns false.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00563370.cpp --va 0x00563370 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_43@GenericCharacterCamera@@|vfunc_43@GenericCharacterCamera@' --size 71

extern "C" void __cdecl sub_00561F30(int arg0, int *out);

struct Unk_00563370 {
    char pad_00[0x1E8];   /* off 0x0 */
    int unk1E8;           /* off 0x1e8 */
    int unk1EC;           /* off 0x1ec */
    char pad_1F0[0x45];   /* off 0x1f0 */
    unsigned char unk235; /* off 0x235 */
    unsigned char unk236; /* off 0x236 */
    unsigned char unk237; /* off 0x237 */
};

extern "C" bool __fastcall sub_00563370(char *self, int unused, int arg0) {
    Unk_00563370 *obj = (Unk_00563370 *)self;
    int buf[3];
    sub_00561F30(arg0, buf);
    obj->unk1E8 = buf[1];
    obj->unk1EC = buf[2];
    bool flag = false;
    obj->unk235 = flag;
    obj->unk236 = flag;
    obj->unk237 = flag;
    return false;
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_41 (0x005633C0, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericCharacterCamera::vfunc_39 (Proto 0x001392A0), which was matched first;
// its addresses and names were swapped for this function's.
// GenericCharacterCamera::vfunc_41 (Proto 0x005633C0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GenericCharacterCamera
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
    virtual bool vfunc_41();
    char m_pad04[0x2A0];
    bool m_Field2A4; // +0x2A4
};

bool GenericCharacterCamera::vfunc_41()
{
    return m_Field2A4;
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_44 (0x005633D0, 33 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericCharacterCamera::vfunc_44 (0x00154600), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005633D0
// what: Returns a copy of the three-number vector at +0x270.
// tool: Claude Opus 5.5 (generated from the shape 'return a vector field', checked on decomp.me preset 266 by example)
struct Vector_005633D0 { float x, y, z; };

class Class_005633D0
{
public:
    Vector_005633D0 sub_005633D0();
    char m_pad00[0x270];
    Vector_005633D0 m_Field270; // +0x270
};

Vector_005633D0 Class_005633D0::sub_005633D0()
{
    return m_Field270;
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_01 (0x00563550, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GenericCharacterCamera::vfunc_01 (0x00563550, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00563280(void);
extern "C" void __cdecl sub_0043CE70(int);

class GenericCharacterCamera
{
public:
    virtual void vfunc_00();
    virtual GenericCharacterCamera* vfunc_01(int a1);
};

GenericCharacterCamera* GenericCharacterCamera::vfunc_01(int a1)
{
    sub_00563280();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_04 (0x00564D50, 71 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Updates a sub-object with a scaled value and forwards a value to a virtual handler.
// ============================================================================
// bin: pc
// va: 0x00564D50
// what: Updates a sub-object with a scaled value and forwards a value to a virtual handler.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00564D50.cpp --va 0x00564D50 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@GenericCharacterCamera@@|vfunc_04@GenericCharacterCamera@' --size 71

extern "C" float DAT_0072f3c8;

class Unk_00564D50_2 {
  public:
    void sub_004BF5B0(int arg0);
};

class Unk_00564D50 {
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
    virtual void vfunc_39(int arg0);

    void sub_00561540(int arg0);

    char pad_04[0xD0];     /* off 0x04 */
    volatile float unkD4;  /* off 0xD4 */
    char pad_D8[0x114];    /* off 0xD8 */
    float unk1EC;          /* off 0x1EC */
    char pad_1F0[0x58];    /* off 0x1F0 */
    float unk248;          /* off 0x248 */
    char pad_24C[0x3C];    /* off 0x24C */
    int unk288;            /* off 0x288 */
    Unk_00564D50_2 unk28C; /* off 0x28C */
};

class sub_00564D50_Obj {
  public:
    void sub_00564D50(int a1);
};

void sub_00564D50_Obj::sub_00564D50(int arg0) {
    Unk_00564D50 *self = (Unk_00564D50 *)this;
    Unk_00564D50_2 *ptr = &self->unk28C;
    float value;

    self->sub_00561540(arg0);
    ptr->sub_004BF5B0(0);
    self->vfunc_39(self->unk288);
    value = self->unkD4 * DAT_0072f3c8;
    self->unk248 = value;
    self->unk1EC = value;
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_38 (0x00564F10, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericCharacterCamera::vfunc_38 (0x00155690), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00564F10
// what: Says whether sub_00443A00 gives a nonzero result for the value at +0x28C.
// tool: Claude Opus 5.5 (generated from the shape 'call with a field, nonzero', checked on decomp.me preset 266 by example)
extern "C" int __cdecl sub_00443A00(int value);

class Class_00564F10
{
public:
    int sub_00564F10();
    char m_pad00[0x28C];
    int m_Field28C; // +0x28C
};

int Class_00564F10::sub_00564F10()
{
    return sub_00443A00(m_Field28C) != 0;
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_37 (0x00565640, 110 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates a stored target and forwards a looked-up value to a sub-object, marking a flag if the target changed.
// ============================================================================
// bin: pc
// va: 0x00565640
// what: Updates a stored target and forwards a looked-up value to a sub-object, marking a flag if the target changed.
// tool: claude-haiku
struct Rec_00565640 {
    char pad0[0x10];
    int m10;
};

class Mid_00565640 {
public:
    int dummy;
};

class Inner_00565640 {
public:
    void sub_004BF5B0(Mid_00565640* p);
};

extern "C" Rec_00565640* sub_00443A00(int a);
extern "C" int sub_00443A30(int a, int b);
extern "C" Mid_00565640* sub_007027CC(int a, int b, char* c, char* d, int e);
extern "C" char DAT_007b8c70[];
extern "C" char DAT_007bc520[];

class Obj_00565640 {
public:
    void sub_00565640(int a1);
    void sub_00561500(int a1);
    char pad0[0x88];
    int m88;
    char pad1[0xac - 0x8c];
    Inner_00565640 mac;
    char pad2[0x2a3 - 0xad];
    unsigned char m2a3;
};

void Obj_00565640::sub_00565640(int a1) {
    Rec_00565640* p = sub_00443A00(m88);
    if (p == 0 || a1 != sub_00443A00(m88)->m10) {
        m2a3 = 1;
    }
    int r = sub_00443A30(a1, 0);
    Mid_00565640* mid = sub_007027CC(r, 0, DAT_007b8c70, DAT_007bc520, 0);
    mac.sub_004BF5B0(mid);
    sub_00561500(a1);
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_39 (0x005656B0, 174 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005656B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005656B0.cpp --va 0x005656B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match vfunc_39@GenericCharacterCamera@@ --size 174

extern "C" int __cdecl sub_00443A00(int);
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007B8C8C[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct Unk_005656B0 {
    char pad_00[0x54]; /* off 0x0 */
    int unk54;         /* off 0x54 */
    int unk58;         /* off 0x58 */
    int unk5C;         /* off 0x5c */
};

struct Obj28C {
    void sub_004BF5B0(int);
};

class Class_005656B0 {
  public:
    void sub_005656B0(int a1);
    char m_pad00[0x10];
    int m_Field10;
    char m_pad14[0x221];
    bool m_Field235;
    char m_pad236[0x1];
    bool m_Field237;
    int m_Field238;
    int m_Field23C;
    volatile int m_Field240;
    char m_pad244[0x44];
    int m_Field288;
    int m_Field28C;
    char m_pad290[0x13];
    volatile bool m_Field2A3;
};

void Class_005656B0::sub_005656B0(int a1) {
    int value, ptr;

    ptr = sub_00443A00(a1);
    if (ptr && a1 != m_Field10 && sub_007027CC(ptr, 0, (int)DAT_007B8C70, (int)DAT_007B8C8C, 0)) {
        m_Field288 = a1;
        ((Obj28C *)&m_Field28C)->sub_004BF5B0(ptr);
    } else {
        m_Field288 = 0;
    }
    value = sub_00443A00(m_Field28C);
    if (!m_Field237 && value) {
        m_Field235 = true;
        m_Field238 = ((Unk_005656B0 *)value)->unk54;
        m_Field23C = ((Unk_005656B0 *)value)->unk58;
        m_Field240 = ((Unk_005656B0 *)value)->unk5C;
    }
    m_Field2A3 = true;
}

// ============================================================================
// [VERIFIED] GenericCharacterCamera::vfunc_08 (0x005663C0, 776 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005663C0
// verify: --match 'vfunc_08@GenericCharacterCamera@'
// what: The character camera's update before physics: follows the character's pitch and offset (snapping
// what: when asked), reads the stick, runs the current mode and the limits, then points the camera.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

#include <math.h>

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector& operator=(const Vector& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    float NormalizeSafe();
    float Magnitude() const { return sqrtf(x * x + y * y + z * z); }
    void Scale(float s)
    {
        x *= s;
        y *= s;
        z *= s;
    }
    Vector& operator-=(const Vector& o)
    {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
};
}

inline float Abs(float value)
{
    *(int*)&value &= 0x7FFFFFFF;
    return value;
}

inline float Cos(float value) { return (float)cos(value); }
inline float DegreesToRadians(float degrees) { return degrees * 3.14159265f / 180.0f; }

// Radius, heading and pitch of a direction.
class Class_00561F30_Polar
{
public:
    Class_00561F30_Polar() {}
    float m_Radius;
    float m_Horizontal;
    float m_Vertical;
};

void sub_00561F30(const math::Vector& direction, Class_00561F30_Polar& polar);

inline void ToPolar(const math::Vector& direction, float& radius, float& horizontal, float& vertical)
{
    Class_00561F30_Polar polar;
    sub_00561F30(direction, polar);
    radius = polar.m_Radius;
    horizontal = polar.m_Horizontal;
    vertical = polar.m_Vertical;
}

// The per-frame camera request.
class Class_00563500
{
public:
    void sub_00563500(float& horizontal, float& vertical) const;   // get angles
    Class_00563500();
    void SetAngles(float horizontal, float vertical);
    math::Vector sub_005634A0() const;     // get direction
    mutable math::Vector m_Direction;   // +0x00
    mutable float m_Horizontal;         // +0x0C
    mutable float m_Vertical;           // +0x10
    float m_Speed;                      // +0x14
    mutable bool m_CartesianValid;      // +0x18
    mutable bool m_PolarValid;          // +0x19
    bool m_Pitch;                       // +0x1A
};

void Class_00563500::sub_00563500(float& horizontal, float& vertical) const
{
    if (!m_PolarValid) {
        float radius;
        ToPolar(m_Direction, radius, m_Horizontal, m_Vertical);
        m_PolarValid = true;
    }
    horizontal = m_Horizontal;
    vertical = m_Vertical;
}

void Class_00563500::SetAngles(float horizontal, float vertical)
{
    m_Horizontal = horizontal;
    m_Vertical = vertical;
    m_PolarValid = true;
    m_CartesianValid = false;
}


Class_00563500::Class_00563500()
    : m_Direction(math::Vector(0.0f, 0.0f, 1.0f)), m_Horizontal(0.0f), m_Vertical(0.0f), m_Speed(0.f),
      m_CartesianValid(true), m_PolarValid(true), m_Pitch(true)
{
}

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle
bool __cdecl sub_00461D40();        // the main character is inside an interior
float __cdecl sub_00562110(float from, float to, float timeConstant, float step);
math::Vector __cdecl sub_00562180(math::Vector& from, math::Vector& to, float timeConstant, float step);

struct Class_FrameTime
{
    char m_Pad00[0xC];
    float m_Seconds;        // +0x0C
};

class CharacterObject;

class Class_GenericCharacterCamera_Input
{
public:
    void sub_00565060(float threshold, float speedUpTime, float slowDownTime, float step);
    char m_Data[0x24];
};

class GenericCharacterCamera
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
    virtual void vfunc_08(const Class_FrameTime& time);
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
    virtual void vfunc_30(const math::Vector& direction);
    float sub_005632D0(CharacterObject* character);                     // base pitch
    math::Vector sub_005645E0(CharacterObject* character);              // the offset wanted
    void sub_00565FD0(Class_00563500& output, CharacterObject* character, float step);
    void sub_00565E90(Class_00563500& output, float step);
    void sub_005647E0(Class_00563500& output, CharacterObject* character, float step);
    void sub_00565F20(Class_00563500& output, float step);
    void sub_00564990(Class_00563500& output, float step);
    void sub_005649E0(Class_00563500& output, CharacterObject* character, float step);
    void sub_00565D60(Class_00563500& output, float step);
    void sub_00564FA0(Class_00563500& output);
    void sub_005636F0(Class_00563500& output, float step);
    void sub_00563B30(Class_00563500& output, CharacterObject* character, float step);
    void sub_00563860(Class_00563500& output, CharacterObject* character, float step);
    void sub_00563D30(Class_00563500& output, CharacterObject* character, float step);
    void sub_00563FF0(Class_00563500& output, float step);
    void sub_00564150(Class_00563500& output, CharacterObject* character, float step);
    void sub_00564490(CharacterObject* character, float step);
    char m_Pad04[0xA8];
    Class_GenericCharacterCamera_Input m_Input;     // +0xAC
    char m_PadD0[0x20];
    int m_Mode;                     // +0xF0
    char m_PadF4[0xB8];
    float m_OffsetTimeConstant;     // +0x1AC
    char m_Pad1B0[0x20];
    float m_StickThreshold;         // +0x1D0
    float m_SpeedUpTime;            // +0x1D4
    float m_SlowDownTime;           // +0x1D8
    char m_Pad1DC[0xC];
    float m_LastHorizontal;         // +0x1E8
    float m_LastVertical;           // +0x1EC
    char m_Pad1F0[0x44];
    bool m_Indoors;                 // +0x234
    char m_Pad235[0x13];
    float m_BasePitch;              // +0x248
    math::Vector m_UnrotatedOffset; // +0x24C
    char m_Pad258[0x34];
    unsigned int m_Character;       // +0x28C: script handle
    char m_Pad290[0x12];
    bool m_Snap;                    // +0x2A2
    bool m_SnapRequested;           // +0x2A3
    bool m_Pad2A4;
    bool m_Tutorial;                // +0x2A5
};

void GenericCharacterCamera::vfunc_08(const Class_FrameTime& time)
{
    CharacterObject* character = (CharacterObject*)sub_00443A00(m_Character);
    if (!character) {
        return;
    }
    if (m_SnapRequested) {
        m_SnapRequested = false;
        m_Snap = true;
    }
    m_Indoors = sub_00461D40();
    float wantedPitch = sub_005632D0(character);
    math::Vector wantedOffset = sub_005645E0(character);
    if (m_Snap) {
        m_BasePitch = wantedPitch;
        m_UnrotatedOffset = wantedOffset;
    } else {
        m_BasePitch = sub_00562110(m_BasePitch, wantedPitch, m_OffsetTimeConstant, time.m_Seconds);
        m_UnrotatedOffset = sub_00562180(m_UnrotatedOffset, wantedOffset, m_OffsetTimeConstant, time.m_Seconds);
    }
    m_Input.sub_00565060(m_StickThreshold, m_SpeedUpTime, m_SlowDownTime, time.m_Seconds);
    Class_00563500 request;
    switch (m_Mode) {
    case 5:
        sub_00565FD0(request, character, time.m_Seconds);
        break;
    case 0:
        sub_00565E90(request, time.m_Seconds);
        break;
    case 1:
        sub_005647E0(request, character, time.m_Seconds);
        break;
    case 2:
        sub_00565F20(request, time.m_Seconds);
        break;
    case 4:
        sub_00565FD0(request, character, time.m_Seconds);
        break;
    case 3:
        sub_00564990(request, time.m_Seconds);
        break;
    case 6:
        sub_005649E0(request, character, time.m_Seconds);
        break;
    default:
        break;
    }
    sub_00565D60(request, time.m_Seconds);
    if (m_Tutorial) {
        sub_00564FA0(request);
        sub_005636F0(request, time.m_Seconds);
    } else {
        sub_00563B30(request, character, time.m_Seconds);
        sub_00563860(request, character, time.m_Seconds);
        sub_005636F0(request, time.m_Seconds);
        sub_00563D30(request, character, time.m_Seconds);
        sub_00563FF0(request, time.m_Seconds);
        sub_00564150(request, character, time.m_Seconds);
    }
    math::Vector direction = request.sub_005634A0();
    {
        vfunc_30(direction);
    }
    request.sub_00563500(m_LastHorizontal, m_LastVertical);
    sub_00564490(character, time.m_Seconds);
}

