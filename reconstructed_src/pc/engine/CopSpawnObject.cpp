// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CopSpawnObject.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 9 of 10 functions matched (90.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_04 (0x005F3680, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// CopSpawnObject::vfunc_04 (0x005F3680, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006043A0(void);

class CopSpawnObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
};

void CopSpawnObject::vfunc_04()
{
    sub_006043A0();
}

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_40 (0x005F3C10, 339 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F3C10
// verify: --match 'vfunc_40@CopSpawnObject@'
// what: A cop spawner's object was culled: the matching spawned count goes down (DEA van, which also leaves
// what: the vans-out list, SWAT van or car; SWAT, DEA or beat cop; helicopter).
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

class CVTemplate;

// A template record the spawners load.
class CVLoadObject
{
public:
    bool IsLoaded() const { return (m_State & 0x7F) == 0; }
    CVTemplate* sub_006E9820();     // the streamed template
    char m_Pad00[0x16];
    unsigned char m_State;      // +0x16
};

class GameObject
{
public:
    virtual void vfunc_00();
};

class VehicleObject : public GameObject
{
public:
    CVTemplate* GetTemplate() const { return m_Template; }
    char m_Pad04[0xA8];
    CVTemplate* m_Template;     // +0xAC
};

class CharacterObject : public GameObject
{
public:
    CVTemplate* GetTemplate() const { return m_Template; }
    char m_Pad04[0xB0];
    CVTemplate* m_Template;     // +0xB4
};

class GameSimObject : public GameObject
{
public:
    void sub_0065AE30(void* spawner);       // set the spawner
};

class SpawnObject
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
    virtual void vfunc_40(GameObject* object, int type);
    virtual void vfunc_41(GameObject* object, int type);
    static unsigned int __cdecl sub_006043C0();     // start a timer
    char m_Pad04[0x74];
};

class CopSpawnObject : public SpawnObject
{
public:
    void vfunc_40(GameObject* object, int type);
    void vfunc_41(GameObject* object, int type);
    bool m_TemplatesFound;          // +0x78
    CVLoadObject* m_Cops[3];        // +0x7C
    bool m_CopsAcquired[3];         // +0x88
    CVLoadObject* m_PatrolCar;      // +0x8C
    bool m_PatrolCarAcquired;       // +0x90
    CVLoadObject* m_SWATVan;        // +0x94
    bool m_SWATVanAcquired;         // +0x98
    CVLoadObject* m_DEAVan;         // +0x9C
    bool m_DEAVanAcquired;          // +0xA0
    CVLoadObject* m_SWAT[2];        // +0xA4
    bool m_SWATAcquired[2];         // +0xAC
    CVLoadObject* m_DEA[2];         // +0xB0
    bool m_DEAAcquired[2];          // +0xB8
    CVLoadObject* m_Helicopter;     // +0xBC
    bool m_HelicopterAcquired;      // +0xC0
    GameObject* m_DEAVans[2];       // +0xC4: the DEA vans out now
    int m_Counts[6];                // +0xCC
    int m_CopsSpawned;              // +0xE4
    int m_CarsSpawned;              // +0xE8
    int m_SWATVansSpawned;          // +0xEC
    int m_DEAVansSpawned;           // +0xF0
    int m_HelicoptersSpawned;       // +0xF4
    int m_SWATSpawned;              // +0xF8
    int m_DEASpawned;               // +0xFC
    int m_Waiting[5];               // +0x100
    unsigned int m_DEATimer;        // +0x114
    float m_TimeBeforeDEA;          // +0x118
    bool m_SpawnDEA;                // +0x11C
    unsigned int m_HelicopterTimer; // +0x120
    bool m_SpawnHelicopter;         // +0x124
};

