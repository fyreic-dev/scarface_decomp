// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CharacterInVehicleSpawnObject.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 8 functions matched (62.50%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CharacterInVehicleSpawnObject::vfunc_37 (0x005F2E10, 69 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F2E10
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F2E10.cpp --va 0x005F2E10 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@CharacterInVehicleSpawnObject@@|vfunc_37@CharacterInVehicleSpawnObject@' --size 69

// unit: same source as xb 0x001D98E0 (CharacterInVehicleSpawnObject::vfunc_37): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CharacterInVehicleSpawnObject::vfunc_37 (0x001D98E0, 69 bytes)

struct Field94
{
    void sub_005F76A0(int);
};

struct Object
{
    int sub_005F76A0(int);
};

class CharacterInVehicleSpawnObject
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
    char m_pad04[0x90];
    Field94* m_Field94; // +0x94
    char m_pad98[0x4];
    bool m_Field9C; // +0x9C
    char m_pad9D[0x107];
    int m_Field1A4; // +0x1A4
};

void CharacterInVehicleSpawnObject::vfunc_37()
{
    if (m_Field9C) {
        m_Field94->sub_005F76A0(64);
    }

    int i;
    int* ptr;
    for (i = 0, ptr = &m_Field1A4; i < 4; i++, ptr++) {
        if (*((bool*)this + i + 0x1C4)) {
            Object* obj = (Object*)*ptr;
            obj->sub_005F76A0(64);
        }
    }
}

// ============================================================================
// [VERIFIED] CharacterInVehicleSpawnObject::vfunc_39 (0x005F2ED0, 43 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: The value at +0x23C plus 1, or 10000 when it is negative.
// ============================================================================
// bin: pc
// va: 0x005F2ED0
// what: The value at +0x23C plus 1, or 10000 when it is negative.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

class CharacterInVehicleSpawnObject { public: virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15(); virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23(); virtual void vfunc_24(); virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27(); virtual void vfunc_28(); virtual void vfunc_29(); virtual void vfunc_30(); virtual void vfunc_31(); virtual void vfunc_32(); virtual void vfunc_33(); virtual void vfunc_34(); virtual void vfunc_35(); virtual void vfunc_36(); virtual void vfunc_37(); virtual void vfunc_38();  virtual float vfunc_39(int a, int b); char pad[0x238]; float m_23C; };
float CharacterInVehicleSpawnObject::vfunc_39(int a, int b) { if (m_23C >= 0.0f) return m_23C + 1.0f; return 10000.0f; }

// ============================================================================
// [VERIFIED] CharacterInVehicleSpawnObject::vfunc_00 (0x005F3050, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterInVehicleSpawnObject::vfunc_00 (0x005F3050, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BDB8[];

class CharacterInVehicleSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* CharacterInVehicleSpawnObject::vfunc_00()
{
    return DAT_0082BDB8;
}

// ============================================================================
// [VERIFIED] CharacterInVehicleSpawnObject::vfunc_04 (0x005F30B0, 207 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves a primary resource and up to four child resources, caches two vectors for them, and invokes a follow-up initializer.
// ============================================================================
// bin: pc
// va: 0x005F30B0
// what: Resolves a primary resource and up to four child resources, caches two vectors for them, and invokes a follow-up initializer.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F30B0.cpp --va 0x005F30B0 --bin pc --match sub_005F30B0

extern "C" int DAT_0082c020;

struct Unk_005F30B0_e {
    void* unk00;              /* off 0x0 */
    char pad_04[0x18];        /* off 0x4 */
};

struct A {
    int _[33];
    void* sub_006027F0(void* a1, int a2);
};


struct Class_005F30B0 {
    char pad_00[0x54];        /* off 0x0 */
    int field_54[3];          /* off 0x54 */
    char pad_60[4];           /* off 0x60 */
    int field_64[3];          /* off 0x64 */
    char pad_70[0x14];        /* off 0x70 */
    void* field_84;           /* off 0x84 */
    char pad_88[0xc];         /* off 0x88 */
    int field_94;             /* off 0x94 */
    char pad_98[0x11c-0x98];  /* off 0x98 */
    int field_11c[3];         /* off 0x11c */
    int field_128[3];         /* off 0x128 */
    char pad_134[0xc];        /* off 0x134 */
    char field_140[0x64];     /* off 0x140 */
    char field_1a4[4*4];      /* off 0x1a4 */
    char pad_1b4[0x30];       /* off 0x1b4 */
    char field_1e4[4*0xc];    /* off 0x1e4 */
    void sub_006043A0(void*arg);
    void sub_005F30B0(void*arg);
};


void Class_005F30B0::sub_005F30B0(void*arg) {
    Class_005F30B0*s=this;
    s->field_94 = (int)((A*)DAT_0082c020)->sub_006027F0(s->field_84, 1);
    int* t = s->field_64;
    int* u = s->field_54;
    s->field_11c[0] = t[0];
    s->field_11c[1] = t[1];
    s->field_11c[2] = t[2];
    s->field_128[0] = u[0];
    s->field_128[1] = u[1];
    s->field_128[2] = u[2];
    int* ebx = (int*)s->field_1a4;
    Unk_005F30B0_e* ebp = (Unk_005F30B0_e*)s->field_140;
    char* edi = s->field_1e4;
    for (int i = 4; i != 0; --i) {
        if (ebp->unk00 != 0) {
            *ebx = (int)((A*)DAT_0082c020)->sub_006027F0(ebp->unk00, 0);
            *(int*)(edi-8) = t[0];
            *(int*)(edi-4) = t[1];
            *(int*)(edi)   = t[2];
            *(int*)(edi+0x28) = u[0];
            *(int*)(edi+0x2c) = u[1];
            *(int*)(edi+0x30) = u[2];
        }
        ebx++;
        ebp++;
        edi += 0xc;
    }
    s->sub_006043A0(arg);
}

// ============================================================================
// [VERIFIED] CharacterInVehicleSpawnObject::vfunc_01 (0x005F3460, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterInVehicleSpawnObject::vfunc_01 (0x005F3460, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F3060(void);
extern "C" void __cdecl sub_0043CE70(int);

class CharacterInVehicleSpawnObject
{
public:
    virtual void vfunc_00();
    virtual CharacterInVehicleSpawnObject* vfunc_01(int a1);
};

CharacterInVehicleSpawnObject* CharacterInVehicleSpawnObject::vfunc_01(int a1)
{
    sub_005F3060();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

