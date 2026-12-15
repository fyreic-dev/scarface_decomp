// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AddressSpawnObject.cpp (15 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 15 of 18 functions matched (83.33%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_00 (0x005F1CE0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AddressSpawnObject::vfunc_00 (0x005F1CE0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BD8C[];

class AddressSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* AddressSpawnObject::vfunc_00()
{
    return DAT_0082BD8C;
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_49 (0x005F1D00, 347 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably finds the nearest hit among a list of ids cast from a point, storing that point and distance or defaults if none.
// ============================================================================
// bin: pc
// va: 0x005F1D00
// what: Probably finds the nearest hit among a list of ids cast from a point, storing that point and distance or defaults if none.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_005F1D00.cpp --va 0x005F1D00 --bin pc --match 'sub_005F1D00@Owner'
struct Vec {float x,y,z;__forceinline Vec operator-(const Vec& b)const{Vec r;r.x=x-b.x;r.y=y-b.y;r.z=z-b.z;return r;}__forceinline float sq()const{return (z*z+y*y)+x*x;}};
struct World {void sub_0063CF90(float);void sub_0063CFA0(float);bool sub_0063E880(int,int,const Vec*,Vec*,Vec*,int,int);};
extern "C" World* __cdecl sub_0063CEB0();
extern "C" float DAT_00831664,DAT_00831668,DAT_0083166C;
struct Owner {char pad[0xe0];float height;char pad2[0x110];int ids[4];int count;float offset;Vec result;float distance;bool found;void sub_005F1D00(const Vec*);__forceinline float getHeight()const{return height;}};
void Owner::sub_005F1D00(const Vec* input) {
float best=1e12f;Vec hit,normal,nearest;found=false;
int n=count;if(n>0){int* id=ids;int remaining=n;do {
sub_0063CEB0()->sub_0063CF90(40.0f);
sub_0063CEB0()->sub_0063CFA0(offset+getHeight());
if(sub_0063CEB0()->sub_0063E880(*id,0,input,&hit,&normal,0,1)) {
float dx=hit.x-input->x,dy=hit.y-input->y,dz=hit.z-input->z;float dist=(dz*dz+dy*dy)+dx*dx;
if(dist<best) {best=dist;found=true;nearest.x=hit.x;nearest.y=hit.y;nearest.z=hit.z;}
}
++id;
}while(--remaining);}
if(found){result.x=nearest.x;result.y=nearest.y;result.z=nearest.z;distance=best;}
else {result.x=DAT_00831664;result.y=DAT_00831668;result.z=DAT_0083166C;distance=1e12f;}
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_01 (0x005F1E60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AddressSpawnObject::vfunc_01 (0x005F1E60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F1CF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AddressSpawnObject
{
public:
    virtual void vfunc_00();
    virtual AddressSpawnObject* vfunc_01(int a1);
};

AddressSpawnObject* AddressSpawnObject::vfunc_01(int a1)
{
    sub_005F1CF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_52 (0x005F1E80, 64 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F1E80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F1E80.cpp --va 0x005F1E80 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_52@AddressSpawnObject@@|vfunc_52@AddressSpawnObject@' --size 64

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005F1E80 (PC 0x005F1E80, 64 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0072F994;

class Class_005F1E80 {
  public:
    int sub_005F1E80();
    char m_pad00[0xDC];
    float m_FieldDC; // +0xDC
    char m_padE0[0x14];
    int m_FieldF4; // +0xF4
    char m_padF8[0x120];
    float m_Field218; // +0x218
};

int Class_005F1E80::sub_005F1E80() {
    if (m_FieldDC < DAT_0072F994 || m_Field218 < (m_FieldDC * m_FieldDC) || m_FieldF4 > 0) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_51 (0x005F1EC0, 36 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns whether a stored squared value is less than a second squared value.
// ============================================================================
// bin: pc
// va: 0x005F1EC0
// what: Returns whether a stored squared value is less than a second squared value.
// tool: claude-haiku
class Class_005F1EC0
{
public:
    int sub_005F1EC0();
    char m_pad00[0xE0];
    float m_FieldE0; // +0xE0
    char m_padE4[0x134];
    float m_Field218; // +0x218
};

int Class_005F1EC0::sub_005F1EC0()
{
    return m_Field218 < m_FieldE0 * m_FieldE0;
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_45 (0x005F9D80, 69 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F9D80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F9D80.cpp --va 0x005F9D80 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@AddressSpawnObject@@|vfunc_45@AddressSpawnObject@' --size 69

// unit: same source as xb 0x001E0AD0 (AddressSpawnObject::vfunc_45): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// AddressSpawnObject::vfunc_45 (0x001E0AD0, 72 bytes)

struct Field10C
{
    int sub_006936A0();
};

class AddressSpawnObject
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
    char m_pad04[0x108];
    Field10C* m_Field10C; // +0x10C
    char m_pad110[0xE0];
    bool m_Field1F0; // +0x1F0
    bool m_Field1F1; // +0x1F1
    bool m_Field1F2; // +0x1F2
};

int AddressSpawnObject::vfunc_45()
{
    int result;

    if (m_Field10C) {
        result = m_Field10C->sub_006936A0();
    } else {
        result = 64;
    }
    if (m_Field1F0) {
        result = 4;
    }
    if (m_Field1F1) {
        result = 16;
    }
    if (m_Field1F2) {
        result = 32;
    }
    return result;
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_13 (0x005FA010, 105 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FA010
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FA010.cpp --va 0x005FA010 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_13@AddressSpawnObject@@|vfunc_13@AddressSpawnObject@' --size 105

// unit: same source as xb 0x001E0B80 (AddressSpawnObject::vfunc_13): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// AddressSpawnObject::vfunc_13 (0x001E0B80, 110 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007DB4C0[];
extern "C" char DAT_007DB4E4[];
extern "C" int __cdecl sub_004447B0(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class AddressSpawnObject {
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
    char m_pad04[0x1A];
    unsigned char m_Field1E; // +0x1E
    char m_pad1F[0xB1];
    int m_FieldD0; // +0xD0
    char m_padD4[0x4];
    int m_FieldD8; // +0xD8
};

void AddressSpawnObject::vfunc_13() {
    int value;
    int value2;

    value = m_FieldD0;
    m_Field1E = (unsigned char)(m_Field1E | 2);
    if (m_FieldD0) {
        m_FieldD0 = sub_007027CC(sub_004447B0(value), 0, (int)DAT_007B8C70, (int)DAT_007DB4C0, 0);
    }
    value2 = m_FieldD8;
    if (m_FieldD8) {
        m_FieldD8 = sub_007027CC(sub_004447B0(value2), 0, (int)DAT_007B8C70, (int)DAT_007DB4E4, 0);
    }
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_39 (0x005FA080, 87 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FA080
// verify: --match 'vfunc_39@GenericSpawnObject@'
// what: How far away a spawned object may get before it is culled: the spawn distance plus 20 (10000 when
// what: there is none); with a spawn trigger, 10000 while the main character is inside it, else 0.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
};
}

class GameSimObject;

class CharacterObject
{
public:
    static CharacterObject* GetMainCharacter() { return DAT_00825A78; }
    const math::Vector& GetPosition() const { return m_Position; }
    static CharacterObject* DAT_00825A78;
    char m_Pad00[0x64];
    math::Vector m_Position;    // +0x64
};

// The spawn trigger.
class Class_00604900_Trigger
{
public:
    bool sub_00604900(const math::Vector& point);   // is the point inside
};

class GenericSpawnObject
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
    virtual const float vfunc_39(GameSimObject* object, int type) const;
    char m_Pad04[0xD4];
    Class_00604900_Trigger* m_Trigger;  // +0xD8
    float m_LoadDistance;               // +0xDC
    float m_SpawnDistance;              // +0xE0
};

const float GenericSpawnObject::vfunc_39(GameSimObject* object, int type) const
{
    float cull = (m_SpawnDistance > 0.0f) ? m_SpawnDistance + 20.0f : 10000.0f;
    if (m_Trigger != 0) {
        if (m_Trigger->sub_00604900(CharacterObject::GetMainCharacter()->GetPosition())) {
            cull = 10000.0f;
        } else {
            cull = 0.0f;
        }
    }
    return cull;
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_40 (0x005FA0E0, 168 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FA0E0
// verify: --match 'vfunc_40@GenericSpawnObject@'
// what: A spawned object was culled: tells the nest about characters, and (unless only vehicles count and
// what: it was a character) counts it as gone, starts the respawn timer, and flags the spawner when finished.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

class GameSimObject;

class GameObject
{
public:
    virtual void vfunc_00();
};

class VehicleObject : public GameObject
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
    virtual int vfunc_72(int destructionState);
};

class CharacterObject : public GameObject
{
public:
    bool IsSniping();                       // 0x005729C0
    void sub_00573100(float distance);      // set the cull distance override
    static CharacterObject* GetMainCharacter() { return DAT_00825A78; }
    static CharacterObject* DAT_00825A78;
};

class GameSimObject : public GameObject
{
public:
    void sub_0065AE30(void* spawner);       // set the spawner
};

// A spawn nest.
class Class_GenericSpawnObject_Nest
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
    virtual void vfunc_32(void* spawner, GameObject* object, int type);
    virtual void vfunc_33(void* spawner, GameObject* object, int type);
};

class CVLoadObject;

// The engine's array.
template <class T> class Class_Array
{
public:
    unsigned int Size() const { return m_End - m_Begin; }
    T* m_Begin;
    T* m_End;
    T* m_CapacityEnd;
    int m_Field0C;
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
    virtual const float vfunc_39(GameSimObject* object, int type) const;
    virtual void vfunc_40(GameObject* object, int type);
    virtual void vfunc_41(GameObject* object, int type);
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
    virtual void vfunc_53(GameObject* object, int type);
    virtual void vfunc_54(GameObject* object, int type);
    static unsigned int __cdecl sub_006043C0();     // start a timer
    void FlagForDeletion() { m_FlaggedForDeletion = 1; }
    char m_Pad04[0x73];
    unsigned char m_Bits0 : 4;                      // +0x77
    unsigned char m_FlaggedForDeletion : 1;
};

class GenericSpawnObject : public SpawnObject
{
public:
    void vfunc_40(GameObject* object, int type);
    void vfunc_41(GameObject* object, int type);
    int sub_005F9DD0();                     // total number to spawn
    char m_Pad78[0x34];
    Class_Array<CVLoadObject*> m_VehicleTemplates;  // +0xAC
    char m_PadBC[0x34];
    int m_Spawned;                          // +0xF0
    int m_Alive;                            // +0xF4
    char m_PadF8[8];
    float m_TimeBeforeRespawn;              // +0x100
    unsigned int m_RespawnTimer;            // +0x104
    char m_Pad108[4];
    Class_GenericSpawnObject_Nest* m_Nest;  // +0x10C
    char m_Pad110[0xDC];
    bool m_DeleteWhenFinished;              // +0x1EC
    bool m_DeleteWhenKilled;                // +0x1ED
    bool m_DeleteWhenCulled;                // +0x1EE
};

void GenericSpawnObject::vfunc_40(GameObject* object, int type)
{
    vfunc_53(object, type);
    if (type == 0) {
        if (m_Nest != 0) {
            m_Nest->vfunc_32(this, object, type);
        }
    }
    if (m_VehicleTemplates.Size() > 0) {
        if (type == 0) {
            return;
        }
    }
    m_Alive--;
    if (m_TimeBeforeRespawn > 0.0f) {
        m_RespawnTimer = SpawnObject::sub_006043C0();
    }
    if (type >= 1 && type <= 4) {
        VehicleObject* vehicle = (VehicleObject*)object;
        if (vehicle->vfunc_72(3) < 1) {
            m_Spawned--;
        }
    } else {
        m_Spawned--;
    }
    if (m_DeleteWhenCulled && m_Alive <= 0) {
        FlagForDeletion();
    }
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_41 (0x005FA190, 200 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FA190
// verify: --match 'vfunc_41@GenericSpawnObject@'
// what: A spawned object was killed: tells the nest about characters, counts it as gone, starts the
// what: respawn timer, flags the spawner when done; a killed character's cull distance follows a sniping player.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

class GameSimObject;

class GameObject
{
public:
    virtual void vfunc_00();
};

class VehicleObject : public GameObject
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
    virtual int vfunc_72(int destructionState);
};

class CharacterObject : public GameObject
{
public:
    bool IsSniping();                       // 0x005729C0
    void sub_00573100(float distance);      // set the cull distance override
    static CharacterObject* GetMainCharacter() { return DAT_00825A78; }
    static CharacterObject* DAT_00825A78;
};

class GameSimObject : public GameObject
{
public:
    void sub_0065AE30(void* spawner);       // set the spawner
};

// A spawn nest.
class Class_GenericSpawnObject_Nest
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
    virtual void vfunc_32(void* spawner, GameObject* object, int type);
    virtual void vfunc_33(void* spawner, GameObject* object, int type);
};

class CVLoadObject;

// The engine's array.
template <class T> class Class_Array
{
public:
    unsigned int Size() const { return m_End - m_Begin; }
    T* m_Begin;
    T* m_End;
    T* m_CapacityEnd;
    int m_Field0C;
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
    virtual const float vfunc_39(GameSimObject* object, int type) const;
    virtual void vfunc_40(GameObject* object, int type);
    virtual void vfunc_41(GameObject* object, int type);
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
    virtual void vfunc_53(GameObject* object, int type);
    virtual void vfunc_54(GameObject* object, int type);
    static unsigned int __cdecl sub_006043C0();     // start a timer
    void FlagForDeletion() { m_FlaggedForDeletion = 1; }
    char m_Pad04[0x73];
    unsigned char m_Bits0 : 4;                      // +0x77
    unsigned char m_FlaggedForDeletion : 1;
};

class GenericSpawnObject : public SpawnObject
{
public:
    void vfunc_40(GameObject* object, int type);
    void vfunc_41(GameObject* object, int type);
    int sub_005F9DD0();                     // total number to spawn
    char m_Pad78[0x34];
    Class_Array<CVLoadObject*> m_VehicleTemplates;  // +0xAC
    char m_PadBC[0x34];
    int m_Spawned;                          // +0xF0
    int m_Alive;                            // +0xF4
    char m_PadF8[8];
    float m_TimeBeforeRespawn;              // +0x100
    unsigned int m_RespawnTimer;            // +0x104
    char m_Pad108[4];
    Class_GenericSpawnObject_Nest* m_Nest;  // +0x10C
    char m_Pad110[0xDC];
    bool m_DeleteWhenFinished;              // +0x1EC
    bool m_DeleteWhenKilled;                // +0x1ED
    bool m_DeleteWhenCulled;                // +0x1EE
};

void GenericSpawnObject::vfunc_41(GameObject* object, int type)
{
    vfunc_54(object, type);
    if (type == 0) {
        if (m_Nest != 0) {
            m_Nest->vfunc_33(this, object, type);
        }
    }
    if (m_VehicleTemplates.Size() > 0) {
        if (type == 0) {
            return;
        }
    }
    m_Alive--;
    if (m_TimeBeforeRespawn > 0.0f) {
        m_RespawnTimer = SpawnObject::sub_006043C0();
    }
    if (m_DeleteWhenKilled && m_Alive <= 0 && m_Spawned >= sub_005F9DD0()) {
        FlagForDeletion();
    }
    if (type == 0 && CharacterObject::GetMainCharacter()->IsSniping()) {
        CharacterObject* character = (CharacterObject*)object;
        character->sub_00573100(vfunc_39((GameSimObject*)character, 0));
    }
    ((GameSimObject*)object)->sub_0065AE30(0);
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_04 (0x005FACA0, 157 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FACA0
// verify: --match '?sub_006043A0@GenericSpawnObject@@'
// what: GenericSpawnObject's apply changes: each passenger's template is looked up by name and added to the
// what: character templates when it is not there yet, and counted as a passenger; then the base's apply changes.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
};
}

inline void* operator new(unsigned int, void* p) { return p; }

void __cdecl sub_006DC430(int allocator, void* pointer);     // free from a numbered allocator

// The engine's array (16 bytes).
template <class T> class Class_Array
{
public:
    Class_Array() : m_Begin(0), m_End(0), m_CapacityEnd(0) {}
    unsigned int Size() const { return m_End - m_Begin; }
    T& operator[](int i) { return m_Begin[i]; }
    void PushBack(const T& x)
    {
        if (m_End < m_CapacityEnd) {
            new (m_End++) T(x);
        }
    }
    ~Class_Array()
    {
        m_End = m_Begin;
        if (m_Begin) {
            sub_006DC430(9, m_Begin);
        }
    }
    T* m_Begin;
    T* m_End;
    T* m_CapacityEnd;
    int m_Field0C;
};

// A bit-field object; its words start at +4.
struct Class_SpawnBits
{
    int m_Count;
    unsigned int m_Words[1];
};

// One passenger's data (0x1C bytes); its default constructor is out of line.
struct Class_00604320
{
    Class_00604320();
    char m_Pad00[0xC];
    const char* m_TemplateName;     // +0x0C
    char m_Pad10[0xC];
};

class CVLoadObject;

class SpawnTemplateManager
{
public:
    static SpawnTemplateManager* GetInstance() { return DAT_0082C020; }
    CVLoadObject* sub_006027F0(const char* name, int type);      // find a template by name and type
    static SpawnTemplateManager* DAT_0082C020;
};
class CVWeaponTemplate;

// SpawnObject, named for its constructor and destructor.
class Class_00604520_and_00604340
{
public:
    Class_00604520_and_00604340(const char* name, int allocator);
    virtual ~Class_00604520_and_00604340();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void sub_006043A0(bool onInit);      // apply changes
    char m_Pad04[0x74];
};

extern "C" const math::Vector DAT_00831664;     // the zero vector

class GenericSpawnObject : public Class_00604520_and_00604340
{
public:
    GenericSpawnObject(const char* name, int allocator);
    virtual ~GenericSpawnObject();
    virtual void sub_006043A0(bool onInit);
    bool sub_005FB120(const math::Vector& centre, bool acquired, bool forceDump);    // acquire resources
    void ReleaseResources() { m_ResourcesAcquired = sub_005FB120(DAT_00831664, m_ResourcesAcquired, true); }
    int m_LoadPolicy;                               // +0x78
    int m_SpawnPolicy;                              // +0x7C
    int m_MaxCharacterTemplates;                    // +0x80
    int m_MaxVehicleTemplates;                      // +0x84
    Class_Array<math::Vector> m_Locators;           // +0x88
    Class_Array<CVLoadObject*> m_CharacterTemplates;    // +0x98
    Class_SpawnBits* m_CharacterAcquired;           // +0xA8
    Class_Array<CVLoadObject*> m_VehicleTemplates;  // +0xAC
    Class_SpawnBits* m_VehicleAcquired;             // +0xBC
    Class_Array<CVWeaponTemplate*> m_WeaponTemplates;   // +0xC0
    void* m_TemplateGroup;                          // +0xD0
    int m_TemplateGroupUsage;                       // +0xD4
    void* m_Trigger;                                // +0xD8
    float m_LoadDistance;                           // +0xDC
    float m_SpawnDistance;                          // +0xE0
    float m_MinSpawnDistance;                       // +0xE4
    bool m_ResourcesAcquired;                       // +0xE8
    int m_Total;                                    // +0xEC
    int m_Spawned;                                  // +0xF0
    int m_Alive;                                    // +0xF4
    int m_CoExisting;                               // +0xF8
    int m_BeforeRespawn;                            // +0xFC
    float m_TimeBeforeRespawn;                      // +0x100
    unsigned int m_RespawnTimer;                    // +0x104
    bool m_DoneRespawning;                          // +0x108
    void* m_Nest;                                   // +0x10C
    unsigned char m_TimeOfDay[4][3];                // +0x110
    int m_TimeOfDayCount;                           // +0x11C
    float m_TimeOfDayMultiplier;                    // +0x120
    int m_LastLocator;                              // +0x124
    const char* m_SpawnName;                        // +0x128
    const char* m_ClassName;                        // +0x12C
    const char* m_ScriptClass;                      // +0x130
    const char* m_Team;                             // +0x134
    unsigned char m_IdleBehaviour;                  // +0x138
    unsigned char m_CombatBehaviour;                // +0x139
    bool m_AllowOnCamera;                           // +0x13A
    bool m_UniqueSuffix;                            // +0x13B
    int m_PaletteIndex;                             // +0x13C
    int m_PassengerCount;                           // +0x140
    Class_00604320 m_Passengers[6];                 // +0x144
    bool m_DeleteWhenFinished;                      // +0x1EC
    bool m_DeleteWhenKilled;                        // +0x1ED
    bool m_DeleteWhenCulled;                        // +0x1EE
    bool m_OverWater;                               // +0x1EF
    bool m_AmbientPriority;                         // +0x1F0
    bool m_GangPriority;                            // +0x1F1
    bool m_CopPriority;                             // +0x1F2
    bool m_SpawnInPairs;                            // +0x1F3
};


void GenericSpawnObject::sub_006043A0(bool onInit)
{
    for (int i = 0; i < 6; i++) {
        if (m_Passengers[i].m_TemplateName != 0) {
            CVLoadObject* loadObject = SpawnTemplateManager::GetInstance()->sub_006027F0(m_Passengers[i].m_TemplateName, 0);
            bool found = false;
            int count = m_CharacterTemplates.Size();
            for (int i = 0; i < count; i++) {
                if (m_CharacterTemplates[i] == loadObject) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                m_CharacterTemplates.PushBack(loadObject);
            }
            m_PassengerCount++;
        }
    }
    Class_00604520_and_00604340::sub_006043A0(onInit);
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_55 (0x005FAD40, 977 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Selects an available entry, builds its configuration and optional companions, submits it, and updates creation counters on success.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005FAD40.cpp --va 0x005FAD40 --bin pc --match sub_005FAD40@Self
// bin: pc
// what: Selects an available entry, builds its configuration and optional companions, submits it, and updates creation counters on success.
// va: 0x005FAD40
// tool: gpt-6.1-sol
// how: read

struct Class_00604320 {const char* name;int b,c,d,e,f;unsigned char g,h,i,j;Class_00604320();};
typedef Class_00604320 Conf;
struct Entry {int a,d;char pad[0x17];unsigned char flags;};
struct Name {int sub_00673C00();};
struct Self;
struct Manager {void* sub_004EDDF0(int,Self*,Conf*,int,int,int,int,Conf**,int,Conf**,int,int,int,int,int);void* sub_004ED390(Self*,Conf*,int,int,bool,int,int,int);};
extern "C" Manager* DAT_00822AF8;
extern "C" int DAT_007DB4B0;
extern "C" unsigned DAT_007DB4AC;
extern "C" char DAT_0073BDC4[];
extern "C" int sub_00401330(int,int);
extern "C" void sub_006DE930(char*,int,const char*,...);
struct Self {
virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void f10();virtual void f11();virtual void f12();virtual void f13();virtual void f14();virtual void f15();virtual void f16();virtual void f17();virtual void f18();virtual void f19();virtual void f20();virtual void f21();virtual void f22();virtual void f23();virtual void f24();virtual void f25();virtual void f26();virtual void f27();virtual void f28();virtual void f29();virtual void f30();virtual void f31();virtual void f32();virtual void f33();virtual void f34();virtual void f35();virtual void f36();virtual void f37();virtual void f38();virtual void f39();virtual void f40();virtual void f41();virtual void f42();virtual void f43();virtual void f44();virtual void f45();virtual void f46();virtual void f47();virtual void f48();virtual void f49();virtual void f50();virtual void f51();virtual void f52();virtual void f53();virtual void f54();virtual void f55();virtual void f56(void*);
char pad4[0x94];Entry** nbegin;Entry** nend;Entry** ncap;int na4,na8;Entry** begin;Entry** end;Entry** cap;int nb8,nbc;
Name** names;Name** namesEnd;Name** namesCap;
char padcc[0x24];int countF0,countF4;char padf8[0x10];unsigned char flag108;
char pad109[0x1f];const char* text;int v12c,v130,v134;unsigned char b138,b139,b13a,b13b;int v13c,v140;Conf configs[6];char pad1ec[3];unsigned char flag1ef;
int sub_005FA9B0(bool);int sub_005FA8A0(bool);int sub_005F9E80();
void sub_005FAD40(int,int,int,int,int,int);
};
void Self::sub_005FAD40(int a1,int a2,int a3,int a4,int a5,int a6){
if((unsigned)(end-begin)>0){
int selected=sub_005FA9B0(true);if(selected<0)return;
Conf conf;conf.name=text;conf.d=begin[selected]->d;conf.b=v130;conf.c=v12c;conf.f=v134;
Conf local[6];
for(int i=0;i<6;++i){local[i]=configs[i];if(!local[i].d&&(local[i].name||local[i].c||local[i].b)){int id=sub_005FA8A0(false);if(id>=0)local[i].d=nbegin[id]->d;}}
Conf* first[4]={local[0].d?local:0,local[1].d?local+1:0,local[2].d?local+2:0,local[3].d?local+3:0};
Conf* second[2]={local[4].d?local+4:0,local[5].d?local+5:0};
void* r=DAT_00822AF8->sub_004EDDF0(begin[selected]->flags>>4,this,&conf,a1,a2,a4,a3,first,4,second,2,v13c,a5,a6,0);
if(!r)return;
++countF0;++countF4;if(countF4>=sub_005F9E80())flag108=1;f56(r);
return;
}
if((unsigned)(nend-nbegin)>0){
int selected=sub_005FA8A0(true);if(selected<0)return;
int name=-1;int n=namesEnd-names;if(n>0)name=sub_00401330(0,n-1);
Conf conf;conf.name=text;conf.d=nbegin[selected]->d;conf.b=v130;conf.c=v12c;conf.g=b138;conf.h=b139;
if(name>=0){Name* obj=names[name];conf.e=obj?obj->sub_00673C00():DAT_007DB4B0;}
conf.f=v134;
char buffer[128];if(b13b){sub_006DE930(buffer,128,DAT_0073BDC4,conf.name,DAT_007DB4AC);conf.name=buffer;}
void* r=DAT_00822AF8->sub_004ED390(this,&conf,a1,a2,!flag1ef,0,a5,a6);
if(!r)return;
++countF0;++countF4;if(countF4>=sub_005F9E80())flag108=1;
if(b13b){if(++DAT_007DB4AC>150)DAT_007DB4AC=1;}
f56(r);
}
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_37 (0x005FB6E0, 30 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably refreshes a stored byte setting by passing it through a helper together with a fixed global value.
// ============================================================================
// bin: pc
// va: 0x005FB6E0
// what: Probably refreshes a stored byte setting by passing it through a helper together with a fixed global value.
// tool: claude-haiku
extern "C" char DAT_00831664[];
extern "C" unsigned char __stdcall sub_005FB120(char* a, unsigned char b, int c);

struct Self {
    char p00[0xe8];
    unsigned char mE8;
};

extern "C" void __fastcall sub_005FB6E0(Self* self, int unused)
{
    self->mE8 = sub_005FB120(DAT_00831664, self->mE8, 1);
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_44 (0x00604480, 29 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00604480
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00604480.cpp --va 0x00604480 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@AddressSpawnObject@@|vfunc_44@AddressSpawnObject@' --size 29

// Same machine code as AddressSpawnObject::vfunc_44 (0x001EA110), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// AddressSpawnObject::vfunc_44 (0x00604480, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_0063ED80(void);

class AddressSpawnObject {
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
    virtual int vfunc_44();
    char m_pad04[0x73];
    bool m_Field77; // +0x77
};

int AddressSpawnObject::vfunc_44() {
    bool value;

    value = m_Field77;
    if (m_Field77 & 1) {
        if (value & 2) {
            if (sub_0063ED80() <= 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] AddressSpawnObject::vfunc_47 (0x0068A530, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AddressSpawnObject::vfunc_47 (0x000272F0), which was matched first;
// its addresses and names were swapped for this function's.
// AddressSpawnObject::vfunc_47 (0x0068A530, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: eax is not known here (left as 0).

class AddressSpawnObject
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
    virtual int vfunc_47();
};

int AddressSpawnObject::vfunc_47()
{
    return 0 | -1;
}

