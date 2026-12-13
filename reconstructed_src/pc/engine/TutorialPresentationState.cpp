// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TutorialPresentationState.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TutorialPresentationState::vfunc_12 (0x004F2430, 125 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Toggles a state on each call and runs a console command when it turns off.
// ============================================================================
// bin: pc
// va: 0x004F2430
// what: Toggles a state on each call and runs a console command when it turns off.
// tool: claude-haiku
extern "C" unsigned char DAT_00822e75;
extern "C" int DAT_00827508;
extern "C" unsigned char DAT_00822c14;
extern "C" bool __cdecl sub_0047F9C0(int a);
extern "C" char DAT_0073db74[];

struct Con {
    static void evaluate(const char* s, int a, int b, int c, int d);
};

struct Ob {
    void sub_005A5790();
    bool sub_005A55B0();
    void sub_005A6830(int);
    void sub_005A62C0();
};

extern "C" void __fastcall sub_004F2430(void* self, int unused) {
    if (!sub_0047F9C0(0)) return;
    if (DAT_00822e75 == 0) {
        ((Ob*)(void*)DAT_00827508)->sub_005A5790();
        DAT_00822e75 = 1;
        return;
    }
    if (!((Ob*)(void*)DAT_00827508)->sub_005A55B0()) return;
    DAT_00822e75 = 0;
    ((Ob*)(void*)DAT_00827508)->sub_005A6830(0);
    Con::evaluate(DAT_0073db74, 0, 0, 0, -1);
    if (DAT_00822c14 == 0) {
        ((Ob*)(void*)DAT_00827508)->sub_005A62C0();
    }
    *(int*)((char*)self + 8) = 0xa;
}

// ============================================================================
// [VERIFIED] TutorialPresentationState::vfunc_04 (0x004F3440, 80 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When two counters match, shows a message, sets a display and sets the state to 2.
// ============================================================================
// bin: pc
// va: 0x004F3440
// what: When two counters match, shows a message, sets a display and sets the state to 2.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
extern "C" char DAT_0073DF70[];
extern "C" int DAT_007BE340;
extern "C" int DAT_007C7D54;
extern "C" int DAT_007C7D80;
extern "C" int DAT_00822C18;
extern "C" void __cdecl sub_0043D650(int, int, int, int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" void __cdecl sub_005E1BB0(int);

struct Unk_004F3440 {
    char pad_00[0x14]; /* off 0x00 */
    int unk14;         /* off 0x14 */
    int unk18;         /* off 0x18 */
};

class Class_004F3440 {
  public:
    void sub_004F3440();
    char m_pad00[0x8]; /* off 0x00 */
    int m_Field08;     /* off 0x08 */
};

void Class_004F3440::sub_004F3440() {
    Unk_004F3440 *ptr = (Unk_004F3440 *)DAT_00822C18;

    if (ptr->unk14 == ptr->unk18) {
        sub_005E1BB0(16);
        sub_0043D650(DAT_007C7D54, DAT_007BE340, DAT_007C7D80, 16);
        sub_004922D0((int)DAT_0073DF70, 0, 0, 0, -1);
        m_Field08 = 2;
    }
}

// ============================================================================
// [VERIFIED] TutorialPresentationState::vfunc_05 (0x004F3490, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDPresentationState::vfunc_05 (PC 0x004F27F0), which was matched first;
// its addresses and names were swapped for this function's.
// verify: python portal/verify.py reports/to_submit/pc_004F3490.cpp --va 0x004F3490 --bin pc --match 'vfunc_05@TutorialPresentationState@@|vfunc_05@TutorialPresentationState@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F3490
// unit: same source as xb 0x0022E2E0 (TutorialPresentationState::vfunc_05): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// TutorialPresentationState::vfunc_05 (0x0022E2E0, 48 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073DF8C[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class TutorialPresentationState
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int TutorialPresentationState::vfunc_05()
{
    int r_eax;

    r_eax = DAT_00822C18;
    if (*(int*)(r_eax + 20) == *(int*)(r_eax + 24)) {
        r_eax = sub_004922D0((int)DAT_0073DF8C, 0, 0, 0, -1);
        m_Field08 = 3;
    }
    return r_eax;
}

// ============================================================================
// [VERIFIED] TutorialPresentationState::vfunc_06 (0x004F34C0, 93 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When two counters match, shows a message with a summed value and sets the state to 4.
// ============================================================================
// bin: pc
// va: 0x004F34C0
// what: When two counters match, shows a message with a summed value and sets the state to 4.
// how: read
// tool: gemini-4 (high effort)
// verify: python portal/verify.py x --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4" --match ?sub_004F34C0@Class_004F34C0@@QAEXXZ

struct Unk_004F34C0 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
    int unk18;         /* off 0x18 */
};