void CopSpawnObject::vfunc_40(GameObject* object, int type)
{
    if (type == 1) {
        CVTemplate* vehicleTemplate = static_cast<VehicleObject*>(object)->GetTemplate();
        if (m_DEAVan->IsLoaded() && vehicleTemplate == m_DEAVan->sub_006E9820()) {
            m_DEAVansSpawned--;
            bool matched = false;
            for (int i = 0; i < 2; i++) {
                if (m_DEAVans[i] == object) {
                    m_DEAVans[i] = 0;
                    matched = true;
                    break;
                }
            }
        } else if (m_SWATVan->IsLoaded() && vehicleTemplate == m_SWATVan->sub_006E9820()) {
            m_SWATVansSpawned--;
        } else {
            m_CarsSpawned--;
        }
    } else if (type == 0) {
        CVTemplate* characterTemplate = static_cast<CharacterObject*>(object)->GetTemplate();
        bool swat = false;
        bool dea = false;
        for (int i = 0; i < 2; i++) {
            if (m_SWAT[i]->IsLoaded() && characterTemplate == m_SWAT[i]->sub_006E9820()) {
                swat = true;
            }
        }
        if (!swat) {
            for (int i = 0; i < 2; i++) {
                if (m_DEA[i]->IsLoaded() && characterTemplate == m_DEA[i]->sub_006E9820()) {
                    dea = true;
                }
            }
        }
        swat ? m_SWATSpawned-- : dea ? m_DEASpawned-- : m_CopsSpawned--;
    } else if (type == 4) {
        m_HelicoptersSpawned--;
    }
}

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_41 (0x005F3D70, 302 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F3D70
// verify: --match 'vfunc_41@CopSpawnObject@'
// what: A cop spawner's object was killed: the matching spawned count goes down (DEA van, which also leaves
// what: the vans-out list, or car; SWAT or beat cop; helicopter, which restarts its timer); the object forgets its spawner.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

class CVTemplate;

// A template record the spawners load.
class CVLoadObject
{
public:
    bool IsLoaded() const { return (m_State & 0x7F) == 0; }
    CVTemplate* sub_006E9820();     // the streamed template
    char m_Pad00[0x16];
    unsigned char m_State;      // +0x16
};

class GameObject
{
public:
    virtual void vfunc_00();
};

class VehicleObject : public GameObject
{
public:
    CVTemplate* GetTemplate() const { return m_Template; }
    char m_Pad04[0xA8];
    CVTemplate* m_Template;     // +0xAC
};

class CharacterObject : public GameObject
{
public:
    CVTemplate* GetTemplate() const { return m_Template; }
    char m_Pad04[0xB0];
    CVTemplate* m_Template;     // +0xB4
};

class GameSimObject : public GameObject
{
public:
    void sub_0065AE30(void* spawner);       // set the spawner
};

class SpawnObject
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
    virtual void vfunc_40(GameObject* object, int type);
    virtual void vfunc_41(GameObject* object, int type);
    static unsigned int __cdecl sub_006043C0();     // start a timer
    char m_Pad04[0x74];
};

class CopSpawnObject : public SpawnObject
{
public:
    void vfunc_40(GameObject* object, int type);
    void vfunc_41(GameObject* object, int type);
    bool m_TemplatesFound;          // +0x78
    CVLoadObject* m_Cops[3];        // +0x7C
    bool m_CopsAcquired[3];         // +0x88
    CVLoadObject* m_PatrolCar;      // +0x8C
    bool m_PatrolCarAcquired;       // +0x90
    CVLoadObject* m_SWATVan;        // +0x94
    bool m_SWATVanAcquired;         // +0x98
    CVLoadObject* m_DEAVan;         // +0x9C
    bool m_DEAVanAcquired;          // +0xA0
    CVLoadObject* m_SWAT[2];        // +0xA4
    bool m_SWATAcquired[2];         // +0xAC
    CVLoadObject* m_DEA[2];         // +0xB0
    bool m_DEAAcquired[2];          // +0xB8
    CVLoadObject* m_Helicopter;     // +0xBC
    bool m_HelicopterAcquired;      // +0xC0
    GameObject* m_DEAVans[2];       // +0xC4: the DEA vans out now
    int m_Counts[6];                // +0xCC
    int m_CopsSpawned;              // +0xE4
    int m_CarsSpawned;              // +0xE8
    int m_SWATVansSpawned;          // +0xEC
    int m_DEAVansSpawned;           // +0xF0
    int m_HelicoptersSpawned;       // +0xF4
    int m_SWATSpawned;              // +0xF8
    int m_DEASpawned;               // +0xFC
    int m_Waiting[5];               // +0x100
    unsigned int m_DEATimer;        // +0x114
    float m_TimeBeforeDEA;          // +0x118
    bool m_SpawnDEA;                // +0x11C
    unsigned int m_HelicopterTimer; // +0x120
    bool m_SpawnHelicopter;         // +0x124
};

