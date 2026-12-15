// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/MissionCompleteHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_00 (0x005C9090, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// MissionCompleteHUD::vfunc_00 (0x005C9090, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008293A4[];

class MissionCompleteHUD
{
public:
    virtual void* vfunc_00();
};

void* MissionCompleteHUD::vfunc_00()
{
    return DAT_008293A4;
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_41 (0x005C90A0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GlanceAtOvertakingPed::vfunc_08 (0x000EFD20), which was matched first;
// its addresses and names were swapped for this function's.
// MissionCompleteHUD::vfunc_41 (0x005C90A0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0072F9B4;

class MissionCompleteHUD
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
    virtual float vfunc_41();
};

float MissionCompleteHUD::vfunc_41()
{
    return DAT_0072F9B4;
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_45 (0x005C90D0, 281 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C90D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C90D0.cpp --va 0x005C90D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@MissionCompleteHUD@@|vfunc_45@MissionCompleteHUD@' --size 281

struct Object {
    virtual void vfunc_00(int);
    int unk04; /* off 0x4 */
    void sub_004366C0(int, int);
    void sub_004F0D90(int);
    void sub_004F1C40(int);
    void sub_0055C110();
    void sub_0055F490(int, int, int);
};

extern "C" char DAT_007396A8[];
extern "C" char DAT_0074D9D4[];
extern "C" char DAT_00754690[];
extern "C" int DAT_0080AC04;
extern "C" int DAT_00822C18;
extern "C" int DAT_008251A8;
extern "C" int DAT_008251AC;
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_0049B6A0(int, int, int, int);
extern "C" int __cdecl sub_0049BE20(int);
extern "C" int __cdecl sub_004F1010(void);
extern "C" bool __stdcall sub_005A44F0(int);

class Class_005C90D0 {
  public:
    bool sub_005C90D0(int a1);
    char m_pad00[0x64]; // +0x0
    int m_Field64[6];   // +0x64
    char m_pad7C[0x1C]; // +0x7C
    int m_Field98[6];   // +0x98
    char m_padB0[0x34]; // +0xB0
    int m_FieldE4;      // +0xE4
};

bool Class_005C90D0::sub_005C90D0(int a1) {
    Object *ptr;
    Object *ptr2;
    int index;

    if (sub_005A44F0(a1)) {
        return true;
    }
    if (DAT_008251AC) {
        ((Object *)DAT_008251A8)->sub_0055F490(0, 0, 0);
    }
    ((Object *)DAT_0080AC04)->sub_004366C0(0, (int)DAT_00754690);
    index = 0;
    do {
        ptr = (Object *)m_Field98[index];
        if (ptr) {
            ptr2 = (Object *)ptr->unk04;
            if (ptr2) {
                ptr2->sub_0055C110();
                sub_0043CE70((int)ptr2);
            }
            ptr = (Object *)m_Field98[index];
            if (ptr) {
                ptr->vfunc_00(1);
            }
            m_Field98[index] = 0;
        }
        index += 1;
    } while (index < 6);
    index = 0;
    do {
        ptr = (Object *)m_Field64[index];
        if (ptr) {
            ptr->vfunc_00(1);
        }
        m_Field64[index] = 0;
        index += 1;
    } while (index < 6);
    ptr = (Object *)m_FieldE4;
    if (ptr) {
        ptr->vfunc_00(1);
        m_FieldE4 = 0;
    }
    ((Object *)DAT_00822C18)->sub_004F1C40(0);
    sub_0049B6A0(sub_0049BE20((int)DAT_0074D9D4), 500, 0, 0);
    sub_004922D0((int)DAT_007396A8, 0, 0, 0, -1);
    ((Object *)sub_004F1010())->sub_004F0D90(1);
    return false;
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_29 (0x005C9560, 158 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Fills an eight-entry table and a six-slot array from named lookups, notifying each non-null object in the array.
// ============================================================================
// bin: pc
// va: 0x005C9560
// what: Fills an eight-entry table and a six-slot array from named lookups, notifying each non-null object in the array.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_00754764[];
extern "C" char DAT_00754758[];
extern "C" char DAT_00754748[];
extern "C" char DAT_00754738[];
extern "C" char DAT_0074FD60[];
extern "C" int __cdecl sub_004C0D70(char*, int);
extern "C" int __cdecl sub_00438F20(int);

class VObj_005C9560 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(int, int, int);
};

class Class_005C9560 {
public:
    void sub_005C9560();
    void sub_005A3870();
    char m_pad00[0x7c];
    int m_Field7C[6];
    int m_Field94;
    char m_pad98[0x28];
    int m_FieldC0[8];
    int m_FieldE0;
};

void Class_005C9560::sub_005C9560() {
    sub_005A3870();
    int i = 0;
    int* p = m_FieldC0;
    do {
        int r = sub_004C0D70(DAT_00754764, i + 1);
        *p = sub_00438F20(r);
        p++;
        i++;
    } while (i < 8);
    m_FieldE0 = sub_00438F20((int)DAT_00754758);
    m_Field94 = sub_00438F20((int)DAT_00754748);
    i = 0;
    p = m_Field7C;
    do {
        int r = sub_004C0D70(DAT_00754738, i + 1);
        int q = sub_00438F20(r);
        *p = q;
        if (q) {
            ((VObj_005C9560*)q)->v39((int)DAT_0074FD60, 0, 1);
        }
        p++;
        i++;
    } while (i < 6);
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_44 (0x005C9600, 1428 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: MissionCompleteHUD's ActivateElement: sets the turf title, makes the reputation bar, the six tally numbers
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C9600.cpp --va 0x005C9600 --bin pc --match '?vfunc_44@MissionCompleteHUD@'
// bin: pc
// va: 0x005C9600
// what: MissionCompleteHUD's ActivateElement: sets the turf title, makes the reputation bar, the six tally numbers
// what: and the fade animations of each stage, then starts the mission-finish music and action map.
// tool: Claude Opus 5.5 (matching swarm)
// Written from SPEC-112 sections 0 and 5.2 (docs/cleanroom) and the game's own code.

extern "C" __declspec(dllimport) int __cdecl atoi(const char* text);
extern "C" void* __cdecl AllocateInHeap(unsigned int size, int heap);
inline void* operator new(unsigned int size, int heap) { return AllocateInHeap(size, heap); }

int __cdecl sub_0043CC30(const char* name);                 // the allocator of a named heap
const char* __cdecl sub_004922D0(const char* text, int a2 = 0, int a3 = 0, int a4 = 0, int a5 = -1);   // console evaluate
const char* __cdecl sub_004C0D70(const char* format, ...);  // print into a shared buffer
bool __cdecl IsNonEmptyNonExcludedName(const char* text);
int __cdecl sub_0049BE20(const char* name);                 // find a mix
void __cdecl sub_0049BF00(int mix, int a2, int a3, int a4, int a5);    // fade a mix in

class FrontEndObject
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
    virtual void SetVisible(bool visible);                     // +0x44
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
    virtual void SetText(const char* text, int a2 = 0, bool a3 = false);   // +0x9C
};

FrontEndObject* __cdecl FindObjectByName(const char* name);

class Class_00430580
{
public:
    int sub_00430580(int key, int index);                   // read an int
};
Class_00430580* __cdecl sub_00430570();                      // the data broker

class Class_004F0D90
{
public:
    void sub_004F0D90(bool a1);
};
Class_004F0D90* __cdecl sub_004F1010();

// The numeric text field, named for its constructor.
class Class_005A6CE0
{
public:
    Class_005A6CE0();
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void SetValueNow(int value);                       // +0x10
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void Init(const char* name, const char* prefix, const char* suffix);   // +0x1C
    char m_Pad04[0x5C];
};

// The bar meter, named for its constructor.
class Class_005A24A0
{
public:
    Class_005A24A0();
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
    virtual void Init(const char* top, const char* back);       // +0x30
    char m_Pad04[0x28];
};

// An object group, named for its constructor from (count, allocator).
class Class_005DBED0
{
public:
    Class_005DBED0(int count, int allocator);
    void sub_005DBE20(FrontEndObject* object, int kind);    // add an object
    void sub_005DADB0(FrontEndObject* layer, int kind);     // add a layer
    char m_Pad00[0x18];
};

// The empty object group, named for its constructor.
class Class_004ACC00 : public Class_005DBED0
{
public:
    Class_004ACC00();
};

// A fade animation, named for its constructor.
class Class_005DB270
{
public:
    Class_005DB270();
    void sub_004C0380(Class_005DBED0* group);               // give it its object group
    void sub_005DB310(float alpha);                         // force the starting alpha
    void sub_005DB220(float from, float to, float duration, int a4 = 0);   // set the properties
    char m_Pad00[0x24];
};

class HUDElement2
{
public:
    bool ActivateElement(bool activate);
    char m_Pad00[0x64];
};

class MissionCompleteHUD : public HUDElement2
{
public:
    void sub_005C93C0();                // set the reputation letters
    void sub_005C9300(bool a1);
    bool vfunc_44(bool activate);

    Class_005A6CE0* m_Fields[6];        // +0x64
    FrontEndObject* m_TallyTexts[6];    // +0x7C
    FrontEndObject* m_MissionValue;     // +0x94
    Class_005DB270* m_StageFades[8];    // +0x98
    Class_005DB270* m_BarFade;          // +0xB8
    Class_005DB270* m_TallyFade;        // +0xBC
    FrontEndObject* m_Letters[8];       // +0xC0
    FrontEndObject* m_MissionIcon;      // +0xE0
    Class_005A24A0* m_Bar;              // +0xE4
};

bool MissionCompleteHUD::vfunc_44(bool activate)
{
    if (HUDElement2::ActivateElement(activate))
        return true;
    Class_00430580* broker = sub_00430570();
    FrontEndObject* ok = FindObjectByName("mcOK");
    if (ok)
        ok->SetVisible(false);
    sub_005C93C0();
    bool mansion = IsNonEmptyNonExcludedName(sub_004922D0("IsInMansionMission();"));
    FrontEndObject* title = FindObjectByName("mcText3");
    if (title) {
        int turf = atoi(sub_004922D0("TOM_GetActiveTurf();"));
        const char* turfs[4];
        turfs[0] = "[TURFTITLE_LittleHavana]";
        turfs[1] = "[TURFTITLE_Downtown]";
        turfs[2] = "[TURFTITLE_SouthBeach]";
        turfs[3] = "[TURFTITLE_NorthBeach]";
        if (mansion)
            title->SetText("[TURF]");
        else
            title->SetText(sub_004C0D70("%s [TURF]", turfs[turf]));
    }
    int allocator = sub_0043CC30("Front-end Exotics");
    m_Bar = new (allocator) Class_005A24A0();
    m_Bar->Init("mcMeterTop", "mcMeterBack");
    sub_005C9300(true);
    for (int i = 0; i < 6; i++)
        m_Fields[i] = new (allocator) Class_005A6CE0();
    if (m_MissionValue)
        m_MissionValue->SetVisible(false);
    if (m_MissionIcon)
        m_MissionIcon->SetVisible(false);
    FrontEndObject* bonus = FindObjectByName("mcBonus");
    if (bonus)
        bonus->SetVisible(false);
    if (m_Fields[0]) {
        int value = broker->sub_00430580(4, 0);
        m_Fields[0]->Init("mcValueText1", "", "");
        m_Fields[0]->SetValueNow(value);
    }
    if (m_Fields[1]) {
        int value = broker->sub_00430580(5, 0);
        broker->sub_00430580(0x30, 0);
        m_Fields[1]->Init("mcValueText2", "", "/105");
        m_Fields[1]->SetValueNow(value);
    }
    if (m_Fields[2]) {
        int value = broker->sub_00430580(6, 0);
        m_Fields[2]->Init("mcValueText3", "", "");
        m_Fields[2]->SetValueNow(value);
    }
    if (m_Fields[3]) {
        int value = broker->sub_00430580(7, 0);
        m_Fields[3]->Init("mcValueText4", "", "");
        m_Fields[3]->SetValueNow(value);
    }
    if (m_Fields[4]) {
        int value;
        if (mansion) {
            value = broker->sub_00430580(8, 0);
        } else {
            int bonus = broker->sub_00430580(0x12, 0);
            int drugs = broker->sub_00430580(8, 0);
            value = drugs < bonus ? drugs : bonus;
        }
        m_Fields[4]->Init("mcValueText5", "", "");
        m_Fields[4]->SetValueNow(value);
    }
    if (m_Fields[5]) {
        int value;
        if (mansion) {
            value = broker->sub_00430580(9, 0);
        } else {
            value = broker->sub_00430580(0xE, 0);
            value += broker->sub_00430580(0xD, 0);
        }
        m_Fields[5]->Init("mcValueText6", "$", "");
        m_Fields[5]->SetValueNow(value);
    }
    for (int i = 0; i < 8; i++) {
        m_StageFades[i] = new (allocator) Class_005DB270();
        Class_005DBED0* group = new (allocator) Class_005DBED0(3, allocator);
        int art = i;
        if (i == 6 || i == 7)
            art = 5;
        int n = art + 1;
        group->sub_005DBE20(FindObjectByName(sub_004C0D70("mcIcon%i", n)), 4);
        group->sub_005DBE20(FindObjectByName(sub_004C0D70("mcText%i", n)), 3);
        group->sub_005DBE20(FindObjectByName(sub_004C0D70("mcValueText%i", n)), 3);
        m_StageFades[i]->sub_004C0380(group);
        m_StageFades[i]->sub_005DB310(50.0f);
        m_StageFades[i]->sub_005DB220(50.0f, 255.0f, 200.0f);
    }
    m_BarFade = new (allocator) Class_005DB270();
    Class_005DBED0* barGroup = new (allocator) Class_005DBED0(1, allocator);
    barGroup->sub_005DBE20(FindObjectByName("mcHighlightPoly"), 5);
    m_BarFade->sub_004C0380(barGroup);
    m_BarFade->sub_005DB310(0.0f);
    m_BarFade->sub_005DB220(0.0f, 200.0f, 200.0f);
    m_TallyFade = new (allocator) Class_005DB270();
    Class_004ACC00* tallyGroup = new (allocator) Class_004ACC00();
    tallyGroup->sub_005DADB0(FindObjectByName("mcTallyLayer"), 7);
    m_TallyFade->sub_004C0380(tallyGroup);
    m_TallyFade->sub_005DB310(0.0f);
    m_TallyFade->sub_005DB220(0.0f, 255.0f, 500.0f);
    sub_004922D0("MissionFinishMenuMusic( );");
    sub_0049BF00(sub_0049BE20("duck_fail"), 500, 0, 3, 0);
    sub_004922D0("SetMissionCompleteActionMap( true );");
    sub_004F1010()->sub_004F0D90(true);
    return false;
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_01 (0x005CA840, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MissionCompleteHUD::vfunc_01 (0x005CA840, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C9410(void);
extern "C" void __cdecl sub_0043CE70(int);

class MissionCompleteHUD
{
public:
    virtual void vfunc_00();
    virtual MissionCompleteHUD* vfunc_01(int a1);
};

MissionCompleteHUD* MissionCompleteHUD::vfunc_01(int a1)
{
    sub_005C9410();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MissionCompleteHUD::vfunc_54 (0x005CAAD0, 540 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates active interface animations, handles completion and highlighting, and advances the selected slot after idle time.
// ============================================================================
// bin: pc
// va: 0x005CAAD0
// what: Updates active interface animations, handles completion and highlighting, and advances the selected slot after idle time.
// tool: gpt-6.1-sol
// how: read

extern "C" const float DAT_0072F9B4;
struct Ev { int a; int b; float t; };

struct Node {
  virtual void v0() = 0;
  virtual void s1(Ev* ev) = 0;
  virtual bool s2() = 0;
  virtual void s3() = 0;
  virtual void s4(int x) = 0;
  virtual void s5() = 0;
  virtual int s6() = 0;
  virtual bool s7() = 0;
  void sub_005DB1F0(int x);
  bool sub_0041F630();
};

struct B {
  virtual void v0() = 0;
  virtual void s1(Ev* ev) = 0;
  virtual void s2() = 0;
  virtual void s3() = 0;
  virtual void s4(int x) = 0;
  virtual void s5() = 0;
  virtual void s6(Ev* ev) = 0;
  virtual bool s7() = 0;
};

struct Ctl {
  char p0[0x60];
  unsigned char f60;
  char p61[3];
  Node* arr[6];
  char p7c[0x1c];
  Node* slot[9];
  Node* bc;
  char pc0[0x24];
  B* e4;
  int e8;
  int ec;
  float f0;
  unsigned char f4;
  void sub_005CA860();
  void sub_005C9BA0();
  void sub_005CA910();
  void sub_005CAA20();
  void sub_005CAAD0(Ev* ev);
};

void Ctl::sub_005CAAD0(Ev* ev) {
  if (!(f60 & 1)) return;
  unsigned char c = f4;
  bool bl = false;
  for (int i = 0; i < 6; i++) {
    if (arr[i] && arr[i]->s2()) {
      if (c) {
        arr[i]->s4(arr[i]->s6());
      } else {
        bl = true;
        arr[i]->s1(ev);
      }
    }
  }
  int idx = e8;
  if (e8 == 7) idx = 6;
  if (e8 == 5) idx = 4;
  if (c) {
    slot[8]->sub_005DB1F0(0);
    slot[idx]->s3();
    if (!ec) {
      sub_005CA860();
      for (int i = 0; i < 6; i++) {
        if (arr[i] && arr[i]->s2()) {
          arr[i]->s4(arr[i]->s6());
        }
      }
    }
    ec = 2;
    sub_005C9BA0();
    slot[idx]->s3();
    sub_005CA910();
    return;
  }
  if (e4 && e4->s7()) {
    bl = true;
    e4->s6(ev);
  }
  if (slot[8] && slot[8]->sub_0041F630()) {
    bl = true;
    slot[8]->s1(ev);
  }
  if (bc && bc->sub_0041F630()) {
    bl = true;
    bc->s1(ev);
  }
  if (idx != -1 && idx != 8 && slot[idx]) {
    if (slot[idx]->sub_0041F630()) {
      slot[idx]->s1(ev);
      bl = true;
    } else if (!bl) {
      sub_005CAA20();
    }
  }
  f0 = ev->t + f0;
  if (f0 >= DAT_0072F9B4) {
    if (!bl && e8 == -1) {
      sub_005CA910();
      f0 = 0.0f;
    }
  }
}