extern "C" char DAT_0073DFAC[];
extern "C" int DAT_007BE330;
extern "C" int DAT_007BE334;
extern "C" int DAT_007BE338;
extern "C" int DAT_007BE33C;
extern "C" int DAT_007C7D68;
extern "C" int DAT_007C7D80;
extern "C" Unk_004F34C0 *DAT_00822C18;
extern "C" void __cdecl sub_0043D650(int, int, int, int);
extern "C" void __cdecl sub_004922D0(const char *, int, int, int, int);

class Class_004F34C0 {
  public:
    void sub_004F34C0();
    char m_pad00[0x8]; /* off 0x0 */
    int m_Field08;     /* off 0x8 */
};

void Class_004F34C0::sub_004F34C0() {
    Unk_004F34C0 *ptr = DAT_00822C18;
    if (ptr->unk14 == ptr->unk18) {
        sub_0043D650(DAT_007C7D68, DAT_007BE338 + DAT_007BE33C + DAT_007BE330 + DAT_007BE334, DAT_007C7D80, 16);
        sub_004922D0(DAT_0073DFAC, 0, 0, 0, -1);
        m_Field08 = 4;
    }
}

// ============================================================================
// [VERIFIED] TutorialPresentationState::vfunc_07 (0x004F3520, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ExoticsPresentationState::vfunc_07 (PC 0x004F2CF0), which was matched first;
// its addresses and names were swapped for this function's.
// verify: python portal/verify.py reports/to_submit/pc_004F3520.cpp --va 0x004F3520 --bin pc --match 'vfunc_07@TutorialPresentationState@@|vfunc_07@TutorialPresentationState@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F3520
// unit: same source as xb 0x0022E800 (TutorialPresentationState::vfunc_07): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// TutorialPresentationState::vfunc_07 (0x0022E800, 48 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073DFC8[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class TutorialPresentationState
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int TutorialPresentationState::vfunc_07()
{
    int r_eax;

    r_eax = DAT_00822C18;
    if (*(int*)(r_eax + 20) == *(int*)(r_eax + 24)) {
        r_eax = sub_004922D0((int)DAT_0073DFC8, 0, 0, 0, -1);
        m_Field08 = 5;
    }
    return r_eax;
}

// ============================================================================
// [VERIFIED] TutorialPresentationState::vfunc_08 (0x004F3550, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F3550.cpp --va 0x004F3550 --bin pc --match 'vfunc_08@TutorialPresentationState@@|vfunc_08@TutorialPresentationState@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F3550
// unit: same source as xb 0x0022F070 (TutorialPresentationState::vfunc_08): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as TutorialPresentationState::vfunc_08 (Proto 0x001EE210), which was matched first;
// its addresses and names were swapped for this function's.
// TutorialPresentationState::vfunc_08 (Proto 0x0022F070, 48 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073DFE8[];
extern "C" int DAT_00822C18;
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);

class TutorialPresentationState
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
    virtual int vfunc_08();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int TutorialPresentationState::vfunc_08()
{
    int r_eax;

    r_eax = DAT_00822C18;
    if (*(int*)(r_eax + 20) == *(int*)(r_eax + 24)) {
        r_eax = sub_004922D0((int)DAT_0073DFE8, 0, 0, 0, -1);
        m_Field08 = 6;
    }
    return r_eax;
}

