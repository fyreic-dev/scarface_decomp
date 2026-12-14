// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/RepGainHUD.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 10 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_00 (0x005CAD00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// RepGainHUD::vfunc_00 (0x005CAD00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008293FC[];

class RepGainHUD
{
public:
    virtual void* vfunc_00();
};

void* RepGainHUD::vfunc_00()
{
    return DAT_008293FC;
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_29 (0x005CAD10, 220 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CAD10
// verify: --match 'vfunc_29@RepGainHUD@'
// what: Finds the reputation-gain screen's pieces by name again: its three layers, the extra and title
// what: texts, three item icons and values, the eight letters and the meter top.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

class FEObject
{
public:
    virtual void vfunc_00();
};

extern "C" FEObject* __cdecl FindObjectByName(const char* name);              // 0x00438F20
extern "C" const char* __cdecl sub_004C0D70(const char* format, ...);       // format into a shared buffer

class HUDElement2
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
    void sub_005A3870();
};

class RepGainHUD : public HUDElement2
{
public:
    void vfunc_29();
    char m_Pad04[0xA0];
    FEObject* m_Letters[8];         // +0xA4
    FEObject* m_MeterTop;           // +0xC4
    FEObject* m_Layer;              // +0xC8
    FEObject* m_BackLayer;          // +0xCC
    FEObject* m_InfoLayer;          // +0xD0
    FEObject* m_Extra;              // +0xD4
    FEObject* m_Title;              // +0xD8
    FEObject* m_ItemIcons[3];       // +0xDC
    char m_PadE8[0x14];
    FEObject* m_ItemValues[3];      // +0xFC
};

void RepGainHUD::vfunc_29()
{
    HUDElement2::sub_005A3870();
    m_Layer = static_cast<FEObject*>(FindObjectByName("repGainLayer"));
    m_BackLayer = static_cast<FEObject*>(FindObjectByName("repGainBackLayer"));
    m_InfoLayer = static_cast<FEObject*>(FindObjectByName("repGainInfoLayer"));
    m_Extra = static_cast<FEObject*>(FindObjectByName("REP_Extra"));
    m_Title = static_cast<FEObject*>(FindObjectByName("REP_Title"));
    for (int i = 0; i < 3; i++) {
        m_ItemIcons[i] = static_cast<FEObject*>(FindObjectByName(sub_004C0D70("REP_ItemIcon%i", i)));
        m_ItemValues[i] = static_cast<FEObject*>(FindObjectByName(sub_004C0D70("REP_ItemValue%i", i)));
    }
    for (int i = 0; i < 8; i++) {
        m_Letters[i] = static_cast<FEObject*>(FindObjectByName(sub_004C0D70("rgRep%i", i + 1)));
    }
    m_MeterTop = static_cast<FEObject*>(FindObjectByName("rgMeterTop"));
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_04 (0x005CADF0, 130 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the base update, then clears the state of several linked child objects.
// ============================================================================
// bin: pc
// va: 0x005CADF0
// what: Runs the base update, then clears the state of several linked child objects.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CADF0.cpp --va 0x005CADF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@RepGainHUD@@|vfunc_04@RepGainHUD@' --size 130

class Ifc_005CADF0 {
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
    virtual void v17(int a);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
};

struct Unk_005CADF0 {
    char pad_00[0xCC];      /* off 0x0 */
    Ifc_005CADF0 *unkCC;    /* off 0xCC */
    Ifc_005CADF0 *unkD0;    /* off 0xD0 */
    Ifc_005CADF0 *unkD4;    /* off 0xD4 */
    char pad_D8[0x4];       /* off 0xD8 */
    Ifc_005CADF0 *unkDC[3]; /* off 0xDC */
    char pad_E8[0x14];      /* off 0xE8 */
    Ifc_005CADF0 *unkFC[3]; /* off 0xFC */
};

class Obj_005CADF0 {
  public:
    void sub_005CADF0(int flag);
    void sub_004444D0(int flag);
};

void Obj_005CADF0::sub_005CADF0(int arg0) {
    Unk_005CADF0 *self = (Unk_005CADF0 *)this;
    sub_004444D0(arg0);
    ((Ifc_005CADF0 *)this)->v29();
    if (self->unkCC != 0) {
        self->unkCC->v17(0);
    }
    if (self->unkD0 != 0) {
        self->unkD0->v17(0);
    }
    if (self->unkD4 != 0) {
        self->unkD4->v17(0);
    }
    for (int i = 0; i < 3; i++) {
        self->unkDC[i]->v17(0);
        self->unkFC[i]->v17(0);
    }
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_51 (0x005CAE80, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as RepGainHUD::vfunc_51 (0x0019DC40), which was matched first;
// its addresses and names were swapped for this function's.
// RepGainHUD::vfunc_51 (0x005CAE80, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0074D9D4[];
extern "C" void __cdecl sub_0049B6A0(int, int, int, int);
extern "C" int __cdecl sub_0049BE20(int);
extern "C" void __cdecl sub_004A4C20(void);

class RepGainHUD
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
};

void RepGainHUD::vfunc_51()
{
    sub_004A4C20();
    sub_0049B6A0(sub_0049BE20((int)DAT_0074D9D4), 500, 0, 0);
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_01 (0x005CB7D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// RepGainHUD::vfunc_01 (0x005CB7D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005CACF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class RepGainHUD
{
public:
    virtual void vfunc_00();
    virtual RepGainHUD* vfunc_01(int a1);
};

RepGainHUD* RepGainHUD::vfunc_01(int a1)
{
    sub_005CACF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_54 (0x005CB7F0, 1041 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: RepGainHUD's update: unless a dialog or error is up, runs the fades and the camera, then steps the reputation
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005CB7F0.cpp --va 0x005CB7F0 --bin pc --match '?vfunc_54@RepGainHUD@'
// bin: pc
// va: 0x005CB7F0
// what: RepGainHUD's update: unless a dialog or error is up, runs the fades and the camera, then steps the reputation
// what: gain sequence (camera in, bar steps, information lines, extra text, the phone call, back to the game).
// tool: Claude Opus 5.5 (matching swarm)
// Written from SPEC-092 section 7 and LAYOUT-RepGainHUD (docs/cleanroom) and the game's own code.

struct FlowTime
{
    char m_Pad00[0x8];
    float m_Milliseconds;                   // +0x08
};

const char* __cdecl sub_004922D0(const char* text, int a2 = 0, int a3 = 0, int a4 = 0, int a5 = -1);   // console evaluate
const char* __cdecl sub_00491A70(const char* format, ...);  // script call with a format
const char* __cdecl sub_004C0D70(const char* format, ...);  // print into a shared buffer
void __cdecl sub_004A4500(const char* name);                 // a HUD sound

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
    virtual void SetText(const char* text, int value = 0, bool flag = false);   // +0x9C
};

class FadeAnimation
{
public:
    virtual void vfunc_00();
    virtual void Update(const FlowTime* time);                  // +0x04
    virtual void Start(int a1);                                // +0x08
};

class CameraObject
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
    virtual void Update(const FlowTime* time);                  // +0x24
};
CameraObject* __cdecl sub_0055F0D0();                        // the current camera

class CameraManager
{
public:
    bool sub_0055F070();                                    // the cameras are blending
    bool sub_0055F0B0();
};
extern "C" CameraManager* DAT_008251A8;

// A temporary animation name, named for its destructor.
class Class_005E1BB0
{
public:
    Class_005E1BB0(const char* text) { sub_00668440(text); }
    void sub_00668440(const char* text);
    ~Class_005E1BB0();
    int m_Key;
};
extern "C" int DAT_007CF5B0;

class CharacterObject
{
public:
    void PlayAnimation(const Class_005E1BB0& name, int priority, int a3);
    bool sub_00572880();                    // in a vehicle
};
extern "C" CharacterObject* DAT_00825A78;   // the player

class HUDElement2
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
    virtual void SetActivated(bool activated, bool a2);        // +0x90
    char m_Pad04[0x60 - 0x04];
    unsigned char m_Flags;                  // +0x60
    char m_Pad61[0x71 - 0x61];
    bool m_Field71;                         // +0x71
};

class HUDManager2
{
public:
    HUDElement2* sub_005A52B0(int type);    // the element of a type
};
extern "C" HUDManager2* DAT_00827508;
extern "C" HUDElement2* DAT_0082A2A8;       // the system dialog

class RepGainHUD : public HUDElement2
{
public:
    void sub_005CAEB0();                    // colour the letters
    void sub_005CAF10(const FlowTime* time);
    void sub_005CB050(const FlowTime* time);
    void sub_005CB130(const FlowTime* time);
    void sub_005CB270(const FlowTime* time);
    void sub_005CB3C0(const FlowTime* time);
    void vfunc_54(const FlowTime* time);

    char m_Pad74[0xC8 - 0x74];
    FrontEndObject* m_LettersLayer;         // +0xC8
    FrontEndObject* m_BackLayer;            // +0xCC
    FrontEndObject* m_InfoLayer;            // +0xD0
    FrontEndObject* m_ExtraText;            // +0xD4
    char m_PadD8[0x114 - 0xD8];
    FadeAnimation* m_BackFade;              // +0x114
    FadeAnimation* m_LettersFade;           // +0x118
    bool m_Confirm;                         // +0x11C
    int m_InfoStep;                         // +0x120
    float m_Elapsed;                        // +0x124
    int m_Level;                            // +0x128
    char m_Pad12C[0x13C - 0x12C];
    int m_UpdateState;                      // +0x13C
};

void RepGainHUD::vfunc_54(const FlowTime* time)
{
    if (!(m_Flags & 1))
        return;
    HUDElement2* dialog = DAT_0082A2A8;
    HUDElement2* error = DAT_00827508->sub_005A52B0(0x4F);
    if (dialog && (dialog->m_Flags & 8))
        return;
    if (error && error->m_Field71)
        return;
    if (m_BackFade)
        m_BackFade->Update(time);
    if (m_LettersFade)
        m_LettersFade->Update(time);
    if (DAT_008251A8 && DAT_008251A8->sub_0055F0B0())
        sub_0055F0D0()->Update(time);
    if (m_Level == -1)
        SetActivated(false, true);
    float elapsed = m_Elapsed + time->m_Milliseconds;
    m_Elapsed = elapsed;
    if (m_UpdateState == 0) {
        if ((DAT_008251A8 && !DAT_008251A8->sub_0055F070()) || m_Elapsed > 5000.0f) {
            m_Elapsed = 0.0f;
            m_UpdateState = 1;
            sub_005CAEB0();
            m_LettersLayer->SetVisible(true);
            if (m_LettersFade)
                m_LettersFade->Start(0);
            CharacterObject* player = DAT_00825A78;
            if (player && !player->sub_00572880())
                player->PlayAnimation(Class_005E1BB0("ReputationGain"), DAT_007CF5B0, 0);
        }
    } else if (m_UpdateState == 1) {
        sub_005CAF10(time);
    } else if (m_UpdateState == 2) {
        sub_005CB050(time);
    } else if (m_UpdateState == 3) {
        sub_005CB130(time);
    } else if (m_UpdateState == 4) {
        sub_005CB270(time);
    } else if (m_UpdateState == 5) {
        if (elapsed >= 300.0f) {
            m_UpdateState = 6;
            m_Elapsed = 1000.0f;
        }
    } else if (m_UpdateState == 6) {
        sub_005CB3C0(time);
    } else if (m_UpdateState == 7) {
        if (m_Confirm) {
            m_Confirm = false;
            m_UpdateState = 8;
            m_InfoLayer->SetVisible(false);
            m_ExtraText->SetVisible(true);
            m_ExtraText->SetText(sub_004C0D70("[REPGAIN_EXTRA_%i]", m_Level + 1));
            sub_004A4500("counter_click");
        }
    } else if (m_UpdateState == 8) {
        if (m_Confirm) {
            m_Confirm = false;
            m_UpdateState = 9;
            m_BackLayer->SetVisible(false);
            m_InfoLayer->SetVisible(false);
            sub_004922D0("ClearRepGainActionMap();");
            if (m_Level > 0) {
                sub_00491A70("'MainCharacter'.RequestCellPhoneAnswer(0);");
                sub_00491A70("GlobalSoundPlay( 'sosa_phonecall', 'sosa_phonecall_0%i', 'SosaCallComplete', 'duck_phonecall' );", m_Level + 1);
            }
            m_Elapsed = 0.0f;
        }
    } else if (m_UpdateState == 9) {
        if (elapsed >= 2000.0f) {
            m_Elapsed = 0.0f;
            m_UpdateState = 10;
            sub_004922D0("RepGain_SetSosaCall(false);");
        }
    } else if (m_UpdateState == 10) {
        SetActivated(false, true);
    }
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_35 (0x005CBC10, 403 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as RepGainHUD::vfunc_35 (0x0019E110), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005CBC10
// what: Creates or destroys the reputation-gain HUD's two text helpers and their fade animations, depending on the flag, after the base handler.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual int Unk_00(int);
};
struct VObject2 {
    virtual int Unk_00(int);
};

extern "C" int __cdecl sub_0043CE20(...);
extern "C" int __cdecl sub_0043CE70(...);
struct C_005a3af0 { int sub_005A3AF0(unsigned int, unsigned int, unsigned int); };
struct C_005dadb0 { void sub_005DADB0(unsigned int, unsigned int); };
struct C_005db220 { int sub_005DB220(unsigned int, unsigned int, unsigned int, unsigned int); };
struct C_005db270 { int sub_005DB270(); };
struct C_0055c110 { void sub_0055C110(); };
struct C_004c0380 { void sub_004C0380(unsigned int); };
struct C_004ACC00 { int sub_004ACC00(); };

extern "C" bool __fastcall sub_005CBC10(char* value, int unused, int value2, int unused2, int unused3)
{
    int ptr;
    int ptr2;
    int value4;
    int ptr3;
    int ptr4;
    int ptr5;
    int value5;
    int ptr6;
    int ptr7;
    int ptr8;
    int value6;
    int ptr9;
    int ptr10;
    int ptr11;
    int value7;
    int ptr12;
    int value3 = (int)((C_005a3af0*)(int)value)->sub_005A3AF0((unsigned int)value2, (unsigned int)0, (unsigned int)0);
    if ((unsigned char)value3 != 0) {
        return (bool)true;
    }
    if ((unsigned char)value2 != 0) {
        ptr = (int)sub_0043CE20((unsigned int)24, (unsigned int)22);
        if (ptr != 0) {
            ptr2 = (int)((C_004ACC00*)ptr)->sub_004ACC00();
        } else {
            ptr2 = 0;
        }
        value4 = *(int*)((char*)(int)value + 0xcc);
        ptr3 = ptr2;
        *(int*)((char*)(int)value + 0x10c) = ptr2;
        ((C_005dadb0*)ptr3)->sub_005DADB0((unsigned int)value4, (unsigned int)8);
        ptr4 = (int)sub_0043CE20((unsigned int)36, (unsigned int)22);
        if (ptr4 != 0) {
            ptr5 = (int)((C_005db270*)ptr4)->sub_005DB270();
        } else {
            ptr5 = 0;
        }
        value5 = *(int*)((char*)(int)value + 0x10c);
        ptr6 = ptr5;
        *(int*)((char*)(int)value + 0x114) = ptr5;
        ((C_004c0380*)ptr6)->sub_004C0380((unsigned int)value5);
        ((C_005db220*)*(int*)((char*)(int)value + 0x114))->sub_005DB220((unsigned int)0, (unsigned int)1132396544, (unsigned int)1128792064, (unsigned int)0);
        ptr7 = (int)sub_0043CE20((unsigned int)24, (unsigned int)22);
        if (ptr7 != 0) {
            ptr8 = (int)((C_004ACC00*)ptr7)->sub_004ACC00();
        } else {
            ptr8 = 0;
        }
        value6 = *(int*)((char*)(int)value + 0xc8);
        ptr9 = ptr8;
        *(int*)((char*)(int)value + 0x110) = ptr8;
        ((C_005dadb0*)ptr9)->sub_005DADB0((unsigned int)value6, (unsigned int)8);
        ptr10 = (int)sub_0043CE20((unsigned int)36, (unsigned int)22);
        if (ptr10 != 0) {
            ptr11 = (int)((C_005db270*)ptr10)->sub_005DB270();
        } else {
            ptr11 = 0;
        }
        value7 = *(int*)((char*)(int)value + 0x110);
        ptr12 = ptr11;
        *(int*)((char*)(int)value + 0x118) = ptr11;
        ((C_004c0380*)ptr12)->sub_004C0380((unsigned int)value7);
        ((C_005db220*)*(int*)((char*)(int)value + 0x118))->sub_005DB220((unsigned int)0, (unsigned int)1132396544, (unsigned int)1128792064, (unsigned int)0);
        return (bool)false;
    }
    int ptr13 = *(int*)((char*)(int)value + 0x10c);
    if (ptr13 != 0) {
        ((C_0055c110*)ptr13)->sub_0055C110();
        value3 = (int)sub_0043CE70((unsigned int)ptr13);
        *(int*)((char*)(int)value + 0x10c) = 0;
    }
    int ptr14 = *(int*)((char*)(int)value + 0x114);
    if (ptr14 != 0) {
        value3 = ((VObject*)ptr14)->Unk_00(1);
        *(int*)((char*)(int)value + 0x114) = 0;
    }
    int ptr15 = *(int*)((char*)(int)value + 0x110);
    if (ptr15 != 0) {
        ((C_0055c110*)ptr15)->sub_0055C110();
        value3 = (int)sub_0043CE70((unsigned int)ptr15);
        *(int*)((char*)(int)value + 0x110) = 0;
    }
    int ptr16 = *(int*)((char*)(int)value + 0x118);
    if (ptr16 != 0) {
        value3 = ((VObject2*)ptr16)->Unk_00(1);
        *(int*)((char*)(int)value + 0x118) = 0;
    }
    return (bool)false;
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_50 (0x005CBDB0, 141 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes and submits a temporary request with fixed defaults, then issues a second request using a resolved key.
// ============================================================================
// bin: pc
// va: 0x005CBDB0
// what: Initializes and submits a temporary request with fixed defaults, then issues a second request using a resolved key.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00731198[];
extern "C" char DAT_00754C68[];
extern "C" char DAT_0074D9D4[];
extern "C" void* __cdecl sub_006DC190(int, int);
extern "C" void __cdecl sub_004A4C00(int);
extern "C" int __cdecl sub_0049BE20(int);
extern "C" void __cdecl sub_0049BF00(int, int, int, int, int);

struct Local
{
    void sub_0043FEE0(int);
    int f0;
    int f1;
    int f2;
    int f3;
    int f4;
    int f5;
    int f6;
    int f7;
    bool flag;
    int pad;
};

void __cdecl sub_005CBDB0(void)
{
    Local L;
    int z = 0;
    L.f2 = z;
    L.f3 = z;
    L.f4 = z;
    L.flag = false;
    L.sub_0043FEE0((int)DAT_00731198);
    L.f2 = L.f0;
    L.f3 = L.f1;
    L.f4 = (int)sub_006DC190((int)DAT_00754C68, z);
    L.f5 = z;
    L.f6 = 1;
    L.f7 = 10;
    L.flag = true;
    sub_004A4C00((int)&L.f2);
    sub_0049BF00(sub_0049BE20((int)DAT_0074D9D4), 500, z, 3, z);
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_44 (0x005CBF50, 226 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CBF50
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CBF50.cpp --va 0x005CBF50 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@RepGainHUD@@|vfunc_44@RepGainHUD@' --size 226

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005CBF50 (PC 0x005CBF50, 226 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct FieldC4 {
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
    virtual void vfunc_31(int, int, int);
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36(int, int);
};

struct FieldC8 {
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
    virtual void vfunc_34(int, int);
    int sub_00430580(int, int);
    void sub_004366C0(int, int);
};

extern "C" char DAT_0072F904[];
extern "C" char DAT_0073940C[];
extern "C" char DAT_00754C78[];
extern "C" int DAT_0080AC04;
extern "C" int __cdecl sub_00430570(void);
extern "C" void __cdecl sub_0043CC30(int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A3D20(int);

class Class_005CBF50 {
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
    bool sub_005CBF50(int a1);
    bool sub_005CBE40(int);
    char m_pad04[0xC0]; /* off 0x4 */
    FieldC4 *m_FieldC4; // +0xC4
    FieldC8 *m_FieldC8; // +0xC8
    char m_padCC[0x58]; /* off 0xCC */
    int m_Field124;     // +0x124
    int m_Field128;     // +0x128
    char m_pad12C[0x8]; /* off 0x12C */
    short m_Field134;   // +0x134
    short m_Field136;   // +0x136
    short m_Field138;   // +0x138
    short m_Field13A;   // +0x13A
};

bool Class_005CBF50::sub_005CBF50(int a1) {
    int value;
    FieldC4 *ptr;

    if (sub_005A3D20(a1)) {
        return true;
    }
    ((Object *)DAT_0080AC04)->sub_004366C0(0, (int)DAT_00754C78);
    value = ((Object *)sub_00430570())->sub_00430580(86, 0);
    m_Field128 = value - 1;
    vfunc_50();
    if (!sub_005CBE40(1)) {
        m_Field124 = 0x457A0000;
    }
    ptr = m_FieldC4;
    if (m_FieldC4) {
        ((Object *)(int)ptr)->vfunc_34((int)(&m_Field138), (int)(&m_Field13A));
        m_FieldC4->vfunc_36((int)(&m_Field134), (int)(&m_Field136));
        m_FieldC4->vfunc_31(100, 0, 0);
    }
    m_FieldC8->vfunc_17(0);
    sub_0043CC30((int)DAT_0072F904);
    sub_004922D0((int)DAT_0073940C, 0, 0, 0, -1);
    return false;
}

// ============================================================================
// [VERIFIED] RepGainHUD::vfunc_45 (0x005CC040, 110 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CC040
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005CC040 (PC 0x005CC040, 110 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004F1C40(int);
    void sub_005609C0(int, int, int, int);
};

extern "C" char DAT_007396A8[];
extern "C" char DAT_00754C94[];
extern "C" int DAT_00822C18;
extern "C" int DAT_008251A8;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A44F0(int);

class Class_005CC040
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
    bool sub_005CC040(int a1);
};

bool Class_005CC040::sub_005CC040(int a1)
{
    if (sub_005A44F0(a1)) {
        return true;
    }
    ((Object*)DAT_00822C18)->sub_004F1C40(0);
    vfunc_51();
    ((Object*)DAT_008251A8)->sub_005609C0(0, 0, 0, 0);
    sub_004922D0((int)DAT_007396A8, 0, 0, 0, -1);
    sub_004922D0((int)DAT_00754C94, 0, 0, 0, -1);
    return false;
}

