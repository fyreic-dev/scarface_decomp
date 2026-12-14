// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/MapHUD2.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 8 functions matched (75.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MapHUD2::vfunc_37 (0x005A8C70, 87 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A8C70
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A8C70.cpp --va 0x005A8C70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@MapHUD2@@|vfunc_37@MapHUD2@' --size 87

// Same machine code as MapHUD2::vfunc_37 (0x001A5B20), which was matched first;
// its addresses and names were swapped for this function's.
// MapHUD2::vfunc_37 (0x005A8C70, 87 bytes)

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
    virtual void vfunc_17(int);
};

struct Unk_005A8C70 {
    char pad_00[0x68]; /* off 0x00 */
    Object *field_68;  /* off 0x68 */
    Object *field_6C;  /* off 0x6C */
    Object *field_70;  /* off 0x70 */
    Object *field_74;  /* off 0x74 */
};

extern "C" bool __stdcall sub_005A4580(int, int);
extern "C" void __cdecl sub_005ADA90(int);

class MapHUD2 {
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
    virtual bool vfunc_37(int a1, int a2);
};

bool MapHUD2::vfunc_37(int arg0, int arg1) {
    Unk_005A8C70 *self = (Unk_005A8C70 *)this;
    Object *obj;

    if (sub_005A4580(arg0, 0)) {
        return true;
    }
    self->field_70->vfunc_17(arg0);
    self->field_68->vfunc_17(arg0);
    self->field_6C->vfunc_17(arg0);
    obj = self->field_74;
    obj->vfunc_17(0);
    if ((unsigned char)arg0) {
        sub_005ADA90(1);
    }
    return false;
}

// ============================================================================
// [VERIFIED] MapHUD2::vfunc_30 (0x005A9080, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// MapHUD2::vfunc_30 (0x005A9080, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A3A80(void);

class MapHUD2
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
};

void MapHUD2::vfunc_30()
{
    sub_005A3A80();
}

// ============================================================================
// [VERIFIED] MapHUD2::vfunc_31 (0x005A9090, 50 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Makes the map restore data, then runs the base slot 31.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A9090.cpp --va 0x005A9090 --bin pc --match '?vfunc_31@MapHUD2@@'
// bin: pc
// va: 0x005A9090
// what: Makes the map restore data, then runs the base slot 31.
// how: clean room, written from docs/cleanroom/SPEC-050-hud-menu-items-meters-and-small-hud-members.md
// tool: claude-opus-5-5

typedef unsigned int size_t;
void* __cdecl AllocateInHeap(size_t size, int heap);
inline void* operator new(size_t size, int heap) { return AllocateInHeap(size, heap); }


class HUDMap2RestoreData
{
public:
    HUDMap2RestoreData();
    char m_pad[8];
};

class HUDElement2
{
public:
    void sub_005A40D0();                // the base slot 31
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
};

class MapHUD2 : public HUDElement2
{
public:
    virtual void vfunc_31();
    char m_pad04[0x4C - 0x04];
    HUDMap2RestoreData* m_RestoreData;  // +0x4C
};

void MapHUD2::vfunc_31()
{
    m_RestoreData = new (7) HUDMap2RestoreData;
    HUDElement2::sub_005A40D0();
}

// ============================================================================
// [VERIFIED] MapHUD2::vfunc_00 (0x005A9A40, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// MapHUD2::vfunc_00 (0x005A9A40, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829AB0[];

class MapHUD2
{
public:
    virtual void* vfunc_00();
};

void* MapHUD2::vfunc_00()
{
    return DAT_00829AB0;
}

// ============================================================================
// [VERIFIED] MapHUD2::vfunc_01 (0x005AB7E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MapHUD2::vfunc_01 (0x005AB7E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A9A50(void);
extern "C" void __cdecl sub_0043CE70(int);

class MapHUD2
{
public:
    virtual void vfunc_00();
    virtual MapHUD2* vfunc_01(int a1);
};

MapHUD2* MapHUD2::vfunc_01(int a1)
{
    sub_005A9A50();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MapHUD2::vfunc_04 (0x005D9D90, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ScriptDeclaration::vfunc_04 (0x0002AA90), which was matched first;
// its addresses and names were swapped for this function's.
// MapHUD2::vfunc_04 (0x005D9D90, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_005A38A0(int);

class MapHUD2
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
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
};

void MapHUD2::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    vfunc_29();
}