// ============================================================================
// [VERIFIED] TutorialPresentationState::vfunc_10 (0x004F3580, 100 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When the tutorial's queue is done, restores three game settings, tells the HUD manager and moves the state on to its next step.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F3580.cpp --va 0x004F3580 --bin pc --match 'vfunc_10@TutorialPresentationState@@|vfunc_10@TutorialPresentationState@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004F3580
// what: When the tutorial's queue is done, restores three game settings, tells the HUD manager and moves the state on to its next step.
// how: twin
// unit: same source as xb 0x0022F0A0 (TutorialPresentationState::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

extern "C" int DAT_0080AC04;
extern "C" int DAT_00827508;
extern "C" int DAT_00822C18;
extern "C" void __cdecl sub_00461E00(...);
extern "C" int __cdecl sub_00464E00(...);
struct C_00195a70 { void sub_005A5540(unsigned int); };

extern "C" int __fastcall sub_004F3580(char* value, int unused)
{
    int result = DAT_00822C18;
    if (*(int*)((char*)result + 0x14) == *(int*)((char*)result + 0x18)) {
        sub_00464E00((unsigned int)0, (unsigned int)1);
        sub_00464E00((unsigned int)1, (unsigned int)1);
        if ((*(unsigned char*)((char*)DAT_0080AC04 + 0x4c) & 8) != 0) {
            sub_00461E00((unsigned int)-1);
        }
        ((C_00195a70*)DAT_00827508)->sub_005A5540((unsigned int)1);
        result = (int)sub_00464E00((unsigned int)2, (unsigned int)1);
        *(int*)((char*)(int)value + 8) = 8;
        *(int*)((char*)(int)value + 4) = 4;
    }
    return result;
}

// ============================================================================
// [VERIFIED] TutorialPresentationState::vfunc_13 (0x004F35F0, 137 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Frees two named heaps and clears state when the game mode permits cleanup.
// ============================================================================
// bin: pc
// va: 0x004F35F0
// what: Frees two named heaps and clears state when the game mode permits cleanup.
// how: read
// tool: claude-haiku
extern "C" char *DAT_0080AC04;
extern "C" char *DAT_00827514;
extern "C" char *DAT_00822C18;
extern "C" int DAT_007C7D68;
extern "C" int DAT_007C7D54;
extern "C" int __cdecl sub_0043CC30(int a);
extern "C" void __cdecl sub_0043CEC0(int a);
extern "C" void __cdecl sub_005E1BB0(int a);

struct Unk_0080AC04 {
    char pad_00[0x50]; /* off 0x0 */
    int unk50;         /* off 0x50 */
};

struct Unk_00827514 {
    char pad_00[0x9C]; /* off 0x0 */
    int unk9c;         /* off 0x9C */
};

struct Unk_00822C18 {
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
    int unk28;         /* off 0x28 */
    char pad_2c[0x8];  /* off 0x2C */
    int unk34;         /* off 0x34 */
    int unk38;         /* off 0x38 */
};

class Class_004F35F0 {
  public:
    void sub_004F35F0();
    int m_Field00;
    int m_Field04;
    unsigned int m_Field08;
};

void Class_004F35F0::sub_004F35F0() {
    bool doBody;
    if (((Unk_0080AC04 *)DAT_0080AC04)->unk50 == 1 && !(DAT_00827514 && ((Unk_00827514 *)DAT_00827514)->unk9c == 1)) {
        doBody = ((Unk_00822C18 *)DAT_00822C18)->unk24 == ((Unk_00822C18 *)DAT_00822C18)->unk28;
    } else {
        doBody = ((Unk_00822C18 *)DAT_00822C18)->unk24 == ((Unk_00822C18 *)DAT_00822C18)->unk28 &&
                 ((Unk_00822C18 *)DAT_00822C18)->unk34 == ((Unk_00822C18 *)DAT_00822C18)->unk38;
    }
    if (doBody) {
        sub_0043CEC0(sub_0043CC30(DAT_007C7D68));
        sub_0043CEC0(sub_0043CC30(DAT_007C7D54));
        sub_005E1BB0(0x10);
        m_Field08 = 0;
        m_Field04 = 0;
    }
}

