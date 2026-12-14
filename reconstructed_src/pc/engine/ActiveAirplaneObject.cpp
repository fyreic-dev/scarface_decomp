// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ActiveAirplaneObject.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 14 of 15 functions matched (93.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_10 (0x00632280, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveAirplaneObject::vfunc_10 (0x00213440), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveAirplaneObject::vfunc_10 (0x00632280, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004C33D0();
};

class ActiveAirplaneObject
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
};

void ActiveAirplaneObject::vfunc_10()
{
    ((Object*)(int)this + 1656)->sub_004C33D0();
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_03 (0x00632290, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveAirplaneObject::vfunc_03 (0x00213450), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveAirplaneObject::vfunc_03 (0x00632290, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00638D50(void);

class ActiveAirplaneObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    char m_pad04[0x6F8];
    bool m_Field6FC; // +0x6FC
};

void ActiveAirplaneObject::vfunc_03()
{
    sub_00638D50();
    m_Field6FC = false;
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_18 (0x006322B0, 109 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006322B0
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// ActiveAirplaneObject::vfunc_18 (PC 0x006322B0, 109 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

class Class_004C1E40
{
public:
    Class_004C1E40(int, int);
    char m_pad00[0x60];
};

class ActiveAirplaneObject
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
    char m_pad04[0xC];
    int m_Field10; // +0x10
    char m_pad14[0x34];
    int m_Field48; // +0x48
    char m_pad4C[0x614];
    int m_Field660; // +0x660
};

void ActiveAirplaneObject::vfunc_18()
{
    m_Field10 = (int)(new Class_004C1E40((int)(&m_Field48), (int)(&m_Field660)));
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_09 (0x00632320, 113 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00632320
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// ActiveAirplaneObject::vfunc_09 (PC 0x00632320, 113 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field6E0
{
    void sub_004CB1E0(int, int);
};

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C730
{
public:
    Class_0043C730(int a1) { sub_0043C710(a1); }
    void sub_0043C710(int);
    ~Class_0043C730();
    char m_pad00[0x4];
};

class ActiveAirplaneObject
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
    void sub_00639CE0();
    char m_pad04[0x3C];
    int m_Field40; // +0x40
    char m_pad44[0x4];
    int m_Field48; // +0x48
    char m_pad4C[0x614];
    int m_Field660; // +0x660
    char m_pad664[0x7C];
    Field6E0 m_Field6E0; // +0x6E0
};

void ActiveAirplaneObject::vfunc_09()
{
    Class_0043C730 local_10(13);
    sub_00639CE0();
    m_Field6E0.sub_004CB1E0((int)(&m_Field660), (int)(&m_Field48));
    m_Field40 = (int)(&m_Field6E0);
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_00 (0x006324E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveAirplaneObject::vfunc_00 (0x006324E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00632210(void);
extern "C" void __cdecl sub_0043CE70(int);

class ActiveAirplaneObject
{
public:
    virtual ActiveAirplaneObject* vfunc_00(int a1);
};

ActiveAirplaneObject* ActiveAirplaneObject::vfunc_00(int a1)
{
    sub_00632210();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_01 (0x00632830, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveAirplaneObject::vfunc_01 (0x002136F0), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveAirplaneObject::vfunc_01 (0x00632830, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field660
{
    void sub_004C1C40(int);
};

extern "C" void __stdcall sub_0063A650(int);

class ActiveAirplaneObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
    void sub_00632500();
    char m_pad04[0x65C];
    Field660 m_Field660; // +0x660
};

void ActiveAirplaneObject::vfunc_01(int a1)
{
    sub_0063A650(a1);
    m_Field660.sub_004C1C40(a1);
    sub_00632500();
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_08 (0x00634A30, 61 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveAirplaneObject::vfunc_08 (0x00214DB0), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveAirplaneObject::vfunc_08 (0x00634A30, 61 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field660
{
    void sub_004C0380(int);
};

extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_006364F0(void);

class ActiveAirplaneObject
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
    char m_pad04[0x658];
    int m_Field65C; // +0x65C
    Field660 m_Field660; // +0x660
};

void ActiveAirplaneObject::vfunc_08()
{
    sub_006364F0();
    if (sub_00443A00(m_Field65C)) {
        m_Field660.sub_004C0380(sub_00443A00(m_Field65C) + 236);
    }
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_19 (0x00636560, 47 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes a stored byte to a sub-object routine and then to a linked interface, if one exists.
// ============================================================================
// bin: pc
// va: 0x00636560
// what: Passes a stored byte to a sub-object routine and then to a linked interface, if one exists.
// tool: claude-haiku
class Iface_00636560
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06(unsigned char b);
};

class Sub48_00636560
{
public:
    void sub_004D3D10(unsigned char b);
};

class Obj_00636560
{
public:
    char m_pad00[0x10];
    Iface_00636560* m_10;
    char m_pad14[0x34];
    int m_48;
    char m_pad4c[0x5F1];
    unsigned char m_63d;
    void sub_00636560(int a1);
};

void Obj_00636560::sub_00636560(int a1)
{
    ((Sub48_00636560*)((char*)this + 0x48))->sub_004D3D10(m_63d);
    if (m_10 != 0)
        m_10->v06(m_63d);
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_05 (0x00637060, 157 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00637060
// verify: --match 'vfunc_05@ActiveVehicleObject@'
// what: A vehicle hit another object: its engine object handles the collision (with the surface's slide,
// what: medium and high impact effects unless the other is a character) and the player's HUD health is updated.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

class DataBroker
{
public:
    static DataBroker* __cdecl sub_00430570();                  // the instance
    void sub_00431110(int key, float value, int a3 = 0);        // post a float
};

// The collision manager's attribute lookups by surface.
extern "C" void* __cdecl sub_00421DD0(int surface);     // slide effects
extern "C" void* __cdecl sub_00421E10(int surface);     // medium impacts
extern "C" void* __cdecl sub_00421E50(int surface);     // high impacts
extern "C" unsigned short __cdecl sub_00421D50(const char* name);  // surface index by name

class Class_ObjectCollision;

class Class_WorldCollision
{
public:
    bool sub_00427030();            // vehicles ignore this
    unsigned char sub_00426FE0();   // the surface index
};

// The vehicle's engine object (at +0x48).
class Class_VehicleEngine
{
public:
    bool sub_004D4BE0(Class_ObjectCollision& collision, bool reversePairing, Class_VehicleEngine* other,
                      bool isCharacter, void* slide, void* medium, void* high);
    bool sub_004D52A0(Class_WorldCollision& collision, void* slide, void* medium, void* high);
    float sub_004D0AB0();           // current health
    bool IsPlayerControlled() const { return m_PlayerControlled; }
    int m_Field00;
    char m_Pad04[0x5B6];
    bool m_PlayerControlled;        // +0x5BA
    char m_Pad5BB[0x19];
};

struct Class_VehicleObject_Script
{
    char m_Pad00[0xC8];
    int m_Type;                     // +0xC8: 3 helicopter
};

class ActiveVehicleObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual bool vfunc_05(Class_ObjectCollision& collision, bool reversePairing, Class_VehicleEngine* other, bool isCharacter);
    virtual bool vfunc_06(Class_WorldCollision& collision);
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
    Class_VehicleObject_Script* GetVehicle() const { return (Class_VehicleObject_Script*)sub_00443A00(m_Vehicle); }
    unsigned int m_LastDamager;     // +0x04
    unsigned int m_Vehicle;         // +0x08: script handle
    char m_Pad0C[0x38];
    bool m_EngineCreated;           // +0x44
    Class_VehicleEngine m_Engine;   // +0x48
    char m_Pad61C[8];
    unsigned int m_Characters[6];   // +0x624: script handles
};

bool ActiveVehicleObject::vfunc_05(Class_ObjectCollision& collision, bool reversePairing, Class_VehicleEngine* other, bool isCharacter)
{
    bool result = false;
    if (m_EngineCreated) {
        int surface = 0;
        result = m_Engine.sub_004D4BE0(collision, reversePairing, other, isCharacter,
                                       (isCharacter ? 0 : sub_00421DD0(surface)),
                                       (isCharacter ? 0 : sub_00421E10(surface)),
                                       (isCharacter ? 0 : sub_00421E50(surface)));
        if (IsPlayerControlled()) UpdateHUDHealth();
    }
    return result;
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_06 (0x00637100, 287 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00637100
// verify: --match 'vfunc_06@ActiveVehicleObject@'
// what: A vehicle hit the world: unless the surface is one vehicles ignore (or a helicopter meets a
// what: shoot-through surface), its engine object handles it with the surface's effects; the HUD health is updated.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

class DataBroker
{
public:
    static DataBroker* __cdecl sub_00430570();                  // the instance
    void sub_00431110(int key, float value, int a3 = 0);        // post a float
};

// The collision manager's attribute lookups by surface.
extern "C" void* __cdecl sub_00421DD0(int surface);     // slide effects
extern "C" void* __cdecl sub_00421E10(int surface);     // medium impacts
extern "C" void* __cdecl sub_00421E50(int surface);     // high impacts
extern "C" unsigned short __cdecl sub_00421D50(const char* name);  // surface index by name

class Class_ObjectCollision;

class Class_WorldCollision
{
public:
    bool sub_00427030();            // vehicles ignore this
    unsigned char sub_00426FE0();   // the surface index
};

// The vehicle's engine object (at +0x48).
class Class_VehicleEngine
{
public:
    bool sub_004D4BE0(Class_ObjectCollision& collision, bool reversePairing, Class_VehicleEngine* other,
                      bool isCharacter, void* slide, void* medium, void* high);
    bool sub_004D52A0(Class_WorldCollision& collision, void* slide, void* medium, void* high);
    float sub_004D0AB0();           // current health
    bool IsPlayerControlled() const { return m_PlayerControlled; }
    int m_Field00;
    char m_Pad04[0x5B6];
    bool m_PlayerControlled;        // +0x5BA
    char m_Pad5BB[0x19];
};

struct Class_VehicleObject_Script
{
    char m_Pad00[0xC8];
    int m_Type;                     // +0xC8: 3 helicopter
};

class GameObject
{
};

class CharacterObject : public GameObject
{
};

class ActiveVehicleObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual bool vfunc_05(Class_ObjectCollision& collision, bool reversePairing, Class_VehicleEngine* other, bool isCharacter);
    virtual bool vfunc_06(Class_WorldCollision& collision);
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
    Class_VehicleObject_Script* GetVehicle() const { return (Class_VehicleObject_Script*)sub_00443A00(m_Vehicle); }
    unsigned int m_LastDamager;     // +0x04
    unsigned int m_Vehicle;         // +0x08: script handle
    char m_Pad0C[0x38];
    bool m_EngineCreated;           // +0x44
    Class_VehicleEngine m_Engine;   // +0x48
    char m_Pad61C[8];
    unsigned int m_Characters[6];   // +0x624: script handles
};

bool ActiveVehicleObject::vfunc_06(Class_WorldCollision& collision)
{
    bool result = false;
    static unsigned short shootThrough = 0;
    if (0 == shootThrough) {
        shootThrough = sub_00421D50("ShootThrough");
    }
    bool ignore = (collision.sub_00427030() || (((GetVehicle()->m_Type) == 3) && (collision.sub_00426FE0() == shootThrough)));
    if (m_EngineCreated && !ignore) {
        int surface = collision.sub_00426FE0();
        result = m_Engine.sub_004D52A0(collision, sub_00421DD0(surface), sub_00421E10(surface), sub_00421E50(surface));
        for (int i = 0; i < 6; i++) {
            if (sub_00443A00(m_Characters[i])) {
                CharacterObject* character;
                GameObject* object;
                object = (GameObject*)sub_00443A00(m_Characters[i]);
                character = static_cast<CharacterObject*>(object);
            }
        }
        if (IsPlayerControlled()) UpdateHUDHealth();
    }
    return result;
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_02 (0x00638BB0, 162 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00638BB0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00638BB0.cpp --va 0x00638BB0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@ActiveAirplaneObject@@|vfunc_02@ActiveAirplaneObject@' --size 162

// Same machine code as ActiveAirplaneObject::vfunc_02 (0x00219970), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveAirplaneObject::vfunc_02 (0x00638BB0, 162 bytes)

struct Field48 {
    void sub_004D5D60(int, int);
    void sub_004D61F0(int);
};

struct Object {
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
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual int vfunc_72(int);
    bool sub_004444E0(int);
};

extern "C" char DAT_0073A460[];
extern "C" char DAT_007643EC[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_00492520(int, int, int);

class ActiveAirplaneObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    char m_pad0C[0x3C];
    Field48 m_Field48; // +0x48
    char m_pad49[0x607];
    int m_Field650; // +0x650
};

void ActiveAirplaneObject::vfunc_02(int arg0) {
    char *ptr = DAT_007643EC;

    m_Field48.sub_004D5D60((int)&ptr, arg0);
    m_Field48.sub_004D61F0(arg0);
    if (sub_00443A00(m_Field08)) {
        int value = ((Object *)sub_00443A00(m_Field08))->vfunc_72(1);
        if (value != m_Field650) {
            if (value == 1 && ((Object *)sub_00443A00(m_Field08))->sub_004444E0(24)) {
                sub_00492520(sub_00443A00(m_Field08), value, (int)DAT_0073A460);
            }
            m_Field650 = value;
        }
    }
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_07 (0x0063A030, 72 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the update step and, when its target is valid, performs cleanup and notifies its sub-objects.
// ============================================================================
// bin: pc
// va: 0x0063A030
// what: Runs the update step and, when its target is valid, performs cleanup and notifies its sub-objects.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_0063A030.cpp --va 0x0063A030 --bin pc --match 'sub_0063A030' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x0021B000 (sub_0021B000): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Unk_0063A030 {
    char pad_00[0x9C]; /* off 0x00 */
    int unk9C;         /* off 0x9C */
};

struct Field10 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
};

struct Field48 {
    void sub_004D39C0();
};

extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_00637420(void);

class Class_0063A030 {
  public:
    void sub_0063A030();
    void sub_006392F0();
    char m_pad00[0xC];       /* off 0x00 */
    Unk_0063A030 *m_Field0C; /* off 0x0C */
    Field10 *m_Field10;      /* off 0x10 */
    char m_pad14[0x30];      /* off 0x14 */
    bool m_Field44;          /* off 0x44 */
    char m_pad45[0x3];       /* off 0x45 */
    Field48 m_Field48;       /* off 0x48 */
};

void Class_0063A030::sub_0063A030() {
    sub_00637420();
    if (m_Field0C && sub_00443A00(m_Field0C->unk9C)) {
        sub_006392F0();
        if (m_Field10) {
            m_Field10->vfunc_08();
        }
        if (m_Field44) {
            m_Field48.sub_004D39C0();
        }
    }
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_16 (0x0063A900, 86 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates a handle for the stored value once, looks up its name, and runs the follow-up step on success.
// ============================================================================
// bin: pc
// va: 0x0063A900
// what: Creates a handle for the stored value once, looks up its name, and runs the follow-up step on success.
// how: read
// tool: gemini-4 (high effort)
struct SubObj_0C
{
    char m_pad00[0xD0];
    int m_FieldD0; // +0xD0
};

struct Arg_0049C970
{
    int m_00;
    unsigned char m_04;
};

extern "C" char DAT_007646A0[];
extern "C" int __cdecl sub_0049C970(Arg_0049C970*);
extern "C" int __cdecl sub_0049B8C0(const char*);

class Class_0063A900
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();

    void sub_0063A900();
    char m_pad04[0x8];
    SubObj_0C* m_Field0C; // +0x0C
    int m_Field10;        // +0x10
    int m_Field14;        // +0x14
    int m_Field18;        // +0x18
};

void Class_0063A900::sub_0063A900()
{
    if (m_Field0C->m_FieldD0 && !m_Field18)
    {
        Arg_0049C970 arg;
        arg.m_00 = m_Field0C->m_FieldD0;
        arg.m_04 = 0;
        m_Field18 = sub_0049C970(&arg);
        m_Field14 = sub_0049B8C0(DAT_007646A0);
        if (m_Field18)
        {
            v17();
        }
    }
}

// ============================================================================
// [VERIFIED] ActiveAirplaneObject::vfunc_17 (0x0063AE10, 175 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Lazily sets one field from a global, then passes stored values and a position vector to an update routine if set.
// ============================================================================
// bin: pc
// va: 0x0063AE10
// what: Lazily sets one field from a global, then passes stored values and a position vector to an update routine if set.
// how: read
// tool: glm
extern "C" {
extern const char DAT_007646A0[8];
int __cdecl sub_0049B8C0(const char*);
void __cdecl sub_0049AED0(int, int, int, int, int, char, int, int, int, int, int, float, int, int);
}
struct V3 { int x, y, z; };
struct Src { V3* sub_00636EF0(); };
struct This {
  char pad0[0x14];
  int f14;
  void* f18;
  char pad1[0x6b4 - 0x1c];
  int v[5];
  void sub_0063AE10();
};
void This::sub_0063AE10() {
  V3 local;
  char* e = (char*)this + 0x48;
  if (f18 && e) {
    if (f14 < 0) f14 = sub_0049B8C0(DAT_007646A0);
    local = *((Src*)this)->sub_00636EF0();
    sub_0049AED0((int)f18, (int)(e + 0x64), (int)&local, (int)(e + 0x54),
                 *(int*)(e + 0x1ac), (char)(*(unsigned char*)(e + 0x180) & 1),
                 v[0], v[1], v[2], v[3], v[4],
                 -*(float*)(e + 0x228), -1, 1);
  }
}