void CopSpawnObject::vfunc_41(GameObject* object, int type)
{
    if (type == 1) {
        CVTemplate* vehicleTemplate = static_cast<VehicleObject*>(object)->GetTemplate();
        if (m_DEAVan->IsLoaded() && vehicleTemplate == m_DEAVan->sub_006E9820()) {
            m_DEAVansSpawned--;
            bool matched = false;
            for (int i = 0; i < 2; i++) {
                if (m_DEAVans[i] == object) {
                    m_DEAVans[i] = 0;
                    matched = true;
                    break;
                }
            }
        } else {
            m_CarsSpawned--;
        }
    } else if (type == 0) {
        CVTemplate* characterTemplate = static_cast<CharacterObject*>(object)->GetTemplate();
        bool swat = false;
        for (int i = 0; i < 2; i++) {
            if (m_SWAT[i]->IsLoaded() && characterTemplate == m_SWAT[i]->sub_006E9820()) {
                swat = true;
            }
        }
        swat ? m_SWATSpawned-- : m_CopsSpawned--;
    } else if (type == 4) {
        m_HelicoptersSpawned--;
        m_HelicopterTimer = SpawnObject::sub_006043C0();
    }
    ((GameSimObject*)object)->sub_0065AE30(0);
}

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_00 (0x005F48C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CopSpawnObject::vfunc_00 (0x005F48C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BEEC[];

class CopSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* CopSpawnObject::vfunc_00()
{
    return DAT_0082BEEC;
}

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_37 (0x005F48D0, 244 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F48D0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F48D0.cpp --va 0x005F48D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@CopSpawnObject@@|vfunc_37@CopSpawnObject@' --size 244

// Same machine code as CopSpawnObject::vfunc_37 (0x001DC440), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Cleans up the cop spawner: lets go of each held spawned object that is finished or gone and deletes its script object.
// origin-how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct Unk_005F48D0_3 {
    int sub_00444DE0();
};

struct Unk_005F48D0_2 {
    char pad_00[0x16];   /* off 0x0 */
    unsigned char unk16; /* off 0x16 */
    int sub_005F74F0();
    int sub_005F76A0(unsigned int);
};

struct Unk_005F48D0 {
    void sub_005F3690(unsigned int);
    void sub_005F3810(unsigned int);
    int sub_005F3980(unsigned int);
    char pad_00[0x8C];      /* off 0x0 */
    Unk_005F48D0_2 *unk8C;  /* off 0x8C */
    unsigned char unk90;    /* off 0x90 */
    char pad_91[0x3];       /* off 0x91 */
    Unk_005F48D0_2 *unk94;  /* off 0x94 */
    unsigned char unk98;    /* off 0x98 */
    char pad_99[0x3];       /* off 0x99 */
    Unk_005F48D0_2 *unk9C;  /* off 0x9C */
    unsigned char unkA0;    /* off 0xA0 */
    char pad_A1[0x1B];      /* off 0xA1 */
    Unk_005F48D0_2 *unkBC;  /* off 0xBC */
    unsigned char unkC0;    /* off 0xC0 */
    char pad_C1[0x8B];      /* off 0xC1 */
    Unk_005F48D0_3 *unk14C; /* off 0x14C */
};

extern "C" void __fastcall sub_005F48D0(char *self, int edx_unused) {
    Unk_005F48D0 *obj = (Unk_005F48D0 *)self;
    Unk_005F48D0_2 *ptr;
    Unk_005F48D0_3 *ptr3;

    obj->sub_005F3690(0);
    if (obj->unk90 != 0) {
        ptr = obj->unk8C;
        if ((ptr->unk16 & 0x7F) != 0 || ptr->sub_005F74F0() == 0) {
            obj->unk8C->sub_005F76A0(32);
            obj->unk90 = 0;
        }
    }
    if (obj->unk98 != 0) {
        ptr = obj->unk94;
        if ((ptr->unk16 & 0x7F) != 0 || ptr->sub_005F74F0() == 0) {
            obj->unk94->sub_005F76A0(32);
            obj->unk98 = 0;
        }
    }
    if (obj->unkA0 != 0) {
        ptr = obj->unk9C;
        if ((ptr->unk16 & 0x7F) != 0 || ptr->sub_005F74F0() == 0) {
            obj->unk9C->sub_005F76A0(32);
            obj->unkA0 = 0;
        }
    }
    obj->sub_005F3810(0);
    obj->sub_005F3980(0);
    if (obj->unkC0 != 0) {
        ptr = obj->unkBC;
        if ((ptr->unk16 & 0x7F) != 0 || ptr->sub_005F74F0() == 0) {
            obj->unkBC->sub_005F76A0(32);
            obj->unkC0 = 0;
        }
    }
    ptr3 = obj->unk14C;
    if (ptr3 != 0) {
        ptr3->sub_00444DE0();
        obj->unk14C = 0;
    }
}

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_39 (0x005F5FA0, 121 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably returns a speed or range threshold chosen by mode, with a fallback value when an extra check fails.
// ============================================================================
// bin: pc
// va: 0x005F5FA0
// what: Probably returns a speed or range threshold chosen by mode, with a fallback value when an extra check fails.
// tool: claude-haiku
extern "C" char DAT_0072fa40[];

extern "C" int __cdecl sub_0063F7B0(void);

class Obj
{
public:
    Obj* sub_00636650(int a1);
    Obj* sub_00637370();
    char m_pad00[0xac];
    int m_FieldAC; // +0xAC
};

extern "C" float __stdcall sub_005F5FA0(Obj* obj, int mode)
{
    float v = 120.0f;
    if (mode == 0) {
        if (obj->m_FieldAC >= 4) {
            v = 100.0f;
        }
    } else if (mode == 1) {
        Obj* p = obj->sub_00636650(0);
        p = p->sub_00637370();
        if (p && p->m_FieldAC >= 4) {
            v = 200.0f;
        }
    } else if (mode == 4) {
        v = 600.0f;
    }
    int r = sub_0063F7B0();
    if (r <= 0) {
        return *(float*)DAT_0072fa40;
    }
    return v;
}

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_42 (0x005F6020, 103 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F6020
// verify: --match 'vfunc_42@CopSpawnObject@'
// what: Whether the cop spawner is still loading any of its templates: cops, the patrol car, SWAT, the
// what: DEA van or the helicopter.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

// A template record the spawners load.
class CVLoadObject
{
public:
    bool IsLoaded() const { return (m_State & 0x7F) == 0; }
    char m_Pad00[0x16];
    unsigned char m_State;      // +0x16
};

class CopSpawnObject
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
    virtual bool vfunc_42();
    bool sub_005F3EA0();        // cops still loading
    bool sub_005F3EE0();        // SWAT still loading
    bool PatrolCarLoading()
    {
        bool stillLoading = false;
        if (m_PatrolCarAcquired) {
            stillLoading = !m_PatrolCar->IsLoaded();
        }
        return stillLoading;
    }
    bool DEAVanLoading()
    {
        bool stillLoading = false;
        if (m_DEAVanAcquired) {
            stillLoading = !m_DEAVan->IsLoaded();
        }
        return stillLoading;
    }
    bool HelicopterLoading()
    {
        bool stillLoading = false;
        if (m_HelicopterAcquired) {
            stillLoading = !m_Helicopter->IsLoaded();
        }
        return stillLoading;
    }
    char m_Pad04[0x78];
    CVLoadObject* m_Cops[3];        // +0x7C
    bool m_CopsAcquired[3];         // +0x88
    CVLoadObject* m_PatrolCar;      // +0x8C
    bool m_PatrolCarAcquired;       // +0x90
    char m_Pad91[0xB];
    CVLoadObject* m_DEAVan;         // +0x9C
    bool m_DEAVanAcquired;          // +0xA0
    CVLoadObject* m_SWAT[2];        // +0xA4
    bool m_SWATAcquired[2];         // +0xAC
    char m_PadAE[0xE];
    CVLoadObject* m_Helicopter;     // +0xBC
    bool m_HelicopterAcquired;      // +0xC0
};

// The two loading tests with loops, which the game calls (defined before their caller, as here, so the
// compiler knows they leave ecx alone).
bool CopSpawnObject::sub_005F3EA0()
{
    bool stillLoading = false;
    for (int i = 0; i < 3; i++) {
        if (m_CopsAcquired[i]) {
            stillLoading = !m_Cops[i]->IsLoaded();
            if (stillLoading) {
                break;
            }
        }
    }
    return stillLoading;
}

bool CopSpawnObject::sub_005F3EE0()
{
    bool stillLoading = false;
    for (int i = 0; i < 2; i++) {
        if (m_SWATAcquired[i]) {
            stillLoading = !m_SWAT[i]->IsLoaded();
            if (stillLoading) {
                break;
            }
        }
    }
    return stillLoading;
}

bool CopSpawnObject::vfunc_42()
{
    return (sub_005F3EA0() || PatrolCarLoading() || sub_005F3EE0() || DEAVanLoading() || HelicopterLoading());
}

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_01 (0x005F6220, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CopSpawnObject::vfunc_01 (0x005F6220, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F6090(void);
extern "C" void __cdecl sub_0043CE70(int);

class CopSpawnObject
{
public:
    virtual void vfunc_00();
    virtual CopSpawnObject* vfunc_01(int a1);
};

CopSpawnObject* CopSpawnObject::vfunc_01(int a1)
{
    sub_005F6090();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CopSpawnObject::vfunc_45 (0x00680D40, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CopSpawnObject::vfunc_43 (Proto 0x00214440), which was matched first;
// its addresses and names were swapped for this function's.
// CopSpawnObject::vfunc_45 (Proto 0x00680D40, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CopSpawnObject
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
    virtual int vfunc_45();
};

int CopSpawnObject::vfunc_45()
{
    return 32;
}

