// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDScreenFX.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_29 (0x005CC0B0, 148 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates four linked resources from game data and sets up a helper object that is reused if already present.
// ============================================================================
// bin: pc
// va: 0x005CC0B0
// what: Creates four linked resources from game data and sets up a helper object that is reused if already present.
// tool: claude-haiku
extern "C" char DAT_00754CD8;
extern "C" char DAT_00754CC8;
extern "C" char DAT_00754CB8;
extern "C" char DAT_00754CAC;
extern "C" void* __cdecl sub_00438F20(void* p);
extern "C" void* __cdecl sub_0043CE20(int size, int flags);

class Obj_005CC0B0_Inner
{
public:
    void* sub_005DBED0(int a, int b);
    void sub_004073F0();
    void sub_005DBE20(int a, int b);
};

class Obj_005CC0B0
{
public:
    char m_pad00[0x78];
    void* m_78;
    void* m_7c;
    void* m_80;
    void* m_84;
    void* m_88;
    void sub_005A3870();
    void sub_005CC0B0();
};

void Obj_005CC0B0::sub_005CC0B0()
{
    sub_005A3870();
    m_78 = sub_00438F20(&DAT_00754CD8);
    m_7c = sub_00438F20(&DAT_00754CC8);
    m_80 = sub_00438F20(&DAT_00754CB8);
    m_84 = sub_00438F20(&DAT_00754CAC);
    if (m_88 == 0)
    {
        void* p = sub_0043CE20(0x18, 7);
        void* r;
        if (p != 0)
            r = ((Obj_005CC0B0_Inner*)p)->sub_005DBED0(1, 7);
        else
            r = 0;
        m_88 = r;
    }
    ((Obj_005CC0B0_Inner*)m_88)->sub_004073F0();
    ((Obj_005CC0B0_Inner*)m_88)->sub_005DBE20((int)m_84, 7);
}

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_35 (0x005CC170, 131 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CC170
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CC170.cpp --va 0x005CC170 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_35@HUDScreenFX@@|vfunc_35@HUDScreenFX@' --size 131

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005CC170 (PC 0x005CC170, 131 bytes)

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
    int sub_005DAF00(int, int, int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);
extern "C" void __cdecl sub_0043CE70(int);
extern "C" int __stdcall sub_005A3AF0(int, int, int);

class Class_005CC170 {
  public:
    bool sub_005CC170(int arg0, int arg1, int arg2);
    char m_pad00[0x78]; /* off 0x0 */
    int m_Field78;      /* off 0x78 */
    char m_pad7C[0xC];  /* off 0x7C */
    int m_Field88;      /* off 0x88 */
    int m_Field8C;      /* off 0x8C */
};

bool Class_005CC170::sub_005CC170(int arg0, int arg1, int arg2) {
    int result;
    int ptr;

    result = sub_005A3AF0(arg0, arg1, 0);
    if ((unsigned char)result) {
        return true;
    }
    if ((unsigned char)arg0) {
        int mem1 = sub_0043CE20(60, 7);
        result = mem1 ? (((Object *)mem1)->sub_005DAF00(m_Field88, 2, 1, 1)) : 0;
        ptr = m_Field78;
        m_Field8C = result;
        ((Object *)ptr)->vfunc_17(0);
        return false;
    }
    result = m_Field8C;
    sub_0043CE70(result);
    m_Field8C = 0;
    return false;
}

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_45 (0x005CC260, 171 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Deactivates this HUD element, clearing its flags and counters and resetting two global handlers unless already handled.
// ============================================================================
// bin: pc
// va: 0x005CC260
// what: Deactivates this HUD element, clearing its flags and counters and resetting two global handlers unless already handled.
// how: read
// tool: claude-haiku
extern "C" void* __stdcall sub_00430570(int, void*);
extern "C" char DAT_00828908;
extern "C" char DAT_00828920;

struct X {
    void sub_004309D0();
};

struct G2 {
    void sub_004C0E70();
};

struct HUDElement2 {
    char p0[0x60];
    unsigned char f60;
    char p1[0x6c - 0x61];
    int f6c;
    int f70;
    int f74;
    char p2[0x94 - 0x78];
    int f94;
    int f98;
    int f9c;

    bool DeactivateElement(int a);
    bool sub_005CC260(int a);
};

bool HUDElement2::sub_005CC260(int a) {
    if (DeactivateElement(a))
        return true;
    void* p = this ? (char*)this + 0x64 : 0;
    ((X*)sub_00430570(0xc6, p))->sub_004309D0();
    p = this ? (char*)this + 0x64 : 0;
    ((X*)sub_00430570(0xce, p))->sub_004309D0();
    p = this ? (char*)this + 0x64 : 0;
    ((X*)sub_00430570(0xcf, p))->sub_004309D0();
    f60 = f60 & 0xfe;
    f6c = 0;
    f70 = 0;
    f74 = 0;
    f94 = 0;
    f98 = 0;
    f9c = 0;
    ((G2*)&DAT_00828908)->sub_004C0E70();
    ((G2*)&DAT_00828920)->sub_004C0E70();
    return false;
}

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_00 (0x005CC970, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDScreenFX::vfunc_00 (0x005CC970, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829454[];

class HUDScreenFX
{
public:
    virtual void* vfunc_00();
};

void* HUDScreenFX::vfunc_00()
{
    return DAT_00829454;
}

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_37 (0x005CCA20, 51 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDScreenFX::vfunc_37 (0x0019FD60), which was matched first;
// its addresses and names were swapped for this function's.
// HUDScreenFX::vfunc_37 (0x005CCA20, 51 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field78
{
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

extern "C" bool __stdcall sub_005A4580(int, int);

class HUDScreenFX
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
    virtual bool vfunc_37(int a1, int a2);
    void sub_005CC200(int);
    char m_pad04[0x74];
    Field78* m_Field78; // +0x78
};

bool HUDScreenFX::vfunc_37(int a1, int a2)
{
    if (sub_005A4580(a1, 0)) {
        return true;
    }
    m_Field78->vfunc_17(a1);
    sub_005CC200(a1);
    return false;
}

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_44 (0x005CCA60, 142 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears this object's state fields, resets two game resources and creates three linked entries.
// ============================================================================
// bin: pc
// va: 0x005CCA60
// what: Clears this object's state fields, resets two game resources and creates three linked entries.
// tool: claude-haiku
extern "C" int __stdcall sub_00430570(int a, int b, int c);
extern "C" char DAT_00828908[];
extern "C" char DAT_00828920[];

struct Gobj_005CCA60 {
    void sub_004C0E70();
};

struct Ent_005CCA60 {
    void sub_00430920();
};

class HUDElement2 {
public:
    bool ActivateElement(int a);
};

class sub_005CCA60_Obj : public HUDElement2 {
public:
    bool sub_005CCA60(int a1);
    char pad0[0x60];
    unsigned char f60;
    char pad1[0x6c - 0x61];
    int f6c;
    int f70;
    int f74;
    char pad2[0x94 - 0x78];
    int f94;
    int f98;
    int f9c;
};

bool sub_005CCA60_Obj::sub_005CCA60(int a1)
{
    if (HUDElement2::ActivateElement(0)) return true;
    f60 &= 0xfe;
    f6c = 0;
    f70 = 0;
    f74 = 0;
    f94 = 0;
    f98 = 0;
    f9c = 0;
    ((Gobj_005CCA60*)DAT_00828908)->sub_004C0E70();
    ((Gobj_005CCA60*)DAT_00828920)->sub_004C0E70();
    ((Ent_005CCA60*)sub_00430570(0xc6, (int)this + 0x64, 0))->sub_00430920();
    ((Ent_005CCA60*)sub_00430570(0xce, (int)this + 0x64, 1))->sub_00430920();
    ((Ent_005CCA60*)sub_00430570(0xcf, (int)this + 0x64, 0))->sub_00430920();
    return false;
}

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_01 (0x005CD4F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDScreenFX::vfunc_01 (0x005CD4F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005CC980(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDScreenFX
{
public:
    virtual void vfunc_00();
    virtual HUDScreenFX* vfunc_01(int a1);
};

HUDScreenFX* HUDScreenFX::vfunc_01(int a1)
{
    sub_005CC980();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_54 (0x005CD510, 109 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks up to three conditions for the given index and triggers a follow-up action when they pass.
// ============================================================================
// bin: pc
// va: 0x005CD510
// what: Checks up to three conditions for the given index and triggers a follow-up action when they pass.
// tool: claude-haiku
extern "C" void __stdcall sub_005A3990(int a);

struct VB {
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37(int a, int b);
};

struct Q {
    bool sub_005CCB60(int a);
    bool sub_005CCAF0(int a);
    bool sub_005CCC00(int a);
};

class Class_005CD510
{
public:
    void sub_005CD510(int a);
    char m_pad00[0x60];
    unsigned char m_60;
    char m_pad61[0x6c - 0x61];
    int m_6c;
    int m_70;
    int m_74;
};

void Class_005CD510::sub_005CD510(int a)
{
    if (!(m_60 & 1)) return;
    sub_005A3990(a);
    bool bl = true;
    if (m_70 != 0) {
        bl = ((Q*)this)->sub_005CCB60(a);
    }
    if (m_6c != 0) {
        bl = ((Q*)this)->sub_005CCAF0(a) && bl;
    }
    if (m_74 != 0) {
        if (!((Q*)this)->sub_005CCC00(a)) return;
    }
    if (bl) {
        ((VB*)this)->v37(0, 0);
    }
}

// ============================================================================
// [VERIFIED] HUDScreenFX::vfunc_00 (0x005CD580, 237 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reacts to the game's posted screen-effect values: a fade, letterbox or render-effect value above 0
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005CD580.cpp --va 0x005CD580 --bin pc --match '?Notify@HUDScreenFX@@'
// bin: pc
// va: 0x005CD580
// what: Reacts to the game's posted screen-effect values: a fade, letterbox or render-effect value above 0
// what: switches that effect on, 0 or less switches it off.
// tool: Claude Opus 5.5
// Written from SPEC-027 (docs/cleanroom) and the game's own code.

// A value posted to the data broker.
struct DataPost
{
    char m_Pad00[8];
    int m_Int;                          // +0x08
};

class __declspec(novtable) HUDElement2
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
    virtual bool SetVisibility(bool visible, bool force = false);   // slot 37
    char m_Pad04[0x60];
};

class __declspec(novtable) SubscriberInterface
{
public:
    virtual void Notify(unsigned int key, const DataPost* post) = 0;
};

class HUDScreenFX : public HUDElement2, public SubscriberInterface
{
public:
    enum State { STATE_OFF, STATE_START, STATE_IDLE, STATE_END, STATE_FADE_IN, STATE_FADE_OUT, STATE_RED_FLASH };
    enum Kind { KIND_RAGE, KIND_LETTERBOX, KIND_FADE, KIND_RENDER_EFFECT, KIND_COUNT };

    virtual void Notify(unsigned int key, const DataPost* post);   // 0x005CD580

    void sub_005CC200(bool visible);            // set the parts' visibility
    bool sub_005CC310(State state, Kind kind);  // end a state
    bool sub_005CCD30(State state, Kind kind);  // start a state
    void sub_005CD320(bool on, Kind kind);      // switch an effect on or off

    State m_States[KIND_COUNT];         // +0x68
    char m_Pad78[0x1C];
    float m_ElapsedLetterbox;           // +0x94
    float m_ElapsedFade;                // +0x98
    float m_ElapsedRenderEffect;        // +0x9C
};

bool HUDScreenFX::sub_005CC310(State state, Kind kind)
{
    if (m_States[kind] != state)
        return false;
    switch (kind) {
    case KIND_RENDER_EFFECT:
        switch (state) {
        case STATE_START:
            return sub_005CCD30(STATE_FADE_IN, KIND_RENDER_EFFECT);
        case STATE_FADE_IN:
            m_ElapsedRenderEffect = 0.0f;
            return sub_005CCD30(STATE_IDLE, KIND_RENDER_EFFECT);
        case STATE_IDLE:
            m_ElapsedRenderEffect = 0.0f;
            return sub_005CCD30(STATE_FADE_OUT, KIND_RENDER_EFFECT);
        case STATE_FADE_OUT:
            m_ElapsedRenderEffect = 0.0f;
            return sub_005CCD30(STATE_OFF, KIND_RENDER_EFFECT);
        }
        return false;
    case KIND_FADE:
        switch (state) {
        case STATE_START:
            return sub_005CCD30(STATE_FADE_IN, KIND_FADE);
        case STATE_FADE_IN:
            m_ElapsedFade = 0.0f;
            return sub_005CCD30(STATE_IDLE, KIND_FADE);
        case STATE_IDLE:
            m_ElapsedFade = 0.0f;
            return sub_005CCD30(STATE_FADE_OUT, KIND_FADE);
        case STATE_FADE_OUT:
            m_ElapsedFade = 0.0f;
            return sub_005CCD30(STATE_OFF, KIND_FADE);
        }
        return false;
    case KIND_LETTERBOX:
        switch (state) {
        case STATE_END:
            m_ElapsedLetterbox = 0.0f;
            return sub_005CCD30(STATE_OFF, KIND_LETTERBOX);
        case STATE_IDLE:
            return sub_005CCD30(STATE_END, KIND_LETTERBOX);
        case STATE_START:
            m_ElapsedLetterbox = 0.0f;
            return sub_005CCD30(STATE_IDLE, KIND_LETTERBOX);
        }
        return false;
    }
    return false;
}

void HUDScreenFX::sub_005CD320(bool on, Kind kind)
{
    if (on) {
        if (kind == KIND_FADE && m_States[kind] == STATE_FADE_IN)
            return;
        if (m_States[kind] == STATE_OFF) {
            sub_005CCD30(STATE_START, kind);
            if (SetVisibility(true))
                sub_005CC200(true);
        } else {
            sub_005CCD30(STATE_START, kind);
            if (SetVisibility(true))
                sub_005CC200(true);
        }
    } else {
        if (kind == KIND_FADE && m_States[kind] == STATE_FADE_OUT)
            return;
        if (m_States[kind] == STATE_IDLE)
            sub_005CC310(STATE_IDLE, kind);
        else
            sub_005CCD30(STATE_OFF, kind);
    }
}

void HUDScreenFX::Notify(unsigned int key, const DataPost* post)
{
    switch (key) {
    case 0xCF:
        sub_005CD320(post->m_Int > 0, KIND_RENDER_EFFECT);
        break;
    case 0xCE:
        sub_005CD320(post->m_Int > 0, KIND_FADE);
        break;
    case 0xC6:
        sub_005CD320(post->m_Int > 0, KIND_LETTERBOX);
        break;
    }
}

